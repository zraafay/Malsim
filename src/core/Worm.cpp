#include "../../include/core/Worm.h"
#include <cstdlib>

using std::string;
using std::cout;
using std::endl;

Worm::Worm() : Malware(), replicationRate(0), hostsCompromised(0),
    targetSubnet("192.168.0.0/16"), targetServices("SSH;RPC;DCOM"), exploitName("Unknown") {}

Worm::Worm(const string& name,
           const string& signature,
           const string& c2Address,
           Payload* payload,
           EvasionModule* evasionModule,
           const string& targetSubnet,
           const string& targetServices,
           const string& exploitName)
    : Malware(name, signature, c2Address, payload, evasionModule),
      replicationRate(10 + std::rand() % 91),
      hostsCompromised(0),
      targetSubnet(targetSubnet),
      targetServices(targetServices),
      exploitName(exploitName) {}

Worm::~Worm() {
    cout << "  \033[38;5;208m[~Worm]\033[0m  Terminating worm \""
         << getName() << "\" (" << hostsCompromised << " hosts compromised)" << endl;
}

void Worm::execute() {
    hostsCompromised = 100 + (std::rand() % 901);

    cout << "\033[38;5;196m  [EXECUTE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Self-replicating worm activated...\n"
         << "    \033[38;5;245m► Scanning local ARP table for live hosts\033[0m\n"
         << "    \033[38;5;245m► Exploiting vulnerable services on open ports\033[0m\n"
         << "    \033[38;5;245m► Injecting replication payload into target memory\033[0m\n"
         << "    \033[38;5;245m► Replication rate: " << replicationRate << " hosts/sec\033[0m\n"
         << "    \033[32m► " << hostsCompromised
         << " hosts compromised [SIMULATED]\033[0m\n";

    if (getPayload()) {
        cout << "    \033[38;5;141m► Payload deployed: "
             << getPayload()->getName() << "\033[0m\n";
    }

    markCompleted();
}

void Worm::propagate() {
    cout << "\033[38;5;214m  [PROPAGATE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Autonomous network propagation...\n"
         << "    \033[38;5;245m► Performing SYN scan on subnet " << targetSubnet << "\033[0m\n"
         << "    \033[38;5;245m► Targeting services: " << targetServices << "\033[0m\n"
         << "    \033[38;5;245m► Exploit vector: " << exploitName << "\033[0m\n"
         << "    \033[38;5;245m► Worm copies itself to /tmp on each new host\033[0m\n"
         << "    \033[32m► Network propagation in progress [SIMULATED]\033[0m\n";
}

void Worm::evade() {
    cout << "\033[38;5;129m  [EVADE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Worm evasion sequence initiated...\n"
         << "    \033[38;5;245m► Rotating process names to mimic system services\033[0m\n"
         << "    \033[38;5;245m► Clearing /var/log entries related to exploitation\033[0m\n"
         << "    \033[38;5;245m► Using encrypted channels for C2 communication\033[0m\n";

    if (getEvasionModule()) {
        cout << "    \033[38;5;117m► Active technique: "
             << getEvasionModule()->getTechnique()
             << " (Level " << getEvasionModule()->getSophisticationLevel() << ")\033[0m\n";
    }

    cout << "    \033[32m► Evasion layer active [SIMULATED]\033[0m\n";
}

int Worm::getSeverity() const {
    int base = 6;
    if (getEvasionModule()) {
        base += getEvasionModule()->getSophisticationLevel() / 4;
    }
    return (base > 10) ? 10 : base;
}

int         Worm::getReplicationRate()  const { return replicationRate; }
int         Worm::getHostsCompromised() const { return hostsCompromised; }
std::string Worm::getTargetSubnet()    const { return targetSubnet; }
std::string Worm::getTargetServices()  const { return targetServices; }
std::string Worm::getExploitName()     const { return exploitName; }
