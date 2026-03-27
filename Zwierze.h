

#ifndef ZWIERZE_H
#define ZWIERZE_H

#include "Organizm.h"

class Zwierze : public Organizm {
    public:
        Zwierze(int sila, int inicjatywa, char symbol, int x, int y, Swiat *swiat);
        virtual void akcja() override; 
        virtual void kolizja(Organizm *obronca) override; 
        int getColor() const override;
        void rysuj(WINDOW *okno, int x, int y) override; 
        virtual Organizm* stworzPotomka(int x, int y) = 0; 
    protected:
        virtual void rozmnozSie(Organizm *partner);
        int wiekR = 5;
};


#endif //ZWIERZE_H
