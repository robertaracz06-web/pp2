#pragma once // Previne includerea multiplă a aceluiași fișier
#include <iostream>

class Data {
private:
    int zi;
    int luna;
    int an;

public:
    // Constructor cu parametri impliciți
    Data(int z = 1, int l = 1, int a = 2024);

    // Getteri pentru a putea citi datele din afara clasei
    int getZi() const;
    int getLuna() const;
    int getAn() const;

    // Supraincarcarea operatorului << pentru afisare 
    friend std::ostream& operator<<(std::ostream& os, const Data& dt);
};