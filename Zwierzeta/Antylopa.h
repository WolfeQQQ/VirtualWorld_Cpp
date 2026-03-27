
#ifndef ANTYLOPA_H
#define ANTYLOPA_H
#include "../Zwierze.h"

class Swiat;

class Antylopa: public Zwierze {
    public:
        Antylopa(int x, int y, Swiat *swiat); 
        std::string getNazwa() const override; 
        Organizm* stworzPotomka(int x, int y) override;
        void akcja() override;
        bool probaUcieczki() override;
};

#endif //ANTYLOPA_H
