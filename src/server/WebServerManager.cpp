#include "../../include/server/WebServerManager.h"
#include "../../include/engine/MalwareClassifier.h"

#include "../../include/core/Virus.h"
#include "../../include/core/Ransomware.h"
#include "../../include/core/Worm.h"
#include "../../include/core/NetworkWorm.h"
#include "../../include/core/Trojan.h"
#include "../../include/core/RAT.h"

#include <iostream>
#include <sstream>
#include <cstdio>

using std::string;
using std::cout;
using std::endl;
using std::vector;

string WebServerManager::jsonEscape(const string& s) {
    string out;
    out.reserve(s.size() + 32);
    for (char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\n': out += "\\n";  break;
            case '\r': out += "\\r";  break;
            case '\t': out += "\\t";  break;
            default:
                if (static_cast<unsigned char>(c) < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x",
                                 static_cast<unsigned int>(static_cast<unsigned char>(c)));
                    out += buf;
                } else {
                    out += c;
                }
        }
    }
    return out;
}

string WebServerManager::captureOutput(std::function<void()> func) {
    std::stringstream buffer;
    std::streambuf*   oldBuf = std::cout.rdbuf(buffer.rdbuf());
    func();
    std::cout.rdbuf(oldBuf);
    return buffer.str();
}

string WebServerManager::getMalwareType(Malware* m) {
    if (dynamic_cast<RAT*>(m))         return "RAT";
    if (dynamic_cast<NetworkWorm*>(m)) return "NetworkWorm";
    if (dynamic_cast<Ransomware*>(m))  return "Ransomware";
    if (dynamic_cast<Virus*>(m))       return "Virus";
    if (dynamic_cast<Worm*>(m))        return "Worm";
    if (dynamic_cast<Trojan*>(m))      return "Trojan";
    return "Unknown";
}

string WebServerManager::buildSamplesJson() {
    string json = "[";
    auto& camp = campaignManager.getCampaign();

    for (size_t i = 0; i < camp.size(); ++i) {
        Malware* m = camp[i];
        if (i > 0) json += ",";

        json += "{";
        json += "\"name\":\"" + jsonEscape(m->getName()) + "\",";
        json += "\"type\":\"" + getMalwareType(m) + "\",";
        json += "\"signature\":\"" + jsonEscape(m->getSignature()) + "\",";
        json += "\"c2\":\"" + jsonEscape(m->getC2Address()) + "\",";
        json += "\"timestamp\":\"" + jsonEscape(m->getTimestamp()) + "\",";
        json += "\"severity\":" + std::to_string(m->getSeverity()) + ",";
        json += "\"completed\":" + string(m->isCompleted() ? "true" : "false");

        if (m->getPayload()) {
            json += ",\"payload\":{";
            json += "\"name\":\"" + jsonEscape(m->getPayload()->getName()) + "\",";
            json += "\"type\":\"" + jsonEscape(m->getPayload()->getType()) + "\",";
            json += "\"size\":" + std::to_string(m->getPayload()->getSizeKB());
            json += "}";
        }
        if (m->getEvasionModule()) {
            json += ",\"evasion\":{";
            json += "\"technique\":\"" + jsonEscape(m->getEvasionModule()->getTechnique()) + "\",";
            json += "\"level\":" + std::to_string(m->getEvasionModule()->getSophisticationLevel());
            json += "}";
        }

        json += "}";
    }

    json += "]";
    return json;
}

string WebServerManager::buildStatusJson() {
    bool loaded   = campaignManager.isCampaignLoaded();
    bool launched = campaignManager.isCampaignLaunched();
    int  count    = campaignManager.getCampaignSize();

    int totalSev   = 0;
    int critCount  = 0;
    int execCount  = 0;
    auto& camp = campaignManager.getCampaign();
    for (size_t i = 0; i < camp.size(); ++i) {
        int sev = camp[i]->getSeverity();
        totalSev += sev;
        if (sev >= 9) ++critCount;
        if (camp[i]->isCompleted()) ++execCount;
    }
    double avgSev = (count > 0) ? static_cast<double>(totalSev) / count : 0.0;

    char avgBuf[16];
    std::snprintf(avgBuf, sizeof(avgBuf), "%.1f", avgSev);

    string json = "{";
    json += "\"loaded\":" + string(loaded ? "true" : "false") + ",";
    json += "\"launched\":" + string(launched ? "true" : "false") + ",";
    json += "\"count\":" + std::to_string(count) + ",";
    json += "\"executed\":" + std::to_string(execCount) + ",";
    json += "\"critical\":" + std::to_string(critCount) + ",";
    json += "\"avgSeverity\":" + string(avgBuf);
    json += "}";
    return json;
}

void WebServerManager::setupRoutes() {

    server.set_mount_point("/", "../frontend");

    server.Get("/api/status", [this](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(engineMutex);
        try {
            string json = buildStatusJson();
            res.set_content(json, "application/json");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"success\":false,\"error\":\"" + jsonEscape(e.what()) + "\"}", "application/json");
        }
    });

    server.Post("/api/load", [this](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(engineMutex);
        try {
            string filepath = "../data/campaign_targets.csv";
            if (req.has_param("filepath")) {
                filepath = req.get_param_value("filepath");
            }

            campaignManager.clearCampaign();
            configParser.setFilePath(filepath);

            string output = captureOutput([&]() {
                configParser.parseFile(campaignManager);
            });

            bool loaded = campaignManager.isCampaignLoaded();
            int  count  = campaignManager.getCampaignSize();

            string json = "{";
            json += "\"success\":" + string(loaded ? "true" : "false") + ",";
            json += "\"count\":" + std::to_string(count) + ",";
            json += "\"output\":\"" + jsonEscape(output) + "\",";
            json += "\"samples\":" + buildSamplesJson() + ",";
            json += "\"status\":" + buildStatusJson();
            json += "}";

            res.set_content(json, "application/json");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"success\":false,\"error\":\"" + jsonEscape(e.what()) + "\"}", "application/json");
        }
    });

    server.Post("/api/launch", [this](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(engineMutex);
        try {
            if (!campaignManager.isCampaignLoaded()) {
                res.set_content(
                    "{\"success\":false,\"error\":\"No campaign loaded. Load configurations first.\"}",
                    "application/json");
                return;
            }
            if (campaignManager.isCampaignLaunched()) {
                res.set_content(
                    "{\"success\":false,\"error\":\"Campaign already launched. Reload to run again.\"}",
                    "application/json");
                return;
            }

            string output = captureOutput([&]() {
                campaignManager.launchCampaign();
            });

            string json = "{";
            json += "\"success\":true,";
            json += "\"output\":\"" + jsonEscape(output) + "\",";
            json += "\"samples\":" + buildSamplesJson() + ",";
            json += "\"status\":" + buildStatusJson();
            json += "}";

            res.set_content(json, "application/json");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"success\":false,\"error\":\"" + jsonEscape(e.what()) + "\"}", "application/json");
        }
    });

    server.Get("/api/reports", [this](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(engineMutex);
        try {
            if (!campaignManager.isCampaignLoaded()) {
                res.set_content(
                    "{\"success\":false,\"error\":\"No samples loaded. Load configurations first.\"}",
                    "application/json");
                return;
            }

            string output = captureOutput([&]() {
                forensicAnalyzer.analyzeCampaign(campaignManager.getCampaign());
            });

            string json = "{";
            json += "\"success\":true,";
            json += "\"output\":\"" + jsonEscape(output) + "\",";
            json += "\"samples\":" + buildSamplesJson() + ",";
            json += "\"status\":" + buildStatusJson();
            json += "}";

            res.set_content(json, "application/json");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"success\":false,\"error\":\"" + jsonEscape(e.what()) + "\"}", "application/json");
        }
    });

    server.Get("/api/compare", [this](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(engineMutex);
        try {
            if (!campaignManager.isCampaignLaunched()) {
                res.set_content(
                    "{\"success\":false,\"error\":\"No infection logs available. Launch a campaign first.\"}",
                    "application/json");
                return;
            }

            string output = captureOutput([&]() {
                campaignManager.compareInfectionLogs();
            });

            string json = "{";
            json += "\"success\":true,";
            json += "\"output\":\"" + jsonEscape(output) + "\",";
            json += "\"status\":" + buildStatusJson();
            json += "}";

            res.set_content(json, "application/json");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"success\":false,\"error\":\"" + jsonEscape(e.what()) + "\"}", "application/json");
        }
    });

    server.Get("/api/samples", [this](const httplib::Request&, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(engineMutex);
        try {
            string json = "{";
            json += "\"success\":true,";
            json += "\"samples\":" + buildSamplesJson() + ",";
            json += "\"status\":" + buildStatusJson();
            json += "}";

            res.set_content(json, "application/json");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"success\":false,\"error\":\"" + jsonEscape(e.what()) + "\"}", "application/json");
        }
    });
    server.Get("/api/classify", [this](const httplib::Request& req, httplib::Response& res) {
        std::lock_guard<std::mutex> lock(engineMutex);
        try {
            string name        = req.has_param("name")    ? req.get_param_value("name")    : "";
            string payloadType = req.has_param("payload") ? req.get_param_value("payload") : "";
            string c2Address   = req.has_param("c2")      ? req.get_param_value("c2")      : "";

            if (name.empty()) {
                res.status = 400;
                res.set_content("{\"success\":false,\"error\":\"'name' parameter is required\"}", "application/json");
                return;
            }

            string reason;
            string predictedType = MalwareClassifier::classifyVerbose(name, payloadType, c2Address, reason);

            string json = "{";
            json += "\"success\":true,";
            json += "\"name\":\""        + jsonEscape(name)          + "\",";
            json += "\"payload\":\""     + jsonEscape(payloadType)   + "\",";
            json += "\"c2\":\""          + jsonEscape(c2Address)     + "\",";
            json += "\"predictedType\":\"" + jsonEscape(predictedType) + "\",";
            json += "\"breakdown\":\""   + jsonEscape(reason)        + "\"";
            json += "}";

            res.set_content(json, "application/json");
        } catch (const std::exception& e) {
            res.status = 500;
            res.set_content("{\"success\":false,\"error\":\"" + jsonEscape(e.what()) + "\"}", "application/json");
        }
    });
}

WebServerManager::WebServerManager() {
    setupRoutes();
}

WebServerManager::~WebServerManager() {
    server.stop();
}

void WebServerManager::start(const string& host, int port) {
    cout << "\033[38;5;51m[MalSim-Web]\033[0m Listening on "
         << host << ":" << port << " ...\n" << endl;
    server.listen(host, port);
}

void WebServerManager::stop() {
    server.stop();
}
