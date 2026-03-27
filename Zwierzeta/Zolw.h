
#ifndef ZOLW_H
#define ZOLW_H

#include "../Zwierze.h"

class Swiat; 

class Zolw: public Zwierze {
    public:
        Zolw(int x, int y, Swiat *swiat);
        std::string getNazwa() const override;
        Organizm* stworzPotomka(int x, int y) override;
        void akcja() override;
        bool czyOdbilAtak(Organizm* inny) override; 
};

#endif //ZOLW_H
