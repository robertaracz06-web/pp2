#pragma once
#include <string>
#include <iostream>
#include "Data.hpp"

class Absenta {
private:
    std::string materie;
    Data data_absenta;
    bool motivat; // false (0) = nemotivat, true (1) = motivat

public:
    // Constructor (implicit setăm motivat = false)
    Absenta(std::string m, Data d, bool status = false);

    // Getteri
    std::string getMaterie() const;
    Data getData() const;
    bool esteMotivata() const;

    // Setter folosit de Studentul 1 pentru a motiva absența
    void motiveaza();

    // Supraincărcarea operatorului <<
    friend std::ostream& operator<<(std::ostream& os, const Absenta& a);
};