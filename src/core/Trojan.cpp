#include "../../include/core/Trojan.h"

using std::string;
using std::cout;
using std::endl;

Trojan::Trojan() : Malware(), disguiseName("svchost.exe") {}

Trojan::Trojan(const string& name,
               const string& signature,
               const string& c2Address,
               Payload* payload,
               EvasionModule* evasionModule,
               const string& disguiseName)
    : Malware(name, signature, c2Address, payload, evasionModule),
      disguiseName(disguiseName) {}

Trojan::~Trojan() {
    cout << "  \033[38;5;208m[~Trojan]\033[0m  Removing trojan \""
         << getName() << "\" (disguised as \"" << disguiseName << "\")" << endl;
}

void Trojan::execute() {
    cout << "\033[38;5;196m  [EXECUTE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Trojan activation sequence...\n"
         << "    \033[38;5;245m► Masquerading as: \"" << disguiseName << "\"\033[0m\n"
         << "    \033[38;5;245m► User executes fake installer → payload drops to AppData\033[0m\n"
         << "    \033[38;5;245m► Establishing persistence via registry Run key\033[0m\n"
         << "    \033[38;5;245m► Initiating C2 beacon to " << getC2Address() << "\033[0m\n"
         << "    \033[32m► Trojan successfully embedded in system [SIMULATED]\033[0m\n";

    if (getPayload()) {
        cout << "    \033[38;5;141m► Payload module: "
             << getPayload()->getName() << " (" << getPayload()->getType() << ")\033[0m\n";
    }

    markCompleted();
}

void Trojan::propagate() {
    cout << "\033[38;5;214m  [PROPAGATE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Social engineering propagation...\n"
         << "    \033[38;5;245m► Crafting phishing emails with trojanized attachment\033[0m\n"
         << "    \033[38;5;245m► Hosting watering-hole exploit on compromised website\033[0m\n"
         << "    \033[38;5;245m► Injecting malicious ads via ad network compromise\033[0m\n"
         << "    \033[32m► Delivery channels active [SIMULATED]\033[0m\n";
}

void Trojan::evade() {
    cout << "\033[38;5;129m  [EVADE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Trojan evasion measures...\n"
         << "    \033[38;5;245m► Signed with stolen code-signing certificate\033[0m\n"
         << "    \033[38;5;245m► UPX packing with custom stub to bypass static analysis\033[0m\n"
         << "    \033[38;5;245m► Delayed execution: sleeps 10 min before payload drop\033[0m\n";

    if (getEvasionModule()) {
        cout << "    \033[38;5;117m► Active technique: "
             << getEvasionModule()->getTechnique()
             << " (Level " << getEvasionModule()->getSophisticationLevel() << ")\033[0m\n";
    }

    cout << "    \033[32m► Evasion measures active [SIMULATED]\033[0m\n";
}

int Trojan::getSeverity() const {
    int base = 6;
    if (getEvasionModule()) {
        base += getEvasionModule()->getSophisticationLevel() / 4;
    }
    return (base > 10) ? 10 : base;
}

string Trojan::getDisguiseName() const { return disguiseName; }
