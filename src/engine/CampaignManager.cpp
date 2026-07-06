#include "../../include/engine/CampaignManager.h"
#include <algorithm>
#include <iomanip>
#include <cstdlib>
#include <fstream>

using std::string;
using std::cout;
using std::endl;
using std::vector;

CampaignManager::CampaignManager() {
    loadVictims("../data/victims.txt");
}

void CampaignManager::loadVictims(const string& path) {
    victimPool.clear();
    std::ifstream file(path.c_str());
    if (!file.is_open()) {
        cout << "\033[38;5;214m  [WARN] victims.txt not found at '" << path
             << "'. Using built-in fallback pool.\033[0m\n";
        // Fallback victims if file is missing
        victimPool.push_back("workstation-DC01.corp.local");
        victimPool.push_back("srv-exchange.mail.internal");
        victimPool.push_back("db-prod-01.finance.corp");
        victimPool.push_back("web-frontend.dmz.public");
        victimPool.push_back("router-edge.network.border");
        return;
    }
    string line;
    while (std::getline(file, line)) {
        // trim whitespace
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start == string::npos) continue;
        size_t end = line.find_last_not_of(" \t\r\n");
        string trimmed = line.substr(start, end - start + 1);
        if (trimmed.empty() || trimmed[0] == '#') continue;
        victimPool.push_back(trimmed);
    }
    file.close();
    if (victimPool.empty()) {
        cout << "\033[38;5;214m  [WARN] victims.txt is empty. Using built-in fallback pool.\033[0m\n";
        victimPool.push_back("workstation-DC01.corp.local");
        victimPool.push_back("srv-exchange.mail.internal");
        victimPool.push_back("db-prod-01.finance.corp");
    }
}

CampaignManager::~CampaignManager() {
    cout << "\n\033[38;5;196m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;196m  ║     \033[1;97m🗑  CAMPAIGN CLEANUP  🗑\033[38;5;196m                              ║\033[0m\n";
    cout << "\033[38;5;196m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";

    for (size_t i = 0; i < infectionLogs.size(); ++i) {
        delete infectionLogs[i];
    }
    infectionLogs.clear();

    for (size_t i = 0; i < campaign.size(); ++i) {
        delete campaign[i];
    }
    campaign.clear();

    cout << "\033[32m  [OK] All campaign resources deallocated.\033[0m\n\n";
}

void CampaignManager::addMalware(Malware* malware) {
    if (malware) {
        campaign.push_back(malware);
    }
}

void CampaignManager::launchCampaign() {
    if (campaign.empty()) {
        cout << "\033[38;5;214m  [WARNING] Campaign vector is empty. Load configurations first.\033[0m\n";
        return;
    }

    cout << "\n";
    cout << "\033[38;5;196m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;196m  ║     \033[1;97m💀  LAUNCHING THREAT CAMPAIGN  💀\033[38;5;196m                      ║\033[0m\n";
    cout << "\033[38;5;196m  ║     \033[38;5;245mPayloads: " << std::left << std::setw(3) << campaign.size()
         << " | Mode: Sequential dispatch"
         << "                 \033[38;5;196m║\033[0m\n";
    cout << "\033[38;5;196m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";

    for (size_t i = 0; i < campaign.size(); ++i) {
        cout << "\033[38;5;240m  ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\033[0m\n";
        cout << "\033[38;5;51m  ▶ SAMPLE " << (i + 1) << "/" << campaign.size()
             << " : \033[1;97m" << campaign[i]->getName()
             << "\033[0m  |  Severity: " << campaign[i]->getSeverity() << "/10\n";
        cout << "\033[38;5;240m  ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\033[0m\n\n";

        campaign[i]->execute();
        cout << "\n";
        campaign[i]->propagate();
        cout << "\n";
        campaign[i]->evade();
        cout << "\n";

        cout << "  " << *(campaign[i]) << "\n\n";
    }

    generateInfectionLogs();

    cout << "\033[32m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[32m  ║     \033[1;97m✓  CAMPAIGN EXECUTION COMPLETE  ✓\033[32m                        ║\033[0m\n";
    cout << "\033[32m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";
}

void CampaignManager::clearCampaign() {
    for (size_t i = 0; i < infectionLogs.size(); ++i) {
        delete infectionLogs[i];
    }
    infectionLogs.clear();

    for (size_t i = 0; i < campaign.size(); ++i) {
        delete campaign[i];
    }
    campaign.clear();
}

void CampaignManager::generateInfectionLogs() {
    for (size_t i = 0; i < infectionLogs.size(); ++i) {
        delete infectionLogs[i];
    }
    infectionLogs.clear();

    const int poolSize = static_cast<int>(victimPool.size());
    if (poolSize == 0) return;

    for (size_t i = 0; i < campaign.size(); ++i) {
        InfectionLog* log = new InfectionLog(campaign[i]->getName());

        int victimCount = 1 + (std::rand() % (campaign[i]->getSeverity() + 2));
        if (victimCount > poolSize) victimCount = poolSize;

        vector<int> indices;
        for (int j = 0; j < poolSize; ++j) indices.push_back(j);
        for (int j = poolSize - 1; j > 0; --j) {
            int k = std::rand() % (j + 1);
            std::swap(indices[j], indices[k]);
        }

        for (int j = 0; j < victimCount; ++j) {
            log->addVictim(victimPool[static_cast<size_t>(indices[j])]);
        }

        infectionLogs.push_back(log);
    }
}

void CampaignManager::compareInfectionLogs() const {
    if (infectionLogs.empty()) {
        cout << "\033[38;5;214m  [WARNING] No infection logs available. Launch a campaign first.\033[0m\n";
        return;
    }

    cout << "\n";
    cout << "\033[38;5;222m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;222m  ║     \033[1;97m📋  INFECTION LOG COMPARISON  📋\033[38;5;222m                         ║\033[0m\n";
    cout << "\033[38;5;222m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";

    for (size_t i = 0; i < infectionLogs.size(); ++i) {
        infectionLogs[i]->display();
        cout << "\n";
    }

    cout << "\033[38;5;222m  ┌──────────────────────────────────────────────────────────────┐\033[0m\n";
    cout << "\033[38;5;222m  │  \033[1;97mPairwise comparison\033[38;5;222m                                        │\033[0m\n";
    cout << "\033[38;5;222m  ├──────────────────────────────────────────────────────────────┤\033[0m\n";

    for (size_t i = 0; i < infectionLogs.size(); ++i) {
        for (size_t j = i + 1; j < infectionLogs.size(); ++j) {
            string nameA = infectionLogs[i]->getMalwareName();
            string nameB = infectionLogs[j]->getMalwareName();
            int    cntA  = infectionLogs[i]->getVictimCount();
            int    cntB  = infectionLogs[j]->getVictimCount();

            cout << "\033[38;5;222m  │\033[0m  ";

            if (*infectionLogs[i] < *infectionLogs[j]) {
                cout << "\033[38;5;156m" << nameA << "\033[0m (" << cntA
                     << ") \033[38;5;196m<\033[0m \033[38;5;156m"
                     << nameB << "\033[0m (" << cntB << ")";
            } else if (*infectionLogs[j] < *infectionLogs[i]) {
                cout << "\033[38;5;156m" << nameA << "\033[0m (" << cntA
                     << ") \033[38;5;32m>\033[0m \033[38;5;156m"
                     << nameB << "\033[0m (" << cntB << ")";
            } else {
                cout << "\033[38;5;156m" << nameA << "\033[0m (" << cntA
                     << ") \033[38;5;214m==\033[0m \033[38;5;156m"
                     << nameB << "\033[0m (" << cntB << ")";
            }

            cout << "\n";
        }
    }

    cout << "\033[38;5;222m  └──────────────────────────────────────────────────────────────┘\033[0m\n";

    int maxIdx = 0;
    for (size_t i = 1; i < infectionLogs.size(); ++i) {
        if (*infectionLogs[maxIdx] < *infectionLogs[i]) {
            maxIdx = static_cast<int>(i);
        }
    }

    cout << "\n\033[38;5;196m  ⚠  Most Dangerous Sample: \033[1;97m"
         << infectionLogs[maxIdx]->getMalwareName()
         << "\033[0m  (" << infectionLogs[maxIdx]->getVictimCount()
         << " victims)\033[0m\n\n";
}

vector<Malware*>&      CampaignManager::getCampaign()      { return campaign; }
vector<InfectionLog*>& CampaignManager::getInfectionLogs() { return infectionLogs; }
int                    CampaignManager::getCampaignSize()   const { return static_cast<int>(campaign.size()); }
bool                   CampaignManager::isCampaignLoaded()  const { return !campaign.empty(); }

bool CampaignManager::isCampaignLaunched() const {
    for (size_t i = 0; i < campaign.size(); ++i) {
        if (campaign[i]->isCompleted()) return true;
    }
    return false;
}

void CampaignManager::displayCampaignSummary() const {
    if (campaign.empty()) {
        cout << "\033[38;5;214m  [WARNING] No samples loaded.\033[0m\n";
        return;
    }

    cout << "\n\033[38;5;45m  ┌────┬──────────────────┬──────────┬──────────────────────────────────┐\033[0m\n";
    cout << "\033[38;5;45m  │ \033[1;97m## \033[38;5;45m│ \033[1;97mName             \033[38;5;45m│ \033[1;97mSeverity \033[38;5;45m│ \033[1;97mStatus                           \033[38;5;45m│\033[0m\n";
    cout << "\033[38;5;45m  ├────┼──────────────────┼──────────┼──────────────────────────────────┤\033[0m\n";

    for (size_t i = 0; i < campaign.size(); ++i) {
        string status = campaign[i]->isCompleted() ?
            "\033[32mEXECUTED\033[0m" : "\033[33mPENDING \033[0m";

        cout << "\033[38;5;45m  │ \033[97m" << std::right << std::setw(2) << (i + 1)
             << " \033[38;5;45m│ \033[38;5;156m" << std::left << std::setw(17)
             << campaign[i]->getName()
             << "\033[38;5;45m│ \033[38;5;214m" << std::right << std::setw(4)
             << campaign[i]->getSeverity() << "/10  "
             << "\033[38;5;45m│ " << status
             << std::string(24, ' ') << "\033[38;5;45m│\033[0m\n";
    }

    cout << "\033[38;5;45m  └────┴──────────────────┴──────────┴──────────────────────────────────┘\033[0m\n\n";
}
