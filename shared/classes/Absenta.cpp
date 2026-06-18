#include "Absenta.hpp"

// Constructor
Absenta::Absenta(std::string m, Data d, bool status) : materie(m), data_absenta(d), motivat(status) {}

// Getteri
std::string Absenta::getMaterie() const { return materie; }
Data Absenta::getData() const { return data_absenta; }
bool Absenta::esteMotivata() const { return motivat; }

// Metoda pentru motivare
void Absenta::motiveaza() {
    motivat = true;
}

// Supraincarcarea operatorului <<
std::ostream& operator<<(std::ostream& os, const Absenta& a) {
    os << a.materie << " la data " << a.data_absenta << " - Status: ";
    if (a.motivat) {
        os << "Motivat";
    } else {
        os << "Nemotivat";
    }
    return os;
}