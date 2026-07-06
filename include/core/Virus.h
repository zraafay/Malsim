#ifndef VIRUS_H
#define VIRUS_H

#include "Malware.h"

class Virus : public Malware {
private:
    int         infectedFileCount;
    std::string scanPaths;
    std::string propagatePaths;

public:
    Virus();
    Virus(const std::string& name,
          const std::string& signature,
          const std::string& c2Address,
          Payload* payload,
          EvasionModule* evasionModule,
          const std::string& scanPaths       = "/usr/bin;/usr/local/bin",
          const std::string& propagatePaths  = "/media;/mnt");

    ~Virus() override;

    void execute()      override;
    void propagate()    override;
    void evade()        override;
    int  getSeverity()  const override;

    int  getInfectedFileCount() const;
};

#endif // VIRUS_H
