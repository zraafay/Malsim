#ifndef RANSOMWARE_H
#define RANSOMWARE_H

#include "Malware.h"

class Ransomware : public Malware {
private:
    double      ransomAmountBTC;
    int         encryptedFileCount;
    std::string targetExtensions;
    std::string encryptionAlgo;
    std::string exploitName;

public:
    Ransomware();
    Ransomware(const std::string& name,
               const std::string& signature,
               const std::string& c2Address,
               Payload* payload,
               EvasionModule* evasionModule,
               const std::string& targetExtensions = ".docx;.xlsx;.pdf",
               const std::string& encryptionAlgo   = "AES-256+RSA-2048",
               const std::string& exploitName      = "EternalBlue/MS17-010");

    ~Ransomware() override;

    void execute()      override;
    void propagate()    override;
    void evade()        override;
    int  getSeverity()  const override;

    double getRansomAmountBTC()   const;
    int    getEncryptedFileCount() const;
};

#endif // RANSOMWARE_H
