
#ifndef LIS_H
#define LIS_H
#include "../Zwierze.h"

class Swiat;

class Lis: public Zwierze {
    public: 
        Lis(int x, int y, Swiat *swiat); 
        std::string getNazwa() const override;  
        Organizm* stworzPotomka(int x, int y) override;
        void akcja() override;
};

#endif //LIS_H
