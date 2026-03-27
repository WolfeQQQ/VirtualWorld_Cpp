#pragma once

#ifndef SWIAT_H
#define SWIAT_H

#include <vector>
#include <string>
#include <ncurses.h>
#include <algorithm>

class Organizm; 

class Swiat {
    private:
        int szerokosc;
        int wysokosc;
        int numtura; 
        std::vector<Organizm*> organizmy; 
        std::vector<Organizm*> doDodania; 
        std::vector<std::string> logi; 

        WINDOW *oknoInfo;
        WINDOW* oknoPlanszy; 
        WINDOW* oknoLogow;

        void initNcurses(); 
        void rysujOrganizmy();
        void rysujinfo(); 
        void wyswietlLogi();
        void aktualizuj(); 
        void akcja(int klawisz); 
        void tura(); 
        void sortuj();
        void OrganizmyPoczatkowe();

        bool symulacjaON;

        
    public:
        Swiat(int szerokosc, int wysokosc); 
        ~Swiat(); 
        WINDOW* getOknoPlanszy() const;
        
        void uruchom();
        void dodajOrganizm(Organizm* organizm); 
        void dodajNowoNarodzonego(Organizm* organizm); 
        void usunOrganizm(Organizm* organizm);
        Organizm* getOrganizm(int x, int y);
        Organizm* getOrganizmDoDodania(int x, int y); 
        int getTura() const; 
        int getSzerokosc() const; 
        int getWysokosc() const;
        void dodajLog(const std::string& log); 
        void czyscLogi(); 
};

#endif //SWIAT_H
