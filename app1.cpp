#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include "shared/classes/Elev.hpp"

using namespace std;

// functie ajutatoare ca sa verificam daca elevul e in baza de date
bool existaElev(const string& nr_matricol_cautat) {
    ifstream f_elevi("../shared/files/elevi.txt");
    if (!f_elevi.is_open()) return false;
    
    string linie, matricol_curent;
    while (getline(f_elevi, linie)) {
        if (linie.empty()) continue;
        stringstream ss(linie);
        ss >> matricol_curent;
        if (matricol_curent == nr_matricol_cautat) {
            return true; // l-am gasit
        }
    }
    return false; // elevul nu exista
}

// parcurge fisierul si il rescrie fara linia stearsa. Returneaza true daca a facut o modificare
bool rescrieFisier(const string& fisier, const string& tinta, bool motivare = false) {
    ifstream in(fisier);
    vector<string> linii;
    string linie;
    bool modificat = false;

    while (getline(in, linie)) {
        if (linie.empty()) continue;
        
        // daca gasim linia pe care vrem sa o stergem/motivam
        if (!modificat && linie.find(tinta) == 0) {
            if (motivare) {
                size_t p = linie.rfind('0');
                if (p != string::npos) linie[p] = '1';
                linii.push_back(linie);
            }
            modificat = true; // am gasit si rezolvat
        } else {
            linii.push_back(linie);
        }
    }
    in.close();

    // punem la loc in fisier doar daca chiar am modificat ceva
    if (modificat) {
        ofstream out(fisier);
        for (const auto& l : linii) out << l << "\n";
    }
    
    return modificat;
}

// incarca tot si afiseaza in terminal
void vizualizareCatalog() {
    vector<Elev> catalog;
    string linie;

    ifstream f_elevi("../shared/files/elevi.txt");
    while (getline(f_elevi, linie)) {
        stringstream ss(linie);
        string mat, pren, nume;
        ss >> mat >> pren >> nume;
        catalog.push_back(Elev(mat, pren, nume));
    }

    ifstream f_note("../shared/files/note.txt");
    while (getline(f_note, linie)) {
        stringstream ss(linie);
        string mat, materie;
        int v, z, l, a;
        ss >> mat >> materie >> v >> z >> l >> a;
        for (auto& e : catalog) {
            if (e.getNrMatricol() == mat) {
                e.adaugaNota(Nota(v, materie, Data(z, l, a)));
            }
        }
    }

    ifstream f_abs("../shared/files/absente.txt");
    while (getline(f_abs, linie)) {
        stringstream ss(linie);
        string mat, materie;
        int z, l, a;
        bool mot;
        ss >> mat >> materie >> z >> l >> a >> mot;
        for (auto& e : catalog) {
            if (e.getNrMatricol() == mat) {
                e.adaugaAbsenta(Absenta(materie, Data(z, l, a), mot));
            }
        }
    }

    cout << "=== CATALOG ===\n";
    for (const auto& e : catalog) cout << e << "\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        cerr << "[Eroare] Nu ai dat comanda!\n";
        return 1;
    }
    string cmd = argv[1];

    if (cmd == "adauga_nota" && argc == 8) {
        string matricol = argv[2];
        if (!existaElev(matricol)) {
            cerr << "[Eroare] Matricolul " << matricol << " nu exista in lista de elevi.\n";
            return 1;
        }
        ofstream f("../shared/files/note.txt", ios::app);
        f << argv[2] << " " << argv[3] << " " << argv[4] << " " << argv[5] << " " << argv[6] << " " << argv[7] << "\n";
        cout << "[Succes] Am adaugat nota.\n";
    }
    
    else if (cmd == "sterge_nota" && argc == 5) {
        string tinta = string(argv[2]) + " " + argv[3] + " " + argv[4];
        if (rescrieFisier("../shared/files/note.txt", tinta)) {
            cout << "[Succes] Nota a fost stearsa.\n";
        } else {
            cerr << "[Eroare] Nota specificata nu exista in catalog!\n";
        }
    }
    
    else if (cmd == "adauga_absenta" && argc == 7) {
        string matricol = argv[2];
        if (!existaElev(matricol)) {
            cerr << "[Eroare] Matricolul " << matricol << " nu exista in lista de elevi.\n";
            return 1;
        }
        ofstream f("../shared/files/absente.txt", ios::app);
        f << argv[2] << " " << argv[3] << " " << argv[4] << " " << argv[5] << " " << argv[6] << " 0\n";
        cout << "[Succes] Am adaugat absenta (nemotivata).\n";
    }
    
    else if (cmd == "sterge_absenta" && argc == 7) {
        string tinta = string(argv[2]) + " " + argv[3] + " " + argv[4] + " " + argv[5] + " " + argv[6];
        if (rescrieFisier("../shared/files/absente.txt", tinta)) {
            cout << "[Succes] Absenta a fost stearsa.\n";
        } else {
            cerr << "[Eroare] Absenta specificata nu a putut fi gasita!\n";
        }
    }
    
    else if (cmd == "motiveaza_absenta" && argc == 7) {
        string tinta = string(argv[2]) + " " + argv[3] + " " + argv[4] + " " + argv[5] + " " + argv[6];
        if (rescrieFisier("../shared/files/absente.txt", tinta, true)) {
            cout << "[Succes] Absenta a fost motivata.\n";
        } else {
            cerr << "[Eroare] Nu am gasit aceasta absenta pentru a o motiva!\n";
        }
    }
    
    else if (cmd == "vizualizare_catalog") {
        vizualizareCatalog();
    }
    
    else {
        cerr << "[Eroare] Comanda gresita sau nu ai pus toate argumentele!\n";
        return 1;
    }

    return 0;
}