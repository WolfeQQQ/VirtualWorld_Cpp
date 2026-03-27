
#include "Antylopa.h"
#include "../Swiat.h"
#include "../Organizm.h"
#include <string>
#include <cstdlib>
#include <vector>
#include <utility>

Antylopa::Antylopa(int x, int y, Swiat *swiat)
    :Zwierze(4, 4, 'A', x, y, swiat) 
    {
        
    }

std::string Antylopa::getNazwa() const {
    return "Antylopa";
}

Organizm* Antylopa::stworzPotomka(int x, int y) {
    return new Antylopa(x, y, this -> swiat); 
}

void Antylopa::akcja() {

    if (!isZywy()) {
        return; 
    }

    int kierunki[16][2] ={{-2,-2}, {-1,-2}, {0,-2}, {1,-2}, {2,-2}, {-2,-1}, {2,-1}, {-2,0}, {2,0}, {-2,1}, {2,1}, {-2,2}, {-1,2}, {0,2}, {1,2}, {2,2}};
    int los = rand() % 16;

    int nx = this->x + kierunki[los][0];
    int ny = this->y + kierunki[los][1];
    if (nx >= 0 && nx < swiat->getSzerokosc() && ny >= 0 && ny < swiat->getWysokosc()) {

        if (swiat->getOrganizm(nx, ny) == nullptr) {
            swiat -> dodajLog(this -> getNazwa() + " przesuwa sie na (" + std::to_string(nx) + "," + std::to_string(ny) + ")"); // log
            this->setPozycja(nx, ny); 
        } 
        else {
            Organizm* inny = swiat->getOrganizm(nx, ny);
            kolizja(inny); 
        }
    }
}

bool Antylopa::probaUcieczki() {

    if (!isZywy()){
        return false; 
    }
    if (rand() % 2 == 0){
        int kierunki[8][2] = {{-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1}};
        std::vector<std::pair<int,int>> wolne;

        for (int i = 0; i<8; i++) {
            int nx = this->x + kierunki[i][0];
            int ny = this->y + kierunki[i][1];

            if (nx >= 0 && nx < swiat->getSzerokosc() && ny >= 0 && ny < swiat->getWysokosc()) {
                if (swiat->getOrganizm(nx, ny) == nullptr && swiat->getOrganizmDoDodania(nx, ny) == nullptr) {
                    wolne.push_back(std::make_pair(nx, ny)); 
                }
            }
        }
        if (!wolne.empty()){
            int random = rand() % wolne.size();
            int nx = wolne[random].first;
            int ny = wolne[random].second;
            swiat -> dodajLog(this -> getNazwa() + " ucieka na (" + std::to_string(nx) + "," + std::to_string(ny) + ")"); // log
            this->setPozycja(nx, ny); 
            return true; 
        }
        else {
            return false;
       }
    }
    else {

        return false; 
    }

}

