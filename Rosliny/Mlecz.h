
#ifndef MLECZ_H
#define MLECZ_H

#include "../Roslina.h"

class Mlecz : public Roslina {
    public:
        Mlecz(int x, int y, Swiat* swiat);
        std::string getNazwa() const override;
        Organizm* stworzPotomka(int x, int y) override;

        void akcja() override;
};

#endif //MLECZ_H