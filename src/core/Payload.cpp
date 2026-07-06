#include "../../include/core/Payload.h"

using std::string;
using std::cout;
using std::endl;

Payload::Payload()
    : name("Unknown"), type("Generic"), sizeKB(0.0) {}

Payload::Payload(const string& name, const string& type, double sizeKB)
    : name(name), type(type), sizeKB(sizeKB) {}

Payload::~Payload() {
    cout << "  \033[38;5;208m[~Payload]\033[0m  Deallocating payload \""
         << name << "\" (" << sizeKB << " KB)" << endl;
}

string Payload::getName()   const { return name; }
string Payload::getType()   const { return type; }
double Payload::getSizeKB() const { return sizeKB; }

void Payload::setName(const string& name)   { this->name   = name; }
void Payload::setType(const string& type)   { this->type   = type; }
void Payload::setSizeKB(double sizeKB)      { this->sizeKB = sizeKB; }

void Payload::display() const {
    cout << "\033[38;5;141m    ├── Payload Name : \033[0m" << name   << "\n"
         << "\033[38;5;141m    ├── Payload Type : \033[0m" << type   << "\n"
         << "\033[38;5;141m    └── Payload Size : \033[0m" << sizeKB << " KB\n";
}

std::ostream& operator<<(std::ostream& os, const Payload& p) {
    os << "[Payload] " << p.name << " | " << p.type << " | " << p.sizeKB << " KB";
    return os;
}
