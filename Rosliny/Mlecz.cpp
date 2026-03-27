

#include "Mlecz.h"
#include "../Swiat.h"
#include "../Organizm.h"  

#include <string>


Mlecz::Mlecz(int x, int y, Swiat* swiat)
    : Roslina(0, x, y, 'M', swiat) { 
}

std::string Mlecz::getNazwa() const {
    return "Mlecz";
}

Organizm* Mlecz::stworzPotomka(int x, int y) {
    return new Mlecz(x, y, this -> swiat);
}


void Mlecz::akcja() {
    if (!isZywy()) {
        return; 
    }
    for (int i = 0; i < 3; ++i) {
        if ((rand() % 100) < szansaRozsiania) {
            probujRozsiac(); 
        }
    }
}