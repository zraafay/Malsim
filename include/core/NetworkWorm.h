#ifndef NETWORKWORM_H
#define NETWORKWORM_H

#include "Worm.h"

class NetworkWorm : public Worm {
private:
    std::string targetProtocol;
    std::string targetPorts;
    int         wanHostsScanned;

public:
    NetworkWorm();
    NetworkWorm(const std::string& name,
                const std::string& signature,
                const std::string& c2Address,
                Payload* payload,
                EvasionModule* evasionModule,
                const std::string& scanSubnet     = "0.0.0.0/0",
                const std::string& targetProtocol = "TCP/UDP",
                const std::string& targetPorts    = "80;443");

    ~NetworkWorm() override;

    void execute()      override;
    void propagate()    override;
    void evade()        override;
    int  getSeverity()  const override;

    void scanWAN();

    std::string getTargetProtocol() const;
    std::string getTargetPorts()    const;
    int         getWanHostsScanned() const;
};

#endif // NETWORKWORM_H
