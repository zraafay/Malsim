#ifndef RAT_H
#define RAT_H

#include "Trojan.h"

class RAT : public Trojan {
private:
    int         backdoorPort;
    bool        isBackdoorOpen;
    std::string c2Channel;

public:
    RAT();
    RAT(const std::string& name,
        const std::string& signature,
        const std::string& c2Address,
        Payload* payload,
        EvasionModule* evasionModule,
        const std::string& disguiseName = "svchost.exe",
        const std::string& c2Channel   = "Encrypted-TCP",
        int                backdoorPort = 4444);

    ~RAT() override;

    void execute()      override;
    void propagate()    override;
    void evade()        override;
    int  getSeverity()  const override;

    void openBackdoor();

    int  getBackdoorPort()  const;
    bool getIsBackdoorOpen() const;
};

#endif // RAT_H
