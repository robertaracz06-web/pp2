#pragma once
#include <string>
#include <iostream>
#include "Data.hpp" 

class Nota {
private:
    int valoare;
    std::string materie;
    Data data_notare; // Relație de compoziție

public:
    // Constructor
    Nota(int v, std::string m, Data d);

    // Getteri
    int getValoare() const;
    std::string getMaterie() const;
    Data getData() const;

    // Supraincarcarea operatorului << pentru a afisa usor o nota
    friend std::ostream& operator<<(std::ostream& os, const Nota& n);
};