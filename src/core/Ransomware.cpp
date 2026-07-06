#include "../../include/core/Ransomware.h"
#include <cstdlib>
#include <iomanip>

using std::string;
using std::cout;
using std::endl;

Ransomware::Ransomware()
    : Malware(), ransomAmountBTC(0.0), encryptedFileCount(0),
      targetExtensions(".docx;.xlsx;.pdf"),
      encryptionAlgo("AES-256+RSA-2048"),
      exploitName("EternalBlue/MS17-010") {}

Ransomware::Ransomware(const string& name,
                       const string& signature,
                       const string& c2Address,
                       Payload* payload,
                       EvasionModule* evasionModule,
                       const string& targetExtensions,
                       const string& encryptionAlgo,
                       const string& exploitName)
    : Malware(name, signature, c2Address, payload, evasionModule),
      ransomAmountBTC(0.5 + static_cast<double>(std::rand() % 100) / 10.0),
      encryptedFileCount(0),
      targetExtensions(targetExtensions),
      encryptionAlgo(encryptionAlgo),
      exploitName(exploitName) {}

Ransomware::~Ransomware() {
    cout << "  \033[38;5;208m[~Ransomware]\033[0m  Wiping encryption keys for \""
         << getName() << "\"" << endl;
}

void Ransomware::execute() {
    encryptedFileCount = 1000 + (std::rand() % 9001);

    cout << "\033[38;5;196m  [EXECUTE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Initiating encryption campaign...\n"
         << "    \033[38;5;245m► Target extensions: " << targetExtensions << "\033[0m\n"
         << "    \033[38;5;245m► Encryption scheme: " << encryptionAlgo << "\033[0m\n"
         << "    \033[38;5;245m► Encrypting files across all volumes...\033[0m\n"
         << "    \033[32m► " << encryptedFileCount
         << " files encrypted [SIMULATED]\033[0m\n"
         << "    \033[38;5;196m► Ransom note deployed: READ_ME_OR_LOSE_FILES.txt\033[0m\n"
         << "    \033[38;5;214m► Demanded: " << std::fixed << std::setprecision(2)
         << ransomAmountBTC << " BTC\033[0m\n";

    if (getPayload()) {
        cout << "    \033[38;5;141m► Payload module: "
             << getPayload()->getName() << " (" << getPayload()->getType() << ")\033[0m\n";
    }

    markCompleted();
}

void Ransomware::propagate() {
    cout << "\033[38;5;214m  [PROPAGATE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Lateral movement via SMB and WMI...\n"
         << "    \033[38;5;245m► Scanning local subnet for open port 445 (SMB)\033[0m\n"
         << "    \033[38;5;245m► Exploit: " << exploitName << "\033[0m\n"
         << "    \033[38;5;245m► Deploying ransomware dropper to admin$ shares\033[0m\n"
         << "    \033[38;5;245m► Using PsExec for remote execution\033[0m\n"
         << "    \033[32m► Lateral propagation complete [SIMULATED]\033[0m\n";
}

void Ransomware::evade() {
    cout << "\033[38;5;129m  [EVADE]\033[0m \033[1m" << getName() << "\033[0m"
         << " — Activating anti-forensic measures...\n"
         << "    \033[38;5;245m► Deleting Volume Shadow Copies (vssadmin)\033[0m\n"
         << "    \033[38;5;245m► Clearing Windows Event Logs\033[0m\n"
         << "    \033[38;5;245m► Disabling Windows Defender real-time protection\033[0m\n"
         << "    \033[38;5;245m► Wiping $MFT timestamps to hinder timeline analysis\033[0m\n";

    if (getEvasionModule()) {
        cout << "    \033[38;5;117m► Active technique: "
             << getEvasionModule()->getTechnique()
             << " (Level " << getEvasionModule()->getSophisticationLevel() << ")\033[0m\n";
    }

    cout << "    \033[32m► Anti-forensic measures deployed [SIMULATED]\033[0m\n";
}

int Ransomware::getSeverity() const {
    int base = 8;
    if (getEvasionModule()) {
        base += getEvasionModule()->getSophisticationLevel() / 5;
    }
    return (base > 10) ? 10 : base;
}

double Ransomware::getRansomAmountBTC()    const { return ransomAmountBTC; }
int    Ransomware::getEncryptedFileCount() const { return encryptedFileCount; }
