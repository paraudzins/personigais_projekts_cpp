#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>

struct Zivs {
    std::string nosaukums;
    int cena;

class izejvielas {
    int aukla = 30;
    int esmas = 3;
    int nauda = 30;
    int palikusaisAttalums = 50;
    std::vector<Zivs> loms;
};

class NejausNotikums {
public:
    void notikumsZaglis(Izejvielas& resursi) {
    
    }

    void notikumsVetra(Izejvielas& resursi) {

    }

    void zivsNoravas(Izejvielas& resursi) {

    }
};

class Veikals {
public:
    int auklasCena = 15;
    int esmasCena = 10;

    void nopirktAuklu(Izejvielas& resursi){

    }

    void nopirktEsmu(Izejvielas& resursi){

    }

    void pardotZivis(Izejvielas& resursi){

    }
    
};

class Spele {
private:
    Izejvielas resursi;
    Veikals veikals;
    NejausNotikums notikumi;
    const int biletesCena =10;
    std::vector<Zivs> katalogs = {
        {"Asaris", 10},
        {"Lidaka", 20},
        {"Zutis", 25}
};

bool irZaudets() const {
    
}

void zvejot() {

}

public:
    void startGameLoop(){
        int izvele = 0;
        std::cout << "Merkis: aizbraukt majas! Katra brauciena biletes maksa "
        << biletesCena << " EUR.\n";

        while (resursi.palikusaisAttalums > 0 && !irZaudets()) {
            std::cout << "\n--- Attalums: " << resursi.palikusaisAttalums
            << " | Nauda: " << resursi.nauda
            << " | Aukla: " << resursi.aukla
            << " | Esma: " << resursi.esma
            << " | Zivis " << resursi.loms.size() << " ---\n";

            std::cout "1 - Zvejot, 2 - Braucam talak (-5 attalums, -" << biltesCena
            << " EUR), 3 - Veikals, 4 - Beigt speli\n> ";
            
        }
    }

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Spele spele;
    spele.startGameLoop();
    return 0;
}
