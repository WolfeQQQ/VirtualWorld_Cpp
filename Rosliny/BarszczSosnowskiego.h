
#ifndef BARSZCZSOSNOWSKIEGO_H
#define BARSZCZSOSNOWSKIEGO_H

#include "../Roslina.h"

class BarszczSosnowskiego: public Roslina {
    public:
        BarszczSosnowskiego(int x, int y, Swiat *swiat);
        std::string getNazwa() const override; 
        Organizm* stworzPotomka(int x, int y) override; 
        void kolizja(Organizm *atakujacy) override;
        void akcja() override; 
};

#endif //BARSZCZSOSNOWSKIEGO_H
