#ifndef TROJAN_H
#define TROJAN_H

#include "Malware.h"

class Trojan : public Malware {
private:
    std::string disguiseName;

public:
    Trojan();
    Trojan(const std::string& name,
           const std::string& signature,
           const std::string& c2Address,
           Payload* payload,
           EvasionModule* evasionModule,
           const std::string& disguiseName = "svchost.exe");

    ~Trojan() override;

    void execute()      override;
    void propagate()    override;
    void evade()        override;
    int  getSeverity()  const override;

    std::string getDisguiseName() const;
};

#endif // TROJAN_H
