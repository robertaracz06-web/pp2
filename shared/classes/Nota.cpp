#include "Nota.hpp"

// Constructor
Nota::Nota(int v, std::string m, Data d) : valoare(v), materie(m), data_notare(d) {}

// Getteri
int Nota::getValoare() const { return valoare; }
std::string Nota::getMaterie() const { return materie; }
Data Nota::getData() const { return data_notare; }

// Supraincarcarea operatorului <<
std::ostream& operator<<(std::ostream& os, const Nota& n) {
    os << n.materie << ": " << n.valoare << " (Data: " << n.data_notare << ")";
    return os;
}