
#include "Zwierze.h"
#include "Roslina.h"
#include "Swiat.h"

#include "Czlowiek.h"

#include <cstdlib>
#include <vector>
#include <utility> 


Zwierze::Zwierze(int sila, int inicjatywa, char symbol, int x, int y, Swiat *swiat)
    :Organizm(sila, inicjatywa, symbol, x, y, swiat) 
    {
        
    }

void Zwierze::akcja() {
    if (!isZywy()) {
        return; 
    }
    
   int kierunki[8][2] = {{-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1}};
   int los = rand() % 8;
   
    int nx = this->x + kierunki[los][0];
    int ny = this->y + kierunki[los][1];
    if (nx >= 0 && nx < swiat->getSzerokosc() && ny >= 0 && ny < swiat->getWysokosc()) {
        
        if (swiat->getOrganizm(nx, ny) == nullptr) {
            this->setPozycja(nx, ny); 
        } 
        else {
            Organizm* inny = swiat->getOrganizm(nx, ny);
            kolizja(inny); 
        }

    }
}

int Zwierze::getColor() const {
    return 2; 
}

void Zwierze::rozmnozSie(Organizm* inny) {
    int kierunki[8][2] = {{-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1}};
    std::vector<std::pair<int,int>> wolne;

    for (int i = 0; i<8; i++) {
        int nx = inny ->getX() + kierunki[i][0];
        int ny = inny ->getY() + kierunki[i][1];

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
        swiat -> dodajLog("na swiat przychodzi nowy " + this -> getNazwa() + " na (" + std::to_string(potomekX) + "," + std::to_string(potomekY) + ")"); // log
        Organizm* potomek = this->stworzPotomka(potomekX, potomekY); 
        swiat->dodajNowoNarodzonego(potomek); 
    }
    else {
        
    }
}

void Zwierze::kolizja(Organizm* inny) {

    if (this == inny) return; 
    if (!this->isZywy() || !inny->isZywy()) return; 

    int celX = inny->getX();
    int celY = inny->getY();

    if (this->getNazwa() == inny->getNazwa()) {
        if (this->getWiek() >= wiekR && inny->getWiek() >= wiekR) { 
            rozmnozSie(inny); 
        } 
        else {}
        return;
    }

    if (inny->czyOdbilAtak(this)) {
        return;
    }

    if (inny->probaUcieczki()) {

        swiat->dodajLog(this->getNazwa() + " wchodzi na pole (" + std::to_string(celX) + "," + std::to_string(celY) + "), z ktorego uciekl " + inny->getNazwa() + "!");
        this->setPozycja(celX, celY);
        return;
    }

    if (this->probaUcieczki()) {
        return;
    }

    Roslina* roslina = dynamic_cast<Roslina*>(inny);
    if (roslina != nullptr) {
        swiat->dodajLog(this->getNazwa() + " probuje zjesc " + inny->getNazwa() + " na (" + std::to_string(celX) + "," + std::to_string(celY) + ")");
        roslina->kolizja(this);

        if (this->isZywy()) {
            this->setPozycja(celX, celY);
        }
        return;
    }

    if (this->getSila() >= inny->getSila()) {
        swiat->dodajLog(this->getNazwa() + " pokonuje " + inny->getNazwa() + " na (" + std::to_string(celX) + "," + std::to_string(celY) + ")");
        inny->setZywy(false);       
        swiat->usunOrganizm(inny);  
        this->setPozycja(celX, celY);
    } 
    else {
        swiat->dodajLog(this->getNazwa() + " pokonuje " + inny->getNazwa() + " na (" + std::to_string(celX) + "," + std::to_string(celY) + ")");
        this->setZywy(false);       
        swiat->usunOrganizm(this); 
    }
    return;
    
}

void Zwierze::rysuj(WINDOW *okno, int x, int y) {
    wattron(okno, COLOR_PAIR(getColor()));
    mvwaddch(okno, y + 1, x + 1, getSymbol());
    wattroff(okno, COLOR_PAIR(getColor())); 
}

  