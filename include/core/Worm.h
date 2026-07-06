#ifndef WORM_H
#define WORM_H

#include "Malware.h"

class Worm : public Malware {
private:
    int         replicationRate;
    int         hostsCompromised;
    std::string targetSubnet;
    std::string targetServices;
    std::string exploitName;

public:
    Worm();
    Worm(const std::string& name,
         const std::string& signature,
         const std::string& c2Address,
         Payload* payload,
         EvasionModule* evasionModule,
         const std::string& targetSubnet   = "192.168.0.0/16",
         const std::string& targetServices = "SSH;RPC;DCOM",
         const std::string& exploitName    = "Unknown");

    ~Worm() override;

    void execute()      override;
    void propagate()    override;
    void evade()        override;
    int  getSeverity()  const override;

    int         getReplicationRate()  const;
    int         getHostsCompromised() const;
    std::string getTargetSubnet()      const;
    std::string getTargetServices()    const;
    std::string getExploitName()       const;
};

#endif // WORM_H
