#include "../../include/core/EvasionModule.h"

using std::string;
using std::cout;
using std::endl;

EvasionModule::EvasionModule()
    : technique("None"), sophisticationLevel(0) {}

EvasionModule::EvasionModule(const string& technique, int sophisticationLevel)
    : technique(technique), sophisticationLevel(sophisticationLevel) {}

EvasionModule::~EvasionModule() {
    cout << "  \033[38;5;208m[~EvasionModule]\033[0m  Releasing evasion module \""
         << technique << "\" (level " << sophisticationLevel << ")" << endl;
}

string EvasionModule::getTechnique()           const { return technique; }
int    EvasionModule::getSophisticationLevel() const { return sophisticationLevel; }

void EvasionModule::setTechnique(const string& technique) {
    this->technique = technique;
}
void EvasionModule::setSophisticationLevel(int level) {
    if (level < 1)  level = 1;
    if (level > 10) level = 10;
    this->sophisticationLevel = level;
}

void EvasionModule::display() const {
    cout << "\033[38;5;117m    ├── Technique    : \033[0m" << technique << "\n"
         << "\033[38;5;117m    └── Sophisticatn : \033[0m";

    for (int i = 0; i < sophisticationLevel; ++i) cout << "\033[38;5;196m█\033[0m";
    for (int i = sophisticationLevel; i < 10; ++i) cout << "\033[38;5;240m░\033[0m";
    cout << " " << sophisticationLevel << "/10\n";
}

std::ostream& operator<<(std::ostream& os, const EvasionModule& em) {
    os << "[Evasion] " << em.technique << " | Level " << em.sophisticationLevel << "/10";
    return os;
}
