
#include "Lis.h"
#include "../Swiat.h"
#include "../Organizm.h"
#include <string>
#include <cstdlib>
#include <vector>

Lis::Lis(int x, int y, Swiat *swiat)
    :Zwierze(3, 7, 'L', x, y, swiat) 
    {
        
    }

std::string Lis::getNazwa() const {
    return "Lis";
}

Organizm* Lis::stworzPotomka(int x, int y) {
    return new Lis(x, y, this -> swiat); 
}

void Lis::akcja() {

    if (!isZywy()) {
        return; 
    }

    int kierunki[8][2] = {{-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1}};
    std::vector<std::pair<int,int>> wolne;

    for (int i = 0; i < 8; i ++){
        int nx = this ->getX() + kierunki[i][0];
        int ny = this ->getY() + kierunki[i][1];

        if (nx >= 0 && nx < swiat->getSzerokosc() && ny >= 0 && ny < swiat->getWysokosc()) {
            Organizm* inny = swiat->getOrganizm(nx, ny);
            if (inny == nullptr) {
                wolne.push_back(std::make_pair(nx, ny)); 
            }
            else if (inny->getSila() < this->getSila()) {
                wolne.push_back(std::make_pair(nx, ny));
            }
        }
    }
    if (!wolne.empty()) {
        int random = rand() % wolne.size();
        int nx = wolne[random].first;
        int ny = wolne[random].second;

        if (swiat->getOrganizm(nx, ny) == nullptr) {
            swiat -> dodajLog(this -> getNazwa() + " przesuwa sie na (" + std::to_string(nx) + "," + std::to_string(ny) + ")"); // log
            this->setPozycja(nx, ny); 
        } else {
            Organizm* inny = swiat->getOrganizm(nx, ny);
            kolizja(inny); 
        }
    } 
}