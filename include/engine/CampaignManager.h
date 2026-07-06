#ifndef CAMPAIGNMANAGER_H
#define CAMPAIGNMANAGER_H

#include "../core/Malware.h"
#include "../core/InfectionLog.h"
#include <vector>
#include <string>

class CampaignManager {
private:
    std::vector<Malware*>      campaign;
    std::vector<InfectionLog*> infectionLogs;
    std::vector<std::string>   victimPool;

    void loadVictims(const std::string& path);

public:
    CampaignManager();
    ~CampaignManager();

    void addMalware(Malware* malware);
    void launchCampaign();
    void clearCampaign();

    void generateInfectionLogs();
    void compareInfectionLogs() const;

    std::vector<Malware*>&      getCampaign();
    std::vector<InfectionLog*>& getInfectionLogs();
    int                         getCampaignSize() const;
    bool                        isCampaignLoaded() const;
    bool                        isCampaignLaunched() const;

    void displayCampaignSummary() const;
};

#endif // CAMPAIGNMANAGER_H
