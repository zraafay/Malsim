#ifndef CONFIGPARSER_H
#define CONFIGPARSER_H

#include "CampaignManager.h"
#include "MalwareClassifier.h"
#include <string>
#include <map>
#include <stdexcept>

class ConfigParser {
private:
    std::string filePath;

    std::string trim(const std::string& str) const;
    std::vector<std::string> splitCSV(const std::string& line) const;

public:
    ConfigParser();
    ConfigParser(const std::string& filePath);
    ~ConfigParser();

    bool parseFile(CampaignManager& manager);
    std::map<std::string, std::string> loadAppConfig(const std::string& configPath) const;

    void        setFilePath(const std::string& path);
    std::string getFilePath() const;
};

#endif // CONFIGPARSER_H
