
#include "Roslina.h"
#include "Swiat.h"
#include <cstdlib>

Roslina::Roslina(int sila, int x, int y, char symbol, Swiat *swiat)
    :Organizm(sila, 0, symbol, x, y, swiat) 
    {

    }

void Roslina::akcja() {
    if (!isZywy()) {
        return; 
    }
    if ( (rand() % 100) < szansaRozsiania ) {
        probujRozsiac(); 
    }
}
void Roslina::probujRozsiac() {
    int kierunki[8][2] = {{-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1}};
    std::vector<std::pair<int,int>> wolne;

    for (int i = 0; i<8; i++) {
        int nx = x + kierunki[i][0];
        int ny = y + kierunki[i][1];

        if (nx >= 0 && nx < swiat->getSzerokosc() && ny >= 0 && ny < swiat->getWysokosc()) {
            if (swiat->getOrganizm(nx, ny) == nullptr && swiat->getOrganizmDoDodania(nx, ny) == nullptr) {
                wolne.push_back(std::make_pair(nx, ny)); 
            }
        }
    }
    if (!wolne.empty()) {
        int random = rand() % wolne.size();
        int potomekX = wolne[random].first;
        int potomekY = wolne[random].second;
        swiat -> dodajLog(this -> getNazwa() + " rozsiewa sie na (" + std::to_string(potomekX) + "," + std::to_string(potomekY) + ")"); 
        Organizm* potomek = stworzPotomka(potomekX, potomekY); 
        swiat->dodajNowoNarodzonego(potomek); 
    }
    
}

int Roslina::getColor() const {
    return 3; 
}
void Roslina::kolizja(Organizm *atakujacy){
    setZywy(false); 
    swiat -> usunOrganizm(this);
}
void Roslina::rysuj(WINDOW *okno, int x, int y) {
    wattron(okno, COLOR_PAIR(getColor())); 
    mvwaddch(okno, y + 1, x + 1, getSymbol()); 
    wattroff(okno, COLOR_PAIR(getColor())); 
}

