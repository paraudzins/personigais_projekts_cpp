#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <vector>
#include <algorithm>

//Datu tips Zivs, lai var izveidot vairāku zivju veidus.
struct Zivs {
    std::string nosaukums;
    int cena;
};

//Visas pieejamās izejvielas spēlētājam, attālums līdz mājām un zivis kā loms.
class Izejvielas {
public:
    int aukla = 30;
    int esmas = 3;
    int nauda = 30;
    int palikusaisAttalums = 50;
    std::vector<Zivs> loms;
};

//Šiem ir jāsamazina resursi.
class NejausNotikums {
public:

//Zaglis apzog spēlētāju un nozog naudu.
    void notikumsZaglis(Izejvielas& resursi) {
        int zaudetaNauda = (std::rand() % 5 + 1) * 5; // sareizināšu ar 5, lai ik pa 5 vienībām.
        if (zaudetaNauda > resursi.nauda)
        zaudetaNauda = resursi.nauda;
        resursi.nauda -= zaudetaNauda;
        std::cout << "Zaglis panema " << zaudetaNauda << " EUR!\n";
    }

//Uznāk brāzmains vējš un sapin auklu.
    void notikumsVetra(Izejvielas& resursi) {
        int zaudetaAukla = std::rand() % 20 + 5; //Vai arī vajag pa 5 vienībām?
        resursi.aukla = std::max(0, resursi.aukla - zaudetaAukla);
        std::cout << "Vetra saplosija " << zaudetaAukla << " auklas!\n";
    }

//Zivs bija pārāk liela vai neveiksmīga cīņa ar to, norauj ēsmu.
    void zivsNoravas(Izejvielas& resursi) {
        int zaudetaEsma = std::rand() % 2 + 1; //Jāpadomā vai 1 vai 2 gab ēsmas.
        resursi.esmas = std::max(0, resursi.esmas - zaudetaEsma);
        std::cout << "Liela zivs noravas un aiznesa " << zaudetaEsma << " esmu!\n";
    }
};

//Iepirkšanās opcijas, pārdot zivis, nopirkt resursus, auklu, ēsmu. Šis tērē naudu.
class Veikals {
public:
    int auklasCena = 15;
    int esmasCena = 10;

//Jāsamazina resurss nauda un jāpalielina resurss aukla. 
    void nopirktAuklu(Izejvielas& resursi) {
        if (resursi.nauda >= auklasCena) {
            resursi.nauda -= auklasCena;
            resursi.aukla += 25;
            std::cout << "Nopirkta aukla (+25 .\n";
        } else {
            std::cout << "Nepietiek naudas!\n";
        }
    }

//Jāsamazina resurss nauda un jāpalielina resurss ēsma.
    void nopirktEsmu(Izejvielas& resursi){
        if (resursi.nauda >= auklasCena) {
            resursi.nauda -= auklasCena;
            resursi.esmas += 3;
            std::cout << "Nopirkta esma (+3).\n";
        } else {
            std::cout << "Nepietiek naudas!\n";
        }
    }

//Jāsamazina noķertās zivis un jāpalielina nauda. Nodzēst lomu, kad zivis ir pārdotas.
    void pardotZivis(Izejvielas& resursi){
        if (resursi.loms.empty()) {
            std::cout << "Tev nav ko pardot\n";
            return;
        }
        int kopsumma = 0;
        for (const auto& z : resursi.loms) {
            kopsumma += z.cena;
        }
        resursi.nauda += kopsumma;
        resursi.loms.clear();
        std::cout << "Pardotas visas zivis par " << kopsumma << " EUR!\n";
    }   
};

/*
Spēle iedod sākotnējos resursus, ļauj izmantot veikalu, izmanto nejaušos notikumus,
nodefinē nemainīgu biļetes cenu, tā tērēsies ceļam mājās. Biļetei jātērē resurss nauda.
Jānodefinē loma katalogs ar vismaz 3 veida zivīm.
*/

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

/*
Šis nosaka, kad būs zaudējums. Pārtrauc ciklu ar zaudējumu, ja esma ir 0,
loms nav, nauda ir 0. Vai vajag, lai arī iekļauj auklu?
*/
bool irZaudets() const {
   return resursi.esmas <= 0 && resursi.loms.empty() && resursi.nauda <= 0; 
}

// Galvenā makšķerēšana, vajadzētu ķerties zivīm no kataloga un izsaukt random notikumu.
void zvejot() {
    if (resursi.esmas <= 0 || resursi.aukla <= 0) {
        std::cout << "Nav esmas vai auklas!\n";
        return;
    }
        resursi.esmas -= 1;
        resursi.aukla -= 5;
    if (resursi.aukla < 0) resursi.aukla = 0;
    
//Makšķerēšanas iznākums, noķertais loms un no random skaitļa vajadzētu veidoties notikumam.
    int iznakums = std::rand() % 100;
    if (iznakums < 65) {
        const Zivs& z = katalogs[std::rand() % katalogs.size()];
        resursi.loms.push_back(z);
        std::cout << "Nozvejoji: " << z.nosaukums << " (" << z.cena << " EUR)!\n";

//Vajadzētu izsaukt notikumu un izmainīt resursus. Izskatās kaut kas nepareizi, jāatgriežās! 
    } else 
      if (iznakums < 80) {
          notikumi.zivsNoravas(resursi);
    } else 
      if (iznakums < 92) {
          notikumi.notikumsVetra(resursi);
    } else {
          notikumi.notikumsZaglis(resursi);
    }  
}

/*
Šeit jāpalaižas pašai spēlei un jāatspoguļojas resursiem un izvēlnei. Vajadzētu arī spēles mērķi.
*/

public:
    void startGameLoop(){
        int izvele = 0;
        std::cout << "Merkis: aizbraukt majas! Katra brauciena biletes maksa "
        << biletesCena << " EUR.\n";

        while (resursi.palikusaisAttalums > 0 && !irZaudets()) {
            std::cout << "\n--- Attalums: " << resursi.palikusaisAttalums
            << " | Nauda: " << resursi.nauda
            << " | Aukla: " << resursi.aukla
            << " | Esma: " << resursi.esmas
            << " | Zivis " << resursi.loms.size() << " ---\n";
            
            std::cout << "1 - Zvejot, 2 - Braucam talak (-5 attalums, -" 
            << biletesCena << " EUR), 3 - Veikals, 4 - Beigt speli\n> ";
            std::cin >> izvele; //Jāievada izvēle izmantojot ciparus

            if (izvele == 1) {
                zvejot();
            } else //Nopirkt biļeti un samazināt attālumu par 5 vienībām.
                if (izvele == 2) {
                if (resursi.nauda < biletesCena) {
                std::cout << "Nepietiek naudas biletei (" << biletesCena
                << " EUR)! Pārdod zivis vai zvejo.\n";
            } else {
                resursi.nauda -= biletesCena;
                resursi.palikusaisAttalums = std::max(0, resursi.palikusaisAttalums - 5);
                std::cout << "Braucam talak... (-" << biletesCena << " EUR)\n";
                }
            } else
                if (izvele == 3) {
                int v = 0; //Veikala izvēlne, jāpapildina resursi.
                std::cout << "1 - Aukla (" << veikals.auklasCena << 
                "), 2 - Esma (" << veikals.esmasCena << 
                "), 3 - Pardot zivis\n> ";
                std::cin >> v;
                if (v == 1) veikals.nopirktAuklu(resursi);
                else if (v == 2) veikals.nopirktEsmu(resursi);
                else if (v == 3) veikals.pardotZivis(resursi);
            } else
                if (izvele == 4) { //Ceturtajai izvēlei jābeidz cikls un jāiziet no spēles.
                break;
                }   
            }

            if (resursi.palikusaisAttalums <= 0) {
                std::cout << "Apsveicu! Tu uzvareji un esi ticis majas!\n";
            } else
                if (irZaudets()) { //Jāpadomā vai šeit vajag arī auklu!
                std::cout << "Spele zaudeta! Tev vairs nav esmas, zivju un naudas.\n";
            } else {
                std::cout << "Spele beigusies!\n";
            }
    }
};

/*
Metode spēle ir jāpalaižas un tā darbojas līdz izpildās loops.
Lai notiktu nejaušie notikumi, katrā spēles ciklā tiek iejaukts nejaušs skaitlis ar srand.
*/

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));
    Spele spele;
    spele.startGameLoop();
    return 0;
}
