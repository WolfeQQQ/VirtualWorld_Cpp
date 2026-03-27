
#ifndef TRAWA_H
#define TRAWA_H

#include "../Roslina.h"

class Trawa: public Roslina {
    public:
        Trawa(int x, int y, Swiat *swiat);
        std::string getNazwa() const override;
        Organizm* stworzPotomka(int x, int y) override;
};

#endif //TRAWA_H
