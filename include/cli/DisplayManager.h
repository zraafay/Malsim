#ifndef DISPLAYMANAGER_H
#define DISPLAYMANAGER_H

#include "../engine/CampaignManager.h"
#include "../engine/ConfigParser.h"
#include "../engine/ForensicAnalyzer.h"
#include "../engine/MalwareClassifier.h"

class DisplayManager {
private:
    CampaignManager  campaignManager;
    ConfigParser     configParser;
    ForensicAnalyzer forensicAnalyzer;
    bool             isRunning;

    void clearScreen()   const;
    void displayBanner() const;
    void displayMenu()   const;
    void pressEnterToContinue() const;

    void handleLoadConfig();
    void handleLaunchCampaign();
    void handleViewReports();
    void handleCompareInfectionLogs();
    void handleAutoClassify();
    void handleExit();

public:
    DisplayManager();
    ~DisplayManager();

    void run();
};

#endif // DISPLAYMANAGER_H

