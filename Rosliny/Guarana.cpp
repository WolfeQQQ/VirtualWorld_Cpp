
#include "Guarana.h"
#include "../Swiat.h"
#include "../Organizm.h"

#include <string>

Guarana::Guarana(int x, int y, Swiat *swiat)
    : Roslina(0, x, y, 'G', swiat) {
}

std::string Guarana::getNazwa() const {
    return "Guarana";
}

Organizm* Guarana::stworzPotomka(int x, int y) {
    return new Guarana(x, y, this -> swiat); 
}
void Guarana::kolizja(Organizm *inny){
    inny -> zmienSile(3); 
    swiat -> dodajLog(inny -> getNazwa() + " zjada " + this -> getNazwa() + " i zwieksza swoja sile o 3 (obecnie: " + std::to_string(inny -> getSila()) + ")");
    this -> setZywy(false); 
    swiat -> usunOrganizm(this); 

}