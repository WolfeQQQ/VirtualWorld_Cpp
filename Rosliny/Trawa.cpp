
#include "Trawa.h"       
#include "../Swiat.h"     
#include "../Organizm.h"  

#include <string>

Trawa::Trawa(int x, int y, Swiat* swiat)
    : Roslina(0, x, y, 'T', swiat) {
}

std::string Trawa::getNazwa() const {
    return "Trawa";
}

Organizm* Trawa::stworzPotomka(int x, int y) {
    return new Trawa(x, y, this -> swiat); 
}