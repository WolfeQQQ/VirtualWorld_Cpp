
#include "BarszczSosnowskiego.h"
#include "../Swiat.h"
#include "../Organizm.h"
#include "../Zwierze.h"

#include <string>

BarszczSosnowskiego::BarszczSosnowskiego(int x, int y, Swiat *swiat)
    : Roslina(10, x, y, 'B', swiat) {
}

std::string BarszczSosnowskiego::getNazwa() const {
    return "Barszcz Sosnowskiego";
}

Organizm* BarszczSosnowskiego::stworzPotomka(int x, int y) {
    return new BarszczSosnowskiego(x, y, this -> swiat); 
}
void BarszczSosnowskiego::akcja() {
    if (!isZywy()) {
        return; 
    }

    int kierunki[8][2] = {{-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1}};
    for (int i =0; i<8; i++){
        int nx = this->x + kierunki[i][0];
        int ny = this->y + kierunki[i][1];

        if (nx >= 0 && nx < swiat->getSzerokosc() && ny >= 0 && ny < swiat->getWysokosc()) {
            Organizm* inny = swiat->getOrganizm(nx, ny); 
            Organizm* inny2 = swiat->getOrganizmDoDodania(nx, ny);
            if (inny != nullptr && inny->isZywy() && dynamic_cast<Zwierze*>(inny)) {
                inny->setZywy(false); 
                swiat->usunOrganizm(inny); 
                swiat->dodajLog(this->getNazwa() + " zabija " + inny->getNazwa()); // log
            }
            else if (inny2 != nullptr && inny2->isZywy() && dynamic_cast<Zwierze*>(inny2)) {
                inny2->setZywy(false); 
                swiat->usunOrganizm(inny2); 
                swiat->dodajLog(this->getNazwa() + " zabija " + inny2->getNazwa()); // log
            }

        }

    }
}
void BarszczSosnowskiego::kolizja(Organizm *atakujacy) {
    if (atakujacy->isZywy()) {

        swiat->dodajLog(atakujacy->getNazwa() + " umiera od Barszczu Sosnowskiego" ); // log

        atakujacy->setZywy(false); 
        swiat->usunOrganizm(atakujacy);
        
        this->setZywy(false);
        swiat->usunOrganizm(this);

        swiat->dodajLog(this->getNazwa() + " zabija " + atakujacy->getNazwa()); // log
    }
}
