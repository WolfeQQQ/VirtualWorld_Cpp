
#include "Owca.h"
#include "../Swiat.h"
#include "../Organizm.h"
#include <string>
#include <cstdlib>
#include <vector>

Owca::Owca(int x, int y, Swiat *swiat)
    :Zwierze(4, 4, 'O', x, y, swiat) 
    {
        
    }

std::string Owca::getNazwa() const {
    return "Owca";
}

Organizm* Owca::stworzPotomka(int x, int y) {
    return new Owca(x, y, this -> swiat); 
}