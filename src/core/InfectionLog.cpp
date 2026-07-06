#include "../../include/core/InfectionLog.h"
#include <iomanip>

using std::string;
using std::vector;
using std::cout;
using std::endl;

InfectionLog::InfectionLog()
    : malwareName("Unassigned") {}

InfectionLog::InfectionLog(const string& malwareName)
    : malwareName(malwareName) {}

InfectionLog::~InfectionLog() {
    cout << "  \033[38;5;208m[~InfectionLog]\033[0m  Purging infection log for \""
         << malwareName << "\" (" << victims.size() << " records)" << endl;
}

string         InfectionLog::getMalwareName() const { return malwareName; }
vector<string> InfectionLog::getVictims()     const { return victims; }
int            InfectionLog::getVictimCount() const { return static_cast<int>(victims.size()); }

void InfectionLog::setMalwareName(const string& name) { malwareName = name; }
void InfectionLog::addVictim(const string& victim)    { victims.push_back(victim); }

void InfectionLog::display() const {
    cout << "\033[38;5;222m  ╔══════════════════════════════════════════════╗\033[0m\n";
    cout << "\033[38;5;222m  ║ \033[1;97mInfection Log : \033[38;5;196m"
         << std::left << std::setw(28) << malwareName << "\033[38;5;222m║\033[0m\n";
    cout << "\033[38;5;222m  ╠══════════════════════════════════════════════╣\033[0m\n";
    cout << "\033[38;5;222m  ║ \033[38;5;117mVictim Count  : \033[97m"
         << std::left << std::setw(28) << victims.size() << "\033[38;5;222m║\033[0m\n";

    for (size_t i = 0; i < victims.size(); ++i) {
        cout << "\033[38;5;222m  ║ \033[38;5;245m  [" << std::setw(2) << std::right << (i + 1)
             << "] \033[38;5;156m" << std::left << std::setw(36) << victims[i]
             << "\033[38;5;222m║\033[0m\n";
    }

    cout << "\033[38;5;222m  ╚══════════════════════════════════════════════╝\033[0m\n";
}

bool InfectionLog::operator<(const InfectionLog& other) const {
    return this->victims.size() < other.victims.size();
}

std::ostream& operator<<(std::ostream& os, const InfectionLog& log) {
    os << "\033[38;5;222m[InfectionLog]\033[0m " << log.malwareName
       << " | Victims: " << log.victims.size();
    for (size_t i = 0; i < log.victims.size(); ++i) {
        os << "\n    \033[38;5;245m" << (i + 1) << ". " << log.victims[i] << "\033[0m";
    }
    return os;
}
