#include "../../include/engine/ConfigParser.h"
#include "../../include/engine/MalwareClassifier.h"
#include "../../include/core/Virus.h"
#include "../../include/core/Ransomware.h"
#include "../../include/core/Worm.h"
#include "../../include/core/NetworkWorm.h"
#include "../../include/core/Trojan.h"
#include "../../include/core/RAT.h"

#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>
#include <map>

using std::string;
using std::cout;
using std::endl;
using std::vector;
using std::map;

ConfigParser::ConfigParser() : filePath("../data/campaign_targets.csv") {}
ConfigParser::ConfigParser(const string& filePath) : filePath(filePath) {}
ConfigParser::~ConfigParser() {}

string ConfigParser::trim(const string& str) const {
    size_t start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}

vector<string> ConfigParser::splitCSV(const string& line) const {
    vector<string> tokens;
    std::istringstream stream(line);
    string token;
    while (std::getline(stream, token, ',')) {
        tokens.push_back(trim(token));
    }
    return tokens;
}

bool ConfigParser::parseFile(CampaignManager& manager) {
    cout << "\n\033[38;5;51m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;51m  ║     \033[1;97m📂  CONFIGURATION PARSER  📂\033[38;5;51m                              ║\033[0m\n";
    cout << "\033[38;5;51m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";

    std::ifstream file;
    int successCount = 0;
    int errorCount   = 0;

    try {
        file.open(filePath.c_str());
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filePath);
        }
        cout << "\033[32m  [OK]\033[0m File opened: \033[38;5;117m" << filePath << "\033[0m\n\n";
    }
    catch (const std::runtime_error& e) {
        cout << "\033[38;5;196m  [ERROR] " << e.what() << "\033[0m\n";
        cout << "\033[38;5;245m  Ensure '../data/campaign_targets.csv' exists (run from build/ directory).\033[0m\n\n";
        return false;
    }

    string line;
    int lineNumber = 0;

    while (std::getline(file, line)) {
        ++lineNumber;

        string trimmedLine = trim(line);
        if (trimmedLine.empty() || trimmedLine[0] == '#') continue;

        try {
            vector<string> fields = splitCSV(line);

            // Minimum: MalwareName is mandatory (field[1] when type present,
            // or field[0] when type is omitted). We need at least 2 fields
            // for (type, name) but allow as few as 2 total.
            if (fields.size() < 2) {
                throw std::invalid_argument(
                    "Insufficient fields (need at least 2: type/name, name)");
            }

            string malwareType     = fields[0];
            string malwareName     = (fields.size() > 1) ? fields[1] : "";
            string signature       = (fields.size() > 2 && !fields[2].empty()) ? fields[2] : "AABBCCDDEEFF0011";
            string c2Address       = (fields.size() > 3 && !fields[3].empty()) ? fields[3] : "N/A";
            string payloadName     = (fields.size() > 4 && !fields[4].empty()) ? fields[4] : "GenericPayload";
            string payloadType     = (fields.size() > 5 && !fields[5].empty()) ? fields[5] : "Generic";
            string evasionTechnique = (fields.size() > 7 && !fields[7].empty()) ? fields[7] : "Code Obfuscation";

            double payloadSize = 0.0;
            int    evasionLevel = 5;

            // ── Auto-classification ──────────────────────────────────────────
            // If MalwareType is "Auto" or blank, infer it from name + signals.
            bool autoClassified = false;
            if (malwareType.empty() || malwareType == "Auto" || malwareType == "auto") {
                string reason;
                malwareType   = MalwareClassifier::classifyVerbose(
                                    malwareName, payloadType, c2Address, reason);
                autoClassified = true;
                cout << "  \033[38;5;141m[AUTO]\033[0m '" << malwareName
                     << "' classified as \033[1;97m" << malwareType
                     << "\033[0m by heuristics\n";
            }

            if (fields.size() >= 7 && !fields[6].empty()) {
                try { payloadSize = std::stod(fields[6]); }
                catch (...) { /* keep default 0.0 */ }
            }

            if (fields.size() >= 9 && !fields[8].empty()) {
                try {
                    evasionLevel = std::stoi(fields[8]);
                    if (evasionLevel < 1 || evasionLevel > 10) evasionLevel = 5;
                }
                catch (...) { /* keep default 5 */ }
            }

            (void)autoClassified; // used above for logging; suppress warning




            Payload*       payload = new Payload(payloadName, payloadType, payloadSize);
            EvasionModule* evasion = new EvasionModule(evasionTechnique, evasionLevel);

            Malware* malware = nullptr;

            if (malwareType == "Virus") {
                string scanPaths      = (fields.size() > 9  && !fields[9].empty())  ? fields[9]  : "/usr/bin;/usr/local/bin";
                string propagatePaths = (fields.size() > 10 && !fields[10].empty()) ? fields[10] : "/media;/mnt";
                malware = new Virus(malwareName, signature, c2Address, payload, evasion,
                                    scanPaths, propagatePaths);
            }
            else if (malwareType == "Ransomware") {
                string targetExtensions = (fields.size() > 9  && !fields[9].empty())  ? fields[9]  : ".docx;.xlsx;.pdf";
                string encryptionAlgo   = (fields.size() > 10 && !fields[10].empty()) ? fields[10] : "AES-256+RSA-2048";
                string exploitName      = (fields.size() > 11 && !fields[11].empty()) ? fields[11] : "EternalBlue/MS17-010";
                malware = new Ransomware(malwareName, signature, c2Address, payload, evasion,
                                         targetExtensions, encryptionAlgo, exploitName);
            }
            else if (malwareType == "Worm") {
                string targetSubnet   = (fields.size() > 9  && !fields[9].empty())  ? fields[9]  : "192.168.0.0/16";
                string targetServices = (fields.size() > 10 && !fields[10].empty()) ? fields[10] : "SSH;RPC;DCOM";
                string exploitName    = (fields.size() > 11 && !fields[11].empty()) ? fields[11] : "Unknown";
                malware = new Worm(malwareName, signature, c2Address, payload, evasion,
                                   targetSubnet, targetServices, exploitName);
            }
            else if (malwareType == "NetworkWorm") {
                string scanSubnet     = (fields.size() > 9  && !fields[9].empty())  ? fields[9]  : "0.0.0.0/0";
                string targetProtocol = (fields.size() > 10 && !fields[10].empty()) ? fields[10] : "TCP/UDP";
                string targetPorts    = (fields.size() > 11 && !fields[11].empty()) ? fields[11] : "80;443";
                malware = new NetworkWorm(malwareName, signature, c2Address, payload, evasion,
                                          scanSubnet, targetProtocol, targetPorts);
            }
            else if (malwareType == "Trojan") {
                string disguiseName = (fields.size() > 9 && !fields[9].empty()) ? fields[9] : "svchost.exe";
                malware = new Trojan(malwareName, signature, c2Address, payload, evasion, disguiseName);
            }
            else if (malwareType == "RAT") {
                string disguiseName = (fields.size() > 9  && !fields[9].empty())  ? fields[9]  : "svchost.exe";
                string c2Channel    = (fields.size() > 10 && !fields[10].empty()) ? fields[10] : "Encrypted-TCP";
                int backdoorPort    = 4444;
                if (fields.size() > 11 && !fields[11].empty()) {
                    try { backdoorPort = std::stoi(fields[11]); }
                    catch (...) { backdoorPort = 4444; }
                }
                malware = new RAT(malwareName, signature, c2Address, payload, evasion,
                                  disguiseName, c2Channel, backdoorPort);
            }
            else {
                delete payload;
                delete evasion;
                throw std::invalid_argument(
                    "Unknown malware type: \"" + malwareType + "\"");
            }

            manager.addMalware(malware);
            ++successCount;

            cout << "  \033[32m[+]\033[0m Line " << lineNumber << ": Loaded \033[38;5;156m"
                 << malwareType << "\033[0m → \033[1;97m" << malwareName << "\033[0m\n";
        }
        catch (const std::invalid_argument& e) {
            ++errorCount;
            cout << "  \033[38;5;196m[✗]\033[0m Line " << lineNumber
                 << ": \033[38;5;196m" << e.what() << "\033[0m\n";
        }
        catch (const std::exception& e) {
            ++errorCount;
            cout << "  \033[38;5;196m[✗]\033[0m Line " << lineNumber
                 << ": Unexpected error – \033[38;5;196m" << e.what() << "\033[0m\n";
        }
    }

    file.close();

    cout << "\n\033[38;5;240m  ────────────────────────────────────────────\033[0m\n";
    cout << "  \033[32mLoaded:\033[0m " << successCount << " samples  |  "
         << "\033[38;5;196mErrors:\033[0m " << errorCount << " lines\n";
    cout << "\033[38;5;240m  ────────────────────────────────────────────\033[0m\n\n";

    return (successCount > 0);
}

void   ConfigParser::setFilePath(const string& path) { filePath = path; }
string ConfigParser::getFilePath() const              { return filePath; }

map<string, string> ConfigParser::loadAppConfig(const string& configPath) const {
    map<string, string> config;
    std::ifstream file(configPath.c_str());
    if (!file.is_open()) return config;

    string line;
    while (std::getline(file, line)) {
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == string::npos) continue;
        size_t end = line.find_last_not_of(" \t\r\n");
        string trimmed = line.substr(start, end - start + 1);
        if (trimmed.empty() || trimmed[0] == '#') continue;

        size_t pos = trimmed.find('=');
        if (pos == string::npos) continue;

        string key = trim(trimmed.substr(0, pos));
        string val = trim(trimmed.substr(pos + 1));
        if (!key.empty()) config[key] = val;
    }
    file.close();
    return config;
}
