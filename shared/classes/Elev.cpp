#include "Elev.hpp"

// Constructor
Elev::Elev(std::string nr, std::string p, std::string n) : nr_matricol(nr), prenume(p), nume(n) {}

// Getteri pentru datele elevului
std::string Elev::getNrMatricol() const { return nr_matricol; }
std::string Elev::getPrenume() const { return prenume; }
std::string Elev::getNume() const { return nume; }

// Getteri pentru vectori
const std::vector<Absenta>& Elev::getAbsente() const { return absente; }
const std::vector<Nota>& Elev::getNote() const { return note; }

// Metode pentru a popula vectorii
void Elev::adaugaNota(const Nota& n) {
    note.push_back(n); // push_back adauga un element la finalul vectorului
}

void Elev::adaugaAbsenta(const Absenta& a) {
    absente.push_back(a);
}

// Supraincarcarea operatorului <<
std::ostream& operator<<(std::ostream& os, const Elev& e) {
    os << "Elev: " << e.prenume << " " << e.nume << " (Matricol: " << e.nr_matricol << ")\n";
    
    os << "  Note:\n";
    if (e.note.empty()) os << "    Fara note.\n";
    for (const auto& nota : e.note) {
        os << "    " << nota << "\n";
    }

    os << "  Absente:\n";
    if (e.absente.empty()) os << "    Fara absente.\n";
    for (const auto& absenta : e.absente) {
        os << "    " << absenta << "\n";
    }
    
    return os;
}