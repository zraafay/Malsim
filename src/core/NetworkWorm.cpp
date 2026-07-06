#include "../../include/core/NetworkWorm.h"
#include <cstdlib>

using std::string;
using std::cout;
using std::endl;

NetworkWorm::NetworkWorm()
    : Worm(), targetProtocol("TCP"), targetPorts("80;443"), wanHostsScanned(0) {}

NetworkWorm::NetworkWorm(const string& name,
                         const string& signature,
                         const string& c2Address,
                         Payload* payload,
                         EvasionModule* evasionModule,
                         const string& scanSubnet,
                         const string& targetProtocol,
                         const string& targetPorts)
    : Worm(name, signature, c2Address, payload, evasionModule, scanSubnet, "", ""),
      targetProtocol(targetProtocol),
      targetPorts(targetPorts),
      wanHostsScanned(0) {}

NetworkWorm::~NetworkWorm() {
    cout << "  \033[38;5;208m[~NetworkWorm]\033[0m  Terminating network worm \""
         << getName() << "\" (scanned " << wanHostsScanned << " WAN hosts)" << endl;
}

void NetworkWorm::execute() {
    cout << "\033[38;5;196m  [EXECUTE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Network worm: full-spectrum attack initiated...\n"
         << "    \033[38;5;245m► Phase 1: WAN reconnaissance (calling scanWAN)\033[0m\n";

    scanWAN();

    cout << "    \033[38;5;245m► Phase 2: Exploiting discovered services\033[0m\n"
         << "    \033[38;5;245m► Phase 3: Deploying payload to compromised infrastructure\033[0m\n";

    if (getPayload()) {
        cout << "    \033[38;5;141m► Payload: "
             << getPayload()->getName() << " (" << getPayload()->getType() << ")\033[0m\n";
    }

    cout << "    \033[32m► Multi-phase attack complete [SIMULATED]\033[0m\n";
    markCompleted();
}

void NetworkWorm::propagate() {
    cout << "\033[38;5;214m  [PROPAGATE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — WAN-level propagation...\n"
         << "    \033[38;5;245m► Target subnet: " << getTargetSubnet() << "\033[0m\n"
         << "    \033[38;5;245m► Protocol stack: " << targetProtocol << "\033[0m\n"
         << "    \033[38;5;245m► Exploiting zero-day in target protocol stack\033[0m\n"
         << "    \033[38;5;245m► Deploying worm payload via buffer overflow\033[0m\n"
         << "    \033[38;5;245m► Rate: scanning " << (1000 + std::rand() % 9000) << " IPs/sec\033[0m\n"
         << "    \033[32m► Internet-scale propagation active [SIMULATED]\033[0m\n";
}

void NetworkWorm::evade() {
    cout << "\033[38;5;129m  [EVADE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Advanced network evasion...\n"
         << "    \033[38;5;245m► Using rootkit to hide network sockets from netstat\033[0m\n"
         << "    \033[38;5;245m► Encrypting C2 traffic with custom TLS tunnel\033[0m\n"
         << "    \033[38;5;245m► Patching vulnerable service post-exploitation to prevent re-entry\033[0m\n"
         << "    \033[38;5;245m► Deploying kernel-level rootkit for persistence\033[0m\n";

    if (getEvasionModule()) {
        cout << "    \033[38;5;117m► Active technique: "
             << getEvasionModule()->getTechnique()
             << " (Level " << getEvasionModule()->getSophisticationLevel() << ")\033[0m\n";
    }

    cout << "    \033[32m► Network-level evasion active [SIMULATED]\033[0m\n";
}

int NetworkWorm::getSeverity() const {
    int base = 9;
    if (getEvasionModule()) {
        base += getEvasionModule()->getSophisticationLevel() / 10;
    }
    return (base > 10) ? 10 : base;
}

void NetworkWorm::scanWAN() {
    wanHostsScanned = 5000 + (std::rand() % 45001);

    cout << "\033[38;5;51m  [SCAN-WAN]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Wide-area network scan initiated...\n"
         << "    \033[38;5;245m► Protocol: " << targetProtocol << "\033[0m\n"
         << "    \033[38;5;245m► Scanning random /8 blocks across global IP space\033[0m\n"
         << "    \033[38;5;245m► Targeting ports: " << targetPorts << "\033[0m\n"
         << "    \033[38;5;245m► Fingerprinting industrial control systems\033[0m\n"
         << "    \033[32m► " << wanHostsScanned
         << " WAN hosts scanned [SIMULATED]\033[0m\n";
}

std::string NetworkWorm::getTargetProtocol()  const { return targetProtocol; }
std::string NetworkWorm::getTargetPorts()      const { return targetPorts; }
int         NetworkWorm::getWanHostsScanned()  const { return wanHostsScanned; }
