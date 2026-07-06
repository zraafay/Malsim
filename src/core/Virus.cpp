#include "../../include/core/Virus.h"
#include <cstdlib>

using std::string;
using std::cout;
using std::endl;

Virus::Virus() : Malware(), infectedFileCount(0),
    scanPaths("/usr/bin;/usr/local/bin"), propagatePaths("/media;/mnt") {}

Virus::Virus(const string& name,
             const string& signature,
             const string& c2Address,
             Payload* payload,
             EvasionModule* evasionModule,
             const string& scanPaths,
             const string& propagatePaths)
    : Malware(name, signature, c2Address, payload, evasionModule),
      infectedFileCount(0),
      scanPaths(scanPaths),
      propagatePaths(propagatePaths) {}

Virus::~Virus() {
    cout << "  \033[38;5;208m[~Virus]\033[0m  Cleaning up virus \""
         << getName() << "\" (" << infectedFileCount << " files infected)" << endl;
}

void Virus::execute() {
    infectedFileCount = 50 + (std::rand() % 451);

    cout << "\033[38;5;196m  [EXECUTE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Injecting payload into host executables...\n"
         << "    \033[38;5;245m► Scanning paths: " << scanPaths << "\033[0m\n"
         << "    \033[38;5;245m► Attaching parasitic code to ELF headers\033[0m\n"
         << "    \033[38;5;245m► Modifying entry point to redirect execution\033[0m\n"
         << "    \033[32m► " << infectedFileCount
         << " files successfully infected [SIMULATED]\033[0m\n";

    if (getPayload()) {
        cout << "    \033[38;5;141m► Deploying payload: "
             << getPayload()->getName() << "\033[0m\n";
    }

    markCompleted();
}

void Virus::propagate() {
    cout << "\033[38;5;214m  [PROPAGATE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Spreading via infected removable media & shared drives...\n"
         << "    \033[38;5;245m► Enumerating mounted volumes: " << propagatePaths << "\033[0m\n"
         << "    \033[38;5;245m► Copying infected binaries to shared folders\033[0m\n"
         << "    \033[38;5;245m► Planting autorun hooks on removable drives\033[0m\n"
         << "    \033[32m► Propagation vectors established [SIMULATED]\033[0m\n";
}

void Virus::evade() {
    cout << "\033[38;5;129m  [EVADE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Deploying evasion techniques...\n"
         << "    \033[38;5;245m► Mutating code signature with polymorphic engine\033[0m\n"
         << "    \033[38;5;245m► Re-encrypting payload with randomized key\033[0m\n"
         << "    \033[38;5;245m► Altering PE section headers to avoid heuristics\033[0m\n";

    if (getEvasionModule()) {
        cout << "    \033[38;5;117m► Active technique: "
             << getEvasionModule()->getTechnique()
             << " (Level " << getEvasionModule()->getSophisticationLevel() << ")\033[0m\n";
    }

    cout << "    \033[32m► Signature successfully mutated [SIMULATED]\033[0m\n";
}

int Virus::getSeverity() const {
    int base = 5;
    if (getEvasionModule()) {
        base += getEvasionModule()->getSophisticationLevel() / 3;
    }
    return (base > 10) ? 10 : base;
}

int Virus::getInfectedFileCount() const { return infectedFileCount; }
