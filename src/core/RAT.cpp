#include "../../include/core/RAT.h"
#include <cstdlib>

using std::string;
using std::cout;
using std::endl;

RAT::RAT()
    : Trojan(), backdoorPort(4444), isBackdoorOpen(false), c2Channel("Encrypted-TCP") {}

RAT::RAT(const string& name,
         const string& signature,
         const string& c2Address,
         Payload* payload,
         EvasionModule* evasionModule,
         const string& disguiseName,
         const string& c2Channel,
         int backdoorPort)
    : Trojan(name, signature, c2Address, payload, evasionModule, disguiseName),
      backdoorPort(backdoorPort),
      isBackdoorOpen(false),
      c2Channel(c2Channel) {}

RAT::~RAT() {
    cout << "  \033[38;5;208m[~RAT]\033[0m  Closing backdoor on port "
         << backdoorPort << " for \"" << getName() << "\"" << endl;
}

void RAT::execute() {
    cout << "\033[38;5;196m  [EXECUTE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Remote Access Trojan fully activated...\n"
         << "    \033[38;5;245m► Phase 1: Establishing reverse shell via backdoor\033[0m\n";

    openBackdoor();

    cout << "    \033[38;5;245m► Phase 2: Installing keylogger module\033[0m\n"
         << "    \033[38;5;245m► Phase 3: Enabling screen capture (30 sec intervals)\033[0m\n"
         << "    \033[38;5;245m► Phase 4: Mapping file system for exfiltration targets\033[0m\n"
         << "    \033[38;5;245m► Phase 5: Exfiltrating browser credentials and cookies\033[0m\n";

    if (getPayload()) {
        cout << "    \033[38;5;141m► Active payload: "
             << getPayload()->getName() << " (" << getPayload()->getType() << ")\033[0m\n";
    }

    cout << "    \033[32m► Full remote access established [SIMULATED]\033[0m\n";
    markCompleted();
}

void RAT::propagate() {
    cout << "\033[38;5;214m  [PROPAGATE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — RAT propagation via trojanized software updates...\n"
         << "    \033[38;5;245m► Compromising internal update server\033[0m\n"
         << "    \033[38;5;245m► Injecting RAT into legitimate software packages\033[0m\n"
         << "    \033[38;5;245m► Supply-chain attack: poisoning CI/CD pipeline\033[0m\n"
         << "    \033[38;5;245m► Distributing via spear-phishing to high-value targets\033[0m\n"
         << "    \033[32m► Propagation channels active [SIMULATED]\033[0m\n";
}

void RAT::evade() {
    cout << "\033[38;5;129m  [EVADE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — RAT evasion and persistence...\n"
         << "    \033[38;5;245m► Installing as a Windows service (" << getDisguiseName() << ")\033[0m\n"
         << "    \033[38;5;245m► Using " << c2Channel << " for covert C2 channel\033[0m\n"
         << "    \033[38;5;245m► Traffic blending: mimicking encrypted protocol patterns\033[0m\n"
         << "    \033[38;5;245m► Memory-only execution: no files on disk\033[0m\n";

    if (getEvasionModule()) {
        cout << "    \033[38;5;117m► Active technique: "
             << getEvasionModule()->getTechnique()
             << " (Level " << getEvasionModule()->getSophisticationLevel() << ")\033[0m\n";
    }

    cout << "    \033[32m► RAT operating in stealth mode [SIMULATED]\033[0m\n";
}

int RAT::getSeverity() const {
    int base = 8;
    if (getEvasionModule()) {
        base += getEvasionModule()->getSophisticationLevel() / 5;
    }
    return (base > 10) ? 10 : base;
}

void RAT::openBackdoor() {
    isBackdoorOpen = true;

    cout << "\033[38;5;196m  [BACKDOOR]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Opening persistent backdoor...\n"
         << "    \033[38;5;245m► Binding reverse shell listener on port " << backdoorPort << "\033[0m\n"
         << "    \033[38;5;245m► Protocol: " << c2Channel << " with heartbeat (30s interval)\033[0m\n"
         << "    \033[38;5;245m► C2 endpoint: " << getC2Address() << "\033[0m\n"
         << "    \033[32m► Backdoor OPEN on port " << backdoorPort
         << " [SIMULATED]\033[0m\n";
}

int  RAT::getBackdoorPort()   const { return backdoorPort; }
bool RAT::getIsBackdoorOpen() const { return isBackdoorOpen; }
