#ifndef EVASIONMODULE_H
#define EVASIONMODULE_H

#include <string>
#include <iostream>

class EvasionModule {
private:
    std::string technique;
    int         sophisticationLevel;

public:
    EvasionModule();
    EvasionModule(const std::string& technique, int sophisticationLevel);
    ~EvasionModule();

    std::string getTechnique()          const;
    int         getSophisticationLevel() const;

    void setTechnique(const std::string& technique);
    void setSophisticationLevel(int level);

    void display() const;

    friend std::ostream& operator<<(std::ostream& os, const EvasionModule& em);
};

#endif // EVASIONMODULE_H
