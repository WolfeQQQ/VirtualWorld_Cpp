
#ifndef WILCZEJAGODY_H
#define WILCZEJAGODY_H

#include "../Roslina.h"

class WilczeJagody: public Roslina {
    public:
        WilczeJagody(int x, int y, Swiat *swiat);
        std::string getNazwa() const override;
        Organizm* stworzPotomka(int x, int y) override;  
        void kolizja(Organizm *atakujacy) override;   
};

#endif //WILCZEJAGODY_H
