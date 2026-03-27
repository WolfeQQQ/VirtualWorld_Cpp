
#ifndef OWCA_H
#define OWCA_H
#include "../Zwierze.h"

class Swiat;

class Owca: public Zwierze {
    public:
        Owca(int x, int y, Swiat *swiat); 
        std::string getNazwa() const override; 
        Organizm* stworzPotomka(int x, int y) override;
};

#endif //OWCA_H
