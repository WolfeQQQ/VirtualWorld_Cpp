
#ifndef ORGANIZM_H
#define ORGANIZM_H

#include <string>
#include <vector>
#include <ncurses.h>

class Swiat; 

class Organizm {
    protected:
        int sila; 
        int inicjatywa; 
        int wiek; 
        char symbol; 
        int x; 
        int y; 
        bool zywy; 
        Swiat * swiat; 
    public:
        Organizm(int sila, int inicjatywa, char symbol, int x, int y, Swiat *swiat);
        virtual ~Organizm(); 
        virtual void akcja() = 0; 
        virtual void kolizja(Organizm *inny) = 0; 
        virtual void rysuj(WINDOW *okno, int x, int y) = 0; 
        virtual std::string getNazwa() const = 0; 
        virtual int getColor() const = 0; 

        
        virtual void ZwiekszWiek();
        int getSila() const; 
        int getInicjatywa() const; 
        int getWiek() const; 
        char getSymbol() const; 
        bool isZywy() const; 
        void setZywy(bool zywy); 
        int getX() const; 
        int getY() const; 
        virtual void setPozycja(int x, int y); 
        virtual bool czyOdbilAtak(Organizm *atakujacy); 
        virtual bool probaUcieczki();
        virtual void zmienSile(int zmiana); 
        virtual Organizm* stworzPotomka(int x, int y) = 0; 
       
};


#endif //ORGANIZM_H

