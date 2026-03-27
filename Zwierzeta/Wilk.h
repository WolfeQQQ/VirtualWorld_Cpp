
#ifndef WILK_H
#define WILK_H
#include "../Zwierze.h"

class Swiat; 

class Wilk: public Zwierze {
    public:
        Wilk(int x, int y, Swiat *swiat); 
        std::string getNazwa() const override; 
        Organizm* stworzPotomka(int x, int y) override;
};

#endif 
