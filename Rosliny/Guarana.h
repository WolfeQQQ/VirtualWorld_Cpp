
#ifndef GUARANA_H
#define GUARANA_H

#include "../Roslina.h"

class Guarana: public Roslina {
    public:
        Guarana(int x, int y, Swiat *swiat);
        std::string getNazwa() const override;
        Organizm* stworzPotomka(int x, int y) override;
        void kolizja(Organizm *atakujacy) override;
};

#endif //GUARANA_H
