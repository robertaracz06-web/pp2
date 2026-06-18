#include "Data.hpp"

// Constructor
Data::Data(int z, int l, int a) : zi(z), luna(l), an(a) {}

// Getteri
int Data::getZi() const { return zi; }
int Data::getLuna() const { return luna; }
int Data::getAn() const { return an; }

// Supraincarcarea operatorului <<
std::ostream& operator<<(std::ostream& os, const Data& dt) {
    os << dt.zi << "/" << dt.luna << "/" << dt.an;
    return os;
}