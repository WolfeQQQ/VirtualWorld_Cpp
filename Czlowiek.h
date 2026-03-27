
#ifndef CZLOWIEK_H
#define CZLOWIEK_H
#include "Zwierze.h"


class Czlowiek : public Zwierze {
    public: 
        Czlowiek(int x, int y, Swiat *swiat);//
        void akcja() override;
        
        std::string getNazwa() const override; //
        int getColor() const override; //
        Organizm* stworzPotomka(int x, int y) override;//
        bool czyUmiejetnoscAktywna() const; //
        bool czyMoznaUmiejetnosc(); //
       
    

    private:
        bool skillAktywny;
        int czasUmiejetnosci;
        int cooldownUmiejetnosci;
        void aktywujUmiejetnosc(); 
        void dezaktywujUmiejetnosc(); 
        void calopalenie(); 
};



#endif //CZLOWIEK_H
