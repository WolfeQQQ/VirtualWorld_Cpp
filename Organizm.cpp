
#include "Organizm.h"
#include "Swiat.h"

Organizm::Organizm(int sila, int inicjatywa, char symbol, int x, int y, Swiat *swiat) 
    :   sila(sila),
        inicjatywa(inicjatywa),
        wiek(0), 
        symbol(symbol), 
        x(x), 
        y(y), 
        zywy(true), 
        swiat(swiat) 
        {

        }

Organizm::~Organizm() {
    
}      
int Organizm::getSila() const {
    return sila;
}
int Organizm::getInicjatywa() const {
    return inicjatywa;
}
int Organizm::getWiek() const {
    return wiek;
}
char Organizm::getSymbol() const {
    return symbol;
}
bool Organizm::isZywy() const {
    return zywy;
}
int Organizm::getX() const {
    return x;
}
int Organizm::getY() const {
    return y;
}
void Organizm::setZywy(bool zywy) {
    this->zywy = zywy;
}
void Organizm::ZwiekszWiek() {
    wiek++;
}
void Organizm::setPozycja(int x, int y) {
    this->x = x;
    this->y = y;
} 
int Organizm::getColor() const {
    return 1; // domyslny kolor
} 
bool Organizm::czyOdbilAtak(Organizm *atakujacy) {
    return false; 
}
bool Organizm::probaUcieczki() {
    return false; 
}

void Organizm::zmienSile(int zmiana) {
    this -> sila += zmiana; 
}