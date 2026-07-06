#ifndef FORENSICANALYZER_H
#define FORENSICANALYZER_H

#include "../core/Malware.h"
#include "../core/InfectionLog.h"
#include <vector>

class ForensicAnalyzer {
public:
    ForensicAnalyzer();
    ~ForensicAnalyzer();

    void generateReport(const Malware* malware) const;
    void analyzeCampaign(const std::vector<Malware*>& campaign) const;
    std::string classifyThreat(int severity) const;
    void printSeparator() const;
};

#endif // FORENSICANALYZER_H
