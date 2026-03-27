

#ifndef ROSLINA_H
#define ROSLINA_H

#include "Organizm.h"

class Roslina: public Organizm {
    public:
        Roslina(int sila, int x, int y, char symbol, Swiat *swiat);
        virtual void akcja() override; 
        virtual void kolizja(Organizm *inny) override; 
        virtual void rysuj(WINDOW *okno, int x, int y) override; 
        int getColor() const override; 

        virtual Organizm* stworzPotomka(int x, int y) = 0; 

    protected:
        virtual void probujRozsiac();
        static const int szansaRozsiania=3;//%
};



#endif //ROSLINA_H
