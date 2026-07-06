#ifndef PAYLOAD_H
#define PAYLOAD_H

#include <string>
#include <iostream>

class Payload {
private:
    std::string name;
    std::string type;
    double      sizeKB;

public:
    Payload();
    Payload(const std::string& name, const std::string& type, double sizeKB);
    ~Payload();

    std::string getName()   const;
    std::string getType()   const;
    double      getSizeKB() const;

    void setName(const std::string& name);
    void setType(const std::string& type);
    void setSizeKB(double sizeKB);

    void display() const;

    friend std::ostream& operator<<(std::ostream& os, const Payload& p);
};

#endif // PAYLOAD_H
