
#include "WilczeJagody.h"
#include "../Swiat.h"
#include "../Organizm.h"

#include <string>

WilczeJagody::WilczeJagody(int x, int y, Swiat *swiat)
    : Roslina(99, x, y, 'W', swiat) {
}

std::string WilczeJagody::getNazwa() const {
    return "Wilcze Jagody";
}

Organizm* WilczeJagody::stworzPotomka(int x, int y) {
    return new WilczeJagody(x, y, this -> swiat);
}
void WilczeJagody::kolizja(Organizm *atakujacy) {
    swiat -> dodajLog(atakujacy -> getNazwa() + " zjada " + this -> getNazwa() + " i umiera" ); 
    atakujacy -> setZywy(false); 
    swiat -> usunOrganizm(atakujacy); 
    this -> setZywy(false); 
    swiat -> usunOrganizm(this); 
}