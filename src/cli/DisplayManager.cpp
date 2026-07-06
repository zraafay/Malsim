#include "../../include/cli/DisplayManager.h"
#include <iostream>
#include <limits>
#include <sstream>
#include <iomanip>
#include <string>

using std::string;
using std::cout;
using std::cin;
using std::endl;

DisplayManager::DisplayManager() : isRunning(true) {
    // Load default csv_path from config.cfg
    auto appCfg = configParser.loadAppConfig("../data/config.cfg");
    if (appCfg.count("csv_path") && !appCfg.at("csv_path").empty())
        configParser.setFilePath(appCfg.at("csv_path"));
}
DisplayManager::~DisplayManager() {}

void DisplayManager::clearScreen() const {
    cout << "\033[2J\033[H";
}

void DisplayManager::displayBanner() const {
    cout << "\n";
    cout << "\033[38;5;196m  ███╗   ███╗ █████╗ ██╗     ███████╗██╗███╗   ███╗\033[0m\n";
    cout << "\033[38;5;202m  ████╗ ████║██╔══██╗██║     ██╔════╝██║████╗ ████║\033[0m\n";
    cout << "\033[38;5;208m  ██╔████╔██║███████║██║     ███████╗██║██╔████╔██║\033[0m\n";
    cout << "\033[38;5;214m  ██║╚██╔╝██║██╔══██║██║     ╚════██║██║██║╚██╔╝██║\033[0m\n";
    cout << "\033[38;5;220m  ██║ ╚═╝ ██║██║  ██║███████╗███████║██║██║ ╚═╝ ██║\033[0m\n";
    cout << "\033[38;5;226m  ╚═╝     ╚═╝╚═╝  ╚═╝╚══════╝╚══════╝╚═╝╚═╝     ╚═╝\033[0m\n";
    cout << "\n";
    cout << "\033[38;5;51m  ┌──────────────────────────────────────────────────────────────┐\033[0m\n";
    cout << "\033[38;5;51m  │  \033[1;97mAdvanced MalSim : Dynamic Threat Campaign Simulator\033[38;5;51m         │\033[0m\n";
    cout << "\033[38;5;51m  │  \033[38;5;245mVersion 2.0  |  OOP Final Project  |  Cyber Forensics Lab\033[38;5;51m │\033[0m\n";
    cout << "\033[38;5;51m  │  \033[38;5;245mAll behavior is SIMULATED — no functional malicious code\033[38;5;51m  │\033[0m\n";
    cout << "\033[38;5;51m  └──────────────────────────────────────────────────────────────┘\033[0m\n";
    cout << "\n";
}

void DisplayManager::displayMenu() const {
    string loadStatus  = campaignManager.isCampaignLoaded()   ?
        "\033[32m [LOADED]\033[0m"  : "\033[38;5;245m [EMPTY]\033[0m";
    string launchStatus = campaignManager.isCampaignLaunched() ?
        "\033[32m [DONE]\033[0m"    : "\033[38;5;245m [PENDING]\033[0m";

    cout << "\033[38;5;45m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;45m  ║     \033[1;97m⚡  COMMAND CENTER  ⚡\033[38;5;45m                                    ║\033[0m\n";
    cout << "\033[38;5;45m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;45m  ║                                                              ║\033[0m\n";
    cout << "\033[38;5;45m  ║\033[0m   \033[38;5;51m[\033[1;97m1\033[38;5;51m]\033[0m  📂  Load Configurations (File I/O)"
         << loadStatus << std::string(13 - (campaignManager.isCampaignLoaded() ? 8 : 7), ' ')
         << "\033[38;5;45m║\033[0m\n";
    cout << "\033[38;5;45m  ║\033[0m   \033[38;5;51m[\033[1;97m2\033[38;5;51m]\033[0m  💀  Launch Campaign"
         << launchStatus << std::string(24 - (campaignManager.isCampaignLaunched() ? 6 : 9), ' ')
         << "\033[38;5;45m║\033[0m\n";
    cout << "\033[38;5;45m  ║\033[0m   \033[38;5;51m[\033[1;97m3\033[38;5;51m]\033[0m  🔬  View Forensic Reports"
         << std::string(30, ' ') << "\033[38;5;45m║\033[0m\n";
    cout << "\033[38;5;45m  ║\033[0m   \033[38;5;51m[\033[1;97m4\033[38;5;51m]\033[0m  📋  Compare Infection Logs"
         << std::string(29, ' ') << "\033[38;5;45m║\033[0m\n";
    cout << "\033[38;5;45m  ║\033[0m   \033[38;5;51m[\033[1;97m5\033[38;5;51m]\033[0m  🤖  Auto-Classify a Sample"
         << std::string(29, ' ') << "\033[38;5;45m║\033[0m\n";
    cout << "\033[38;5;45m  ║\033[0m   \033[38;5;51m[\033[1;97m6\033[38;5;51m]\033[0m  🚪  Exit Simulator"
         << std::string(36, ' ') << "\033[38;5;45m║\033[0m\n";
    cout << "\033[38;5;45m  ║                                                              ║\033[0m\n";
    cout << "\033[38;5;45m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n";
    cout << "\n  \033[38;5;117m  ➤  Select option [1-6]: \033[0m";
}

void DisplayManager::pressEnterToContinue() const {
    cout << "\n  \033[38;5;245mPress Enter to return to menu...\033[0m";
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    cin.get();
}

void DisplayManager::handleLoadConfig() {
    clearScreen();
    displayBanner();

    campaignManager.clearCampaign();

    string path;
    cout << "\033[38;5;51m  Enter CSV file path\033[0m \033[38;5;245m(or press Enter for default '" << configParser.getFilePath() << "')\033[0m\n";
    cout << "  \033[38;5;117m  ➤  Path: \033[0m";

    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    std::getline(cin, path);

    if (!path.empty()) {
        configParser.setFilePath(path);
    }
    // if empty, keep the existing filePath (set from config.cfg in constructor)

    bool success = configParser.parseFile(campaignManager);

    if (success) {
        cout << "\033[32m  [SUCCESS]\033[0m Campaign loaded with "
             << campaignManager.getCampaignSize() << " threat samples.\n";
        campaignManager.displayCampaignSummary();
    } else {
        cout << "\033[38;5;196m  [FAILED]\033[0m Configuration loading failed.\n";
    }

    pressEnterToContinue();
}

void DisplayManager::handleLaunchCampaign() {
    clearScreen();
    displayBanner();

    if (!campaignManager.isCampaignLoaded()) {
        cout << "\033[38;5;214m  [WARNING] No campaign loaded. Please load configurations first (Option 1).\033[0m\n";
        pressEnterToContinue();
        return;
    }

    if (campaignManager.isCampaignLaunched()) {
        cout << "\033[38;5;214m  [WARNING] Campaign already launched. Reload to run again.\033[0m\n";
        pressEnterToContinue();
        return;
    }

    cout << "\033[38;5;196m  ⚠  WARNING: You are about to launch a SIMULATED threat campaign.\033[0m\n";
    cout << "\033[38;5;196m     " << campaignManager.getCampaignSize()
         << " malware samples will be dynamically executed.\033[0m\n\n";
    cout << "  \033[38;5;117mProceed? [y/N]: \033[0m";

    char confirm;
    cin >> confirm;

    if (confirm == 'y' || confirm == 'Y') {
        campaignManager.launchCampaign();
    } else {
        cout << "\033[38;5;245m  Campaign launch aborted.\033[0m\n";
    }

    pressEnterToContinue();
}

void DisplayManager::handleViewReports() {
    clearScreen();
    displayBanner();

    if (!campaignManager.isCampaignLoaded()) {
        cout << "\033[38;5;214m  [WARNING] No samples loaded. Load configurations first.\033[0m\n";
        pressEnterToContinue();
        return;
    }

    forensicAnalyzer.analyzeCampaign(campaignManager.getCampaign());
    pressEnterToContinue();
}

void DisplayManager::handleCompareInfectionLogs() {
    clearScreen();
    displayBanner();

    if (!campaignManager.isCampaignLaunched()) {
        cout << "\033[38;5;214m  [WARNING] No infection logs available. Launch a campaign first.\033[0m\n";
        pressEnterToContinue();
        return;
    }

    campaignManager.compareInfectionLogs();
    pressEnterToContinue();
}

// ─────────────────────────────────────────────────────────────────────────────
void DisplayManager::handleAutoClassify() {
    clearScreen();
    displayBanner();

    cout << "\033[38;5;141m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;141m  ║     \033[1;97m🤖  MALWARE AUTO-CLASSIFIER  🤖\033[38;5;141m                          ║\033[0m\n";
    cout << "\033[38;5;141m  ║     \033[38;5;245mInfer type from name + optional signals\033[38;5;141m                  ║\033[0m\n";
    cout << "\033[38;5;141m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";

    // Consume any leftover newline
    cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    string sampleName, payloadType, c2Address;

    cout << "  \033[38;5;117m➤  Sample name     : \033[0m";
    std::getline(cin, sampleName);

    cout << "  \033[38;5;117m➤  Payload type    \033[38;5;245m(e.g. Encryptor, Dropper — press Enter to skip)\033[38;5;117m: \033[0m";
    std::getline(cin, payloadType);

    cout << "  \033[38;5;117m➤  C2 address      \033[38;5;245m(e.g. 192.168.1.1 — press Enter to skip)\033[38;5;117m: \033[0m";
    std::getline(cin, c2Address);

    if (sampleName.empty()) {
        cout << "\n  \033[38;5;196m[ERROR] Sample name cannot be empty.\033[0m\n";
        pressEnterToContinue();
        return;
    }

    string reason;
    string predictedType = MalwareClassifier::classifyVerbose(
        sampleName, payloadType, c2Address, reason);

    // ── Result banner ────────────────────────────────────────────────────────
    cout << "\n";
    cout << "\033[38;5;141m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;141m  ║     \033[1;97m📊  CLASSIFICATION RESULT\033[38;5;141m                                 ║\033[0m\n";
    cout << "\033[38;5;141m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;141m  ║\033[0m  \033[38;5;117mSample Name   : \033[1;97m"
         << std::left << std::setw(43) << sampleName
         << "\033[38;5;141m║\033[0m\n";
    cout << "\033[38;5;141m  ║\033[0m  \033[38;5;117mPayload Type  : \033[97m"
         << std::left << std::setw(43) << (payloadType.empty() ? "(not provided)" : payloadType)
         << "\033[38;5;141m║\033[0m\n";
    cout << "\033[38;5;141m  ║\033[0m  \033[38;5;117mC2 Address    : \033[97m"
         << std::left << std::setw(43) << (c2Address.empty() ? "(not provided)" : c2Address)
         << "\033[38;5;141m║\033[0m\n";
    cout << "\033[38;5;141m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;141m  ║\033[0m  \033[38;5;117mPredicted Type: \033[38;5;196m"
         << std::left << std::setw(43) << predictedType
         << "\033[38;5;141m║\033[0m\n";
    cout << "\033[38;5;141m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";

    // ── Score breakdown ──────────────────────────────────────────────────────
    cout << "\033[38;5;245m  ── Scoring Breakdown ───────────────────────────────────────────\033[0m\n";
    // Print the reason block line-by-line with indentation
    std::istringstream ss(reason);
    string line;
    while (std::getline(ss, line)) {
        cout << "  " << line << "\n";
    }
    cout << "\n";

    pressEnterToContinue();
}

void DisplayManager::handleExit() {
    clearScreen();

    cout << "\n";
    cout << "\033[38;5;51m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;51m  ║     \033[1;97m🔒  SHUTTING DOWN MALSIM  🔒\033[38;5;51m                              ║\033[0m\n";
    cout << "\033[38;5;51m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;51m  ║  \033[38;5;245mDeallocating all campaign resources...\033[38;5;51m                      ║\033[0m\n";
    cout << "\033[38;5;51m  ║  \033[38;5;245mWiping threat signatures from memory...\033[38;5;51m                    ║\033[0m\n";
    cout << "\033[38;5;51m  ║  \033[38;5;245mClosing forensic analysis modules...\033[38;5;51m                       ║\033[0m\n";
    cout << "\033[38;5;51m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;51m  ║  \033[32m✓  All resources cleared. Session terminated safely.\033[38;5;51m        ║\033[0m\n";
    cout << "\033[38;5;51m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";
    cout << "\033[38;5;245m  Thank you for using Advanced MalSim.\033[0m\n";
    cout << "\033[38;5;245m  All behavior was simulated — no real threats were deployed.\033[0m\n\n";

    isRunning = false;
}

void DisplayManager::run() {
    int choice;

    while (isRunning) {
        clearScreen();
        displayBanner();
        displayMenu();

        try {
            if (!(cin >> choice)) {
                throw std::invalid_argument("Non-numeric input");
            }

            switch (choice) {
                case 1:  handleLoadConfig();           break;
                case 2:  handleLaunchCampaign();       break;
                case 3:  handleViewReports();          break;
                case 4:  handleCompareInfectionLogs(); break;
                case 5:  handleAutoClassify();         break;
                case 6:  handleExit();                 break;
                default:
                    cout << "\n\033[38;5;196m  [ERROR] Invalid option. Please select 1-6.\033[0m\n";
                    pressEnterToContinue();
                    break;
            }
        }
        catch (const std::exception& e) {
            cin.clear();
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            cout << "\n\033[38;5;196m  [ERROR] Invalid input: " << e.what() << "\033[0m\n";
            pressEnterToContinue();
        }
    }
}
