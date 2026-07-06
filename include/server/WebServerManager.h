#ifndef WEBSERVERMANAGER_H
#define WEBSERVERMANAGER_H

#include "httplib.h"
#include "../engine/CampaignManager.h"
#include "../engine/ConfigParser.h"
#include "../engine/ForensicAnalyzer.h"

#include <mutex>
#include <string>
#include <functional>
#include <sstream>

class WebServerManager {
private:
    CampaignManager  campaignManager;
    ConfigParser     configParser;
    ForensicAnalyzer forensicAnalyzer;
    httplib::Server  server;
    std::mutex       engineMutex;

    static std::string jsonEscape(const std::string& s);
    static std::string captureOutput(std::function<void()> func);
    static std::string getMalwareType(Malware* m);
    std::string buildSamplesJson();
    std::string buildStatusJson();

    void setupRoutes();

public:
    WebServerManager();
    ~WebServerManager();

    void start(const std::string& host = "0.0.0.0", int port = 8080);
    void stop();
};

#endif // WEBSERVERMANAGER_H
