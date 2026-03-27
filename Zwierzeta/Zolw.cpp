
#include "Zolw.h"
#include "../Swiat.h"
#include "../Organizm.h"
#include <string>
#include <cstdlib>
#include <vector>

Zolw::Zolw(int x, int y, Swiat *swiat)
    :Zwierze(2, 1, 'Z', x, y, swiat) 
    {

    }
std::string Zolw::getNazwa() const {
    return "Zolw"; 
}

Organizm* Zolw::stworzPotomka(int x, int y) {
    return new Zolw(x, y, this -> swiat); 
}
void Zolw::akcja() {

    if (!isZywy()) {
        return; 
    }
    if (rand() % 4 < 3){
        return; 
    }
    else{
        Zwierze::akcja(); 
    }

}
bool Zolw::czyOdbilAtak(Organizm* inny) {
    if (inny->getSila() < 5) {
        swiat->dodajLog(this->getNazwa() + " odbil atak od " + inny->getNazwa() + "(" + std::to_string(this->getX()) + "," + std::to_string(this->getY()) + ")"); // log
        return true; 
    }
    return false; 
}