#ifndef INFECTIONLOG_H
#define INFECTIONLOG_H

#include <string>
#include <vector>
#include <iostream>

class InfectionLog {
private:
    std::string              malwareName;
    std::vector<std::string> victims;

public:
    InfectionLog();
    InfectionLog(const std::string& malwareName);
    ~InfectionLog();

    std::string              getMalwareName()  const;
    std::vector<std::string> getVictims()      const;
    int                      getVictimCount()  const;

    void setMalwareName(const std::string& name);
    void addVictim(const std::string& victim);

    void display() const;

    bool operator<(const InfectionLog& other) const;

    friend std::ostream& operator<<(std::ostream& os, const InfectionLog& log);
};

#endif // INFECTIONLOG_H
