#include "../../include/engine/ForensicAnalyzer.h"
#include <iomanip>

using std::string;
using std::cout;
using std::endl;
using std::setw;
using std::left;

ForensicAnalyzer::ForensicAnalyzer() {}
ForensicAnalyzer::~ForensicAnalyzer() {}

void ForensicAnalyzer::printSeparator() const {
    cout << "\033[38;5;240m  ════════════════════════════════════════════════════════════════\033[0m\n";
}

string ForensicAnalyzer::classifyThreat(int severity) const {
    if (severity >= 9)  return "\033[38;5;196m██ CRITICAL ██\033[0m";
    if (severity >= 7)  return "\033[38;5;208m▓▓ HIGH     ▓▓\033[0m";
    if (severity >= 5)  return "\033[38;5;214m▒▒ MEDIUM   ▒▒\033[0m";
    if (severity >= 3)  return "\033[38;5;226m░░ LOW      ░░\033[0m";
    return "\033[38;5;250m   INFO       \033[0m";
}

void ForensicAnalyzer::generateReport(const Malware* malware) const {
    if (!malware) {
        cout << "\033[38;5;196m  [ERROR] Null malware pointer – cannot generate report.\033[0m\n";
        return;
    }

    int severity = malware->getSeverity();

    cout << "\n";
    cout << "\033[38;5;51m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;51m  ║    \033[1;97m⚠  FORENSIC ANALYSIS REPORT  ⚠\033[38;5;51m                            ║\033[0m\n";
    cout << "\033[38;5;51m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";

    cout << "\033[38;5;51m  ║\033[0m  \033[38;5;117mSample Name     : \033[1;97m"
         << left << setw(41) << malware->name << "\033[38;5;51m║\033[0m\n";
    cout << "\033[38;5;51m  ║\033[0m  \033[38;5;117mMD5 Signature   : \033[38;5;245m"
         << left << setw(41) << malware->signature << "\033[38;5;51m║\033[0m\n";
    cout << "\033[38;5;51m  ║\033[0m  \033[38;5;117mC2 Address      : \033[38;5;214m"
         << left << setw(41) << malware->c2Address << "\033[38;5;51m║\033[0m\n";
    cout << "\033[38;5;51m  ║\033[0m  \033[38;5;117mTimestamp        : \033[38;5;245m"
         << left << setw(41) << malware->timestamp << "\033[38;5;51m║\033[0m\n";

    string statusStr = malware->completed ? "\033[32mEXECUTED" : "\033[33mPENDING ";
    cout << "\033[38;5;51m  ║\033[0m  \033[38;5;117mExecution Status : "
         << statusStr << "\033[0m"
         << std::string(33, ' ') << "\033[38;5;51m║\033[0m\n";

    cout << "\033[38;5;51m  ║\033[0m  \033[38;5;117mThreat Severity  : "
         << classifyThreat(severity) << " (" << severity << "/10)"
         << std::string(21, ' ') << "\033[38;5;51m║\033[0m\n";

    cout << "\033[38;5;51m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;51m  ║    \033[38;5;141mPAYLOAD ANALYSIS\033[38;5;51m                                          ║\033[0m\n";
    cout << "\033[38;5;51m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";

    if (malware->payload) {
        cout << "\033[38;5;51m  ║\033[0m  \033[38;5;141mPayload Name    : \033[97m"
             << left << setw(41) << malware->payload->getName() << "\033[38;5;51m║\033[0m\n";
        cout << "\033[38;5;51m  ║\033[0m  \033[38;5;141mPayload Type    : \033[97m"
             << left << setw(41) << malware->payload->getType() << "\033[38;5;51m║\033[0m\n";
        cout << "\033[38;5;51m  ║\033[0m  \033[38;5;141mPayload Size    : \033[97m"
             << left << setw(38) << malware->payload->getSizeKB() << " KB"
             << "\033[38;5;51m║\033[0m\n";
    } else {
        cout << "\033[38;5;51m  ║\033[0m  \033[38;5;245mNo payload attached"
             << std::string(40, ' ') << "\033[38;5;51m║\033[0m\n";
    }

    cout << "\033[38;5;51m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;51m  ║    \033[38;5;117mEVASION MODULE\033[38;5;51m                                            ║\033[0m\n";
    cout << "\033[38;5;51m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";

    if (malware->evasionModule) {
        cout << "\033[38;5;51m  ║\033[0m  \033[38;5;117mTechnique       : \033[97m"
             << left << setw(41) << malware->evasionModule->getTechnique()
             << "\033[38;5;51m║\033[0m\n";

        int level = malware->evasionModule->getSophisticationLevel();
        cout << "\033[38;5;51m  ║\033[0m  \033[38;5;117mSophistication  : \033[0m";
        for (int i = 0; i < level; ++i)  cout << "\033[38;5;196m█\033[0m";
        for (int i = level; i < 10; ++i) cout << "\033[38;5;240m░\033[0m";
        cout << " " << level << "/10" << std::string(28, ' ')
             << "\033[38;5;51m║\033[0m\n";
    } else {
        cout << "\033[38;5;51m  ║\033[0m  \033[38;5;245mNo evasion module attached"
             << std::string(33, ' ') << "\033[38;5;51m║\033[0m\n";
    }

    cout << "\033[38;5;51m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";
}

void ForensicAnalyzer::analyzeCampaign(const std::vector<Malware*>& campaign) const {
    if (campaign.empty()) {
        cout << "\033[38;5;214m  [WARNING] No malware samples loaded for analysis.\033[0m\n";
        return;
    }

    cout << "\n";
    cout << "\033[38;5;196m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;196m  ║        \033[1;97m🔬  FULL CAMPAIGN FORENSIC ANALYSIS  🔬\033[38;5;196m               ║\033[0m\n";
    cout << "\033[38;5;196m  ║        \033[38;5;245mSamples: " << left << setw(3) << campaign.size()
         << "                                          \033[38;5;196m║\033[0m\n";
    cout << "\033[38;5;196m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n";

    int totalSeverity = 0;
    int criticalCount = 0;
    int executedCount = 0;

    for (size_t i = 0; i < campaign.size(); ++i) {
        cout << "\033[38;5;240m  ──── Sample " << (i + 1) << " / " << campaign.size()
             << " ────\033[0m\n";
        generateReport(campaign[i]);

        int sev = campaign[i]->getSeverity();
        totalSeverity += sev;
        if (sev >= 9) ++criticalCount;
        if (campaign[i]->isCompleted()) ++executedCount;
    }

    double avgSeverity = static_cast<double>(totalSeverity) / campaign.size();

    cout << "\033[38;5;196m  ╔══════════════════════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;196m  ║        \033[1;97m📊  CAMPAIGN SUMMARY  📊\033[38;5;196m                              ║\033[0m\n";
    cout << "\033[38;5;196m  ╠══════════════════════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;196m  ║\033[0m  \033[38;5;117mTotal Samples    : \033[97m"
         << left << setw(40) << campaign.size() << "\033[38;5;196m║\033[0m\n";
    cout << "\033[38;5;196m  ║\033[0m  \033[38;5;117mExecuted         : \033[32m"
         << left << setw(40) << executedCount << "\033[38;5;196m║\033[0m\n";
    cout << "\033[38;5;196m  ║\033[0m  \033[38;5;117mCritical Threats : \033[38;5;196m"
         << left << setw(40) << criticalCount << "\033[38;5;196m║\033[0m\n";
    cout << "\033[38;5;196m  ║\033[0m  \033[38;5;117mAvg. Severity    : \033[38;5;214m"
         << std::fixed << std::setprecision(1) << avgSeverity << "/10"
         << std::string(35, ' ') << "\033[38;5;196m║\033[0m\n";
    cout << "\033[38;5;196m  ║\033[0m  \033[38;5;117mOverall Rating   : "
         << classifyThreat(static_cast<int>(avgSeverity))
         << std::string(22, ' ') << "\033[38;5;196m║\033[0m\n";
    cout << "\033[38;5;196m  ╚══════════════════════════════════════════════════════════════╝\033[0m\n\n";
}
