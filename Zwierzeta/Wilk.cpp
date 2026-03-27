
#include "Wilk.h"
#include "../Swiat.h"
#include "../Organizm.h"
#include <string>
#include <cstdlib>
#include <vector>

Wilk ::Wilk(int x, int y, Swiat *swiat)
    :Zwierze(9, 5 , 'W', x, y, swiat) 
    {

    }

std::string Wilk::getNazwa() const {
    return "Wilk"; 
}

Organizm* Wilk::stworzPotomka(int x, int y) {
    return new Wilk(x, y, this -> swiat); 
}