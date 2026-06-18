#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <map>
#include <algorithm>
#include <iomanip>
#include <memory> // pt smart pointers
#include "shared/classes/Elev.hpp"

using namespace std;

// functie template ceruta in barem ca sa afisam mesaje mai usor
template <typename T>
void printeazaMesaj(const string& tip_mesaj, const T& continut) {
    if (tip_mesaj == "EROARE") {
        cerr << "[Eroare] " << continut << "\n";
    } else {
        cout << "[Succes] " << continut << "\n";
    }
}

// functie care curata liniile unui elev dintr-un fisier anume
void stergeLiniiCuMatricol(const string& cale_fisier, const string& nr_matricol_tinta) {
    ifstream fisier_in(cale_fisier);
    if (!fisier_in.is_open()) return;

    vector<string> linii_pastrate;
    string linie;

    while (getline(fisier_in, linie)) {
        if (linie.empty()) continue;
        string matricol_curent;
        size_t pozitie_spatiu = linie.find(' ');
        
        if (pozitie_spatiu != string::npos) {
            matricol_curent = linie.substr(0, pozitie_spatiu);
        } else {
            matricol_curent = linie;
        }

        if (matricol_curent != nr_matricol_tinta) {
            linii_pastrate.push_back(linie);
        }
    }
    fisier_in.close();

    // rescriem fisierul doar cu liniile care trebuie pastrate
    ofstream fisier_out(cale_fisier);
    for (const auto& l : linii_pastrate) {
        fisier_out << l << "\n";
    }
    fisier_out.close();
}

// citim datele din fisiere si le bagam in vector cu smart pointers (5p bonus)
vector<unique_ptr<Elev>> incarcaCatalog() {
    vector<unique_ptr<Elev>> catalog;
    string linie;

    // aducem elevii
    ifstream f_elevi("../shared/files/elevi.txt");
    if (f_elevi.is_open()) {
        while (getline(f_elevi, linie)) {
            if (linie.empty()) continue;
            stringstream ss(linie);
            string matricol, prenume, nume;
            ss >> matricol >> prenume >> nume;
            catalog.push_back(make_unique<Elev>(matricol, prenume, nume));
        }
        f_elevi.close();
    }

    // aducem notele si le punem la elevul potrivit
    ifstream f_note("../shared/files/note.txt");
    if (f_note.is_open()) {
        while (getline(f_note, linie)) {
            if (linie.empty()) continue;
            stringstream ss(linie);
            string matricol, materie;
            int valoare, zi, luna, an;
            ss >> matricol >> materie >> valoare >> zi >> luna >> an;

            Data data_notare(zi, luna, an);
            Nota nota_noua(valoare, materie, data_notare);

            for (const auto& elev : catalog) {
                if (elev->getNrMatricol() == matricol) {
                    elev->adaugaNota(nota_noua);
                    break;
                }
            }
        }
        f_note.close();
    }

    // aducem absentele
    ifstream f_absente("../shared/files/absente.txt");
    if (f_absente.is_open()) {
        while (getline(f_absente, linie)) {
            if (linie.empty()) continue;
            stringstream ss(linie);
            string matricol, materie;
            int zi, luna, an;
            bool motivat;
            ss >> matricol >> materie >> zi >> luna >> an >> motivat;

            Data data_absenta(zi, luna, an);
            Absenta absenta_noua(materie, data_absenta, motivat);

            for (const auto& elev : catalog) {
                if (elev->getNrMatricol() == matricol) {
                    elev->adaugaAbsenta(absenta_noua);
                    break;
                }
            }
        }
        f_absente.close();
    }

    return catalog;
}

// calculeaza media pe fiecare materie in parte si returneaza media generala
float calculeazaMedieGenerala(const Elev& elev, map<string, float>& medii_materii) {
    // map-ul sorteaza automat materiile in ordine alfabetica!
    map<string, pair<int, int>> date_note; 
    
    for (const auto& nota : elev.getNote()) {
        date_note[nota.getMaterie()].first += nota.getValoare();
        date_note[nota.getMaterie()].second += 1;
    }

    float suma_medii = 0;
    int numar_materii = 0;

    for (const auto& pereche : date_note) {
        float medie = (float)pereche.second.first / pereche.second.second;
        medii_materii[pereche.first] = medie;
        suma_medii += medie;
        numar_materii++;
    }

    if (numar_materii == 0) return 0.0f;
    return suma_medii / numar_materii;
}

int main(int argc, char* argv[]) {
    
    // verificare daca am primit comanda in terminal
    if (argc < 2) {
        printeazaMesaj("EROARE", "Nu ai dat nicio comanda!");
        return 1;
    }

    string comanda = argv[1]; 
    cout << fixed << setprecision(2); // formatam afisarea ca sa dea cu 2 zecimale

    if (comanda == "adauga_elev") {
        if (argc != 5) {
            printeazaMesaj("EROARE", "Scrie asa: ./app_2.exe adauga_elev <matricol> <prenume> <nume>");
            return 1;
        }
        string nr_matricol = argv[2], prenume = argv[3], nume = argv[4];

        // ne asiguram ca nu bagam un matricol care exista deja
        bool matricol_exista = false;
        ifstream f_verificare("../shared/files/elevi.txt");
        if (f_verificare.is_open()) {
            string linie, mat_existent;
            while (getline(f_verificare, linie)) {
                if (linie.empty()) continue;
                stringstream ss(linie);
                ss >> mat_existent; 
                if (mat_existent == nr_matricol) {
                    matricol_exista = true;
                    break;
                }
            }
            f_verificare.close();
        }

        if (matricol_exista) {
            printeazaMesaj("EROARE", "Matricolul asta e deja folosit!");
        } else {
            ofstream fisier_elevi("../shared/files/elevi.txt", ios::app);
            if (fisier_elevi.is_open()) {
                fisier_elevi << nr_matricol << " " << prenume << " " << nume << "\n";
                fisier_elevi.close();
                printeazaMesaj("SUCCES", "Am adaugat elevul " + prenume + " " + nume);
            }
        }
    }
    
    else if (comanda == "sterge_elev") {
        if (argc != 3) {
            printeazaMesaj("EROARE", "Scrie asa: ./app_2.exe sterge_elev <nr_matricol>");
            return 1;
        }
        string nr_matricol = argv[2];
        stergeLiniiCuMatricol("../shared/files/elevi.txt", nr_matricol);
        stergeLiniiCuMatricol("../shared/files/note.txt", nr_matricol);
        stergeLiniiCuMatricol("../shared/files/absente.txt", nr_matricol);
        printeazaMesaj("SUCCES", "Am sters tot pentru elevul " + nr_matricol);
    }

    else if (comanda == "calculeaza_medii") {
        if (argc != 3) {
            printeazaMesaj("EROARE", "Scrie asa: ./app_2.exe calculeaza_medii <nr_matricol>");
            return 1;
        }
        string nr_matricol = argv[2];
        vector<unique_ptr<Elev>> catalog = incarcaCatalog();
        bool gasit = false;

        for (const auto& elev : catalog) {
            if (elev->getNrMatricol() == nr_matricol) {
                gasit = true;
                map<string, float> medii_materii;
                float media_gen = calculeazaMedieGenerala(*elev, medii_materii);

                cout << "Situatia scolara pentru " << elev->getPrenume() << " " << elev->getNume() << ":\n";
                if (medii_materii.empty()) {
                    cout << "  Nicio nota inregistrata inca.\n";
                } else {
                    for (const auto& m : medii_materii) {
                        cout << "  " << m.first << ": " << m.second << "\n";
                    }
                    cout << "--- Media generala: " << media_gen << " ---\n";
                }
                break;
            }
        }
        if (!gasit) printeazaMesaj("EROARE", "Nu am gasit elevul cu matricolul " + nr_matricol);
    }

    else if (comanda == "raport_corigenti") {
        vector<unique_ptr<Elev>> catalog = incarcaCatalog();
        cout << "=== CORIGENTI ===\n";
        bool exista_corigenti = false;

        for (const auto& elev : catalog) {
            map<string, float> medii_materii;
            calculeazaMedieGenerala(*elev, medii_materii);
            
            vector<string> materii_corigent;
            for (const auto& m : medii_materii) {
                if (m.second < 5.0f) {
                    materii_corigent.push_back(m.first);
                }
            }

            if (!materii_corigent.empty()) {
                exista_corigenti = true;
                cout << elev->getPrenume() << " " << elev->getNume() << " (corigent la: ";
                for (size_t i = 0; i < materii_corigent.size(); i++) {
                    cout << materii_corigent[i] << (i < materii_corigent.size() - 1 ? ", " : ")\n");
                }
            }
        }
        if (!exista_corigenti) cout << "Nu sunt corigenti. Toti sunt peste 5.\n";
    }

    else if (comanda == "alerta_exmatriculari") {
        vector<unique_ptr<Elev>> catalog = incarcaCatalog();
        cout << "=== ALERTE EXMATRICULARE ===\n";
        bool exista_alerte = false;

        for (const auto& elev : catalog) {
            int absente_nemotivate = 0;
            for (const auto& abs : elev->getAbsente()) {
                if (!abs.esteMotivata()) absente_nemotivate++;
            }

            if (absente_nemotivate > 10) {
                exista_alerte = true;
                cout << "ALERTA: " << elev->getPrenume() << " " << elev->getNume() 
                     << " are " << absente_nemotivate << " absente nemotivate!\n";
            }
        }
        if (!exista_alerte) cout << "Totul e ok, nimeni nu e in prag de exmatriculare.\n";
    }

    else if (comanda == "lista_premianti") {
        vector<unique_ptr<Elev>> catalog = incarcaCatalog();
        vector<pair<string, float>> lista_medii;
        
        for (const auto& elev : catalog) {
            map<string, float> medii;
            float generala = calculeazaMedieGenerala(*elev, medii);
            // Am pus Nume + Prenume ca sa se faca sortarea corect la catalog
            string nume_complet = elev->getNume() + " " + elev->getPrenume(); 
            lista_medii.push_back({nume_complet, generala});
        }

        // sortam cu lambda: intai dupa medie, apoi alfabetic la egalitate
        sort(lista_medii.begin(), lista_medii.end(), [](const pair<string, float>& a, const pair<string, float>& b) {
            if (a.second != b.second) {
                return a.second > b.second; // sortam descrescator dupa medie
            }
            return a.first < b.first; // la medii egale, sortam crescator (alfabetic) dupa nume
        });

        cout << "=== CLASAMENT ===\n";
        int loc = 1;
        for (const auto& elev_medie : lista_medii) {
            cout << loc << ". " << elev_medie.first << " - Medie: " << elev_medie.second << "\n";
            loc++;
        }
    }

    else {
        printeazaMesaj("EROARE", "Nu recunosc comanda: " + comanda);
        return 1;
    }

    return 0;
}