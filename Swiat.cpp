
#include "Swiat.h"
#include "Organizm.h"
#include "Czlowiek.h"

#include "Roslina.h"
#include "Rosliny/Trawa.h"
#include "Rosliny/Mlecz.h"
#include "Rosliny/BarszczSosnowskiego.h"
#include "Rosliny/Guarana.h"
#include "Rosliny/WilczeJagody.h"

#include "Zwierze.h"
#include "Zwierzeta/Owca.h"
#include "Zwierzeta/Wilk.h"
#include "Zwierzeta/Antylopa.h"
#include "Zwierzeta/Lis.h"
#include "Zwierzeta/Zolw.h"

#include <string>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>


#define MAX_ZAPELNIENIE 0.2 // max zapelnienie
#define GATUNKI 10
#define MAX_LOGOW 33

Swiat::Swiat(int szerokosc,int wysokosc)
    :szerokosc(szerokosc),
    wysokosc(wysokosc),
    numtura(1),
    oknoInfo(nullptr),
    oknoPlanszy(nullptr),
    oknoLogow(nullptr),
    symulacjaON(true)
    {
        initNcurses(); 
        OrganizmyPoczatkowe();
        dodajLog("Symulacja rozpoczeta!"); // log 

    }

Swiat::~Swiat() {
    for (Organizm* organizm : organizmy) {
        delete organizm; 
    }
    organizmy.clear(); 

    for (Organizm* organizm : doDodania) {
        delete organizm; 
    }
    doDodania.clear();

    delwin(oknoInfo);
    delwin(oknoPlanszy); 
    delwin(oknoLogow); 
}    

void Swiat::OrganizmyPoczatkowe() {
    int xCZ = rand() % szerokosc; 
    int yCZ = rand() % wysokosc; 
    dodajOrganizm(new Czlowiek(xCZ, yCZ, this)); 

    int maxOrganizmow = szerokosc * wysokosc * MAX_ZAPELNIENIE;
    int OrganizmowZGatunku = (maxOrganizmow / GATUNKI)-1; // max organizmow z danego gatunku

    for (int i = 0; i<OrganizmowZGatunku; i++) {
        int x, y;
        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new BarszczSosnowskiego(x, y, this)); 

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new Guarana(x, y, this)); 

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new Mlecz(x, y, this)); 

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new Trawa(x, y, this));

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new WilczeJagody(x, y, this));

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new Antylopa(x, y, this));

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new Lis(x, y, this)); 

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new Owca(x, y, this)); 

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc; 
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new Wilk(x, y, this)); 

        do {
            x = rand() % szerokosc; 
            y = rand() % wysokosc;
        }
        while (getOrganizm(x, y) != nullptr); 
        dodajOrganizm(new Zolw(x, y, this)); 
    }
}

void Swiat::dodajOrganizm(Organizm* organizm) {
    organizmy.push_back(organizm); 
}

void Swiat::rysujOrganizmy() {
    wclear(oknoPlanszy); 
    box(oknoPlanszy, 0, 0); 

    for (Organizm* organizm : organizmy) {
        if (organizm -> isZywy()) {
            organizm->rysuj(oknoPlanszy, organizm->getX(), organizm->getY()); 
        }
    }
    wrefresh(oknoPlanszy); 
}

void Swiat::initNcurses() {
    oknoPlanszy = newwin(wysokosc+2, szerokosc+2, 0, 0); 
    oknoLogow = newwin(35, 80, 0, szerokosc+2); 
    oknoInfo = newwin(9, szerokosc+2 , wysokosc+2, 0); 
    box(oknoInfo, 0, 0); 
    box(oknoPlanszy, 0, 0); 
    box(oknoLogow, 0, 0); 

    
    mvwprintw(oknoInfo, 4, 2, "Tura: %d", numtura); 
    
    mvwprintw(oknoLogow, 1, 1, "Logi z obecnej tury:"); 
    wrefresh(oknoInfo); 
    wrefresh(oknoPlanszy); 
    wrefresh(oknoLogow); 
}

void Swiat::rysujinfo() {
    wclear(oknoInfo); 
    box(oknoInfo, 0, 0);
    
    mvwprintw(oknoInfo, 4, 1, "Tura: %d", numtura); 
    mvwprintw(oknoInfo, 5, 1, "Poruszanie sie: WASD");
    mvwprintw(oknoInfo, 6, 1, "Umiejetnosc: Q");
    mvwprintw(oknoInfo, 7, 1, "Kolejna tura: DOWOLNY");
    wrefresh(oknoInfo); 
}

void Swiat::uruchom() {
    
    while (symulacjaON) {
        rysujinfo();
        rysujOrganizmy(); 
        wyswietlLogi(); 

        doupdate(); 
        tura(); 
         
        
    }
}

void Swiat::sortuj() {
    std::sort(organizmy.begin(), organizmy.end(), [](Organizm* a, Organizm* b) {
        if (a->getInicjatywa() != b->getInicjatywa()) {
            return a->getInicjatywa() > b->getInicjatywa(); 
        }
        return a->getWiek() > b->getWiek(); 
    });

}

void Swiat::tura() {
    numtura++; 
    czyscLogi(); 
    
    wrefresh(oknoInfo);
    sortuj(); 

    for (Organizm* organizm : organizmy) {

        if (organizm->isZywy()) {
            organizm->ZwiekszWiek(); 
            organizm->akcja(); 
        }
    }
    for (Organizm* nowyOrganizm : doDodania) {
        dodajOrganizm(nowyOrganizm); 
    }
    doDodania.clear(); 
    dodajLog("NACISNIJ DOWOLNY KLAWISZ, ABY PRZEJSC DO NASTEPNEJ TURY!"); 
    char w = wgetch(oknoPlanszy);
}

void Swiat::wyswietlLogi() {
    wclear(oknoLogow); 
    box(oknoLogow, 0, 0); 
    
    int y=1;
    for (const std::string& log : logi) {
        mvwprintw(oknoLogow, y, 1, "%s", log.c_str()); 
        y++;
    }
    wrefresh(oknoLogow); 
}

int Swiat::getSzerokosc() const {
    return szerokosc; 
}

int Swiat::getWysokosc() const {
    return wysokosc; 
}

int Swiat::getTura() const {
    return numtura; 
}

Organizm* Swiat::getOrganizm(int x, int y) {
    for (Organizm* organizm : organizmy) {
        if (organizm->isZywy() && organizm->getX() == x && organizm->getY() == y) {
            return organizm; 
        }
    }
    return nullptr; 
}

Organizm* Swiat::getOrganizmDoDodania(int x, int y) {
    for (Organizm* organizm : doDodania) {
        if (organizm->isZywy() && organizm->getX() == x && organizm->getY() == y) {
            return organizm; 
        }
    }
    return nullptr; 
}

void Swiat::usunOrganizm(Organizm* wskazany) {
    organizmy.erase(
        std::remove_if(organizmy.begin(), organizmy.end(), [wskazany](Organizm* o) {return o == wskazany; }), 
    organizmy.end()
    );
}

void Swiat::dodajNowoNarodzonego(Organizm* organizm) {
    doDodania.push_back(organizm); 
}

void Swiat::dodajLog(const std::string& log) {
    logi.push_back(log); 
    if (logi.size() >= MAX_LOGOW) {
        logi.erase(logi.begin()); 
    }
    wyswietlLogi();
    
}

void Swiat::czyscLogi() {
    logi.clear(); 
}

WINDOW* Swiat::getOknoPlanszy() const {
    return oknoPlanszy; 
}

