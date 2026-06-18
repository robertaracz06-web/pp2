#pragma once
#include <string>
#include <vector>     
#include <iostream>
#include "Nota.hpp"
#include "Absenta.hpp"

class Elev {
private:
    std::string nr_matricol;
    std::string prenume;
    std::string nume;
    
    // Folosim std::vector din STL în loc de array-uri clasice 
    std::vector<Absenta> absente; 
    std::vector<Nota> note;       

public:
    // Constructor
    Elev(std::string nr, std::string p, std::string n);

    // Getteri pentru datele elevului
    std::string getNrMatricol() const;
    std::string getPrenume() const;
    std::string getNume() const;

    // Getteri pentru vectori (returnăm referință const pentru a fi eficienți)
    const std::vector<Absenta>& getAbsente() const;
    const std::vector<Nota>& getNote() const;

    // Metode pentru adăugarea datelor (când citim din fișiere)
    void adaugaNota(const Nota& n);
    void adaugaAbsenta(const Absenta& a);

    // Supraincărcarea operatorului << pentru afișarea elevului
    friend std::ostream& operator<<(std::ostream& os, const Elev& e);
};