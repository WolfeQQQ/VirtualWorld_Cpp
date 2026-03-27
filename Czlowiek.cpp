
#include "Czlowiek.h"
#include "Swiat.h"
#include "Organizm.h"
#include "Roslina.h" 
#include <string>
#include <vector> 
#include <utility> 

Czlowiek::Czlowiek(int x, int y, Swiat *swiat)
    :Zwierze(5, 4, 'C', x, y, swiat) 
    {
        skillAktywny= false;
        czasUmiejetnosci = 0;
        cooldownUmiejetnosci = 0;
    }
std::string Czlowiek::getNazwa() const {
    return "Czlowiek"; 
}
int Czlowiek::getColor() const {
    return 4; 
}
Organizm* Czlowiek::stworzPotomka(int x, int y) {
    return new Czlowiek(x, y, this -> swiat); 
}

void Czlowiek::akcja(){
    
    if (!isZywy()) {
        return; 
    }

    if (skillAktywny){
        calopalenie();
        czasUmiejetnosci--;

        if (czasUmiejetnosci <= 0) {
            dezaktywujUmiejetnosc();   
        }
    }
    else if (cooldownUmiejetnosci > 0) {
        cooldownUmiejetnosci--; 
    }

    swiat -> dodajLog("RUCH CZLOWIEKA!");

    int klawisz = wgetch(swiat->getOknoPlanszy()); 
     
    int dx = 0, dy = 0;
        switch (klawisz) {
            case 'w': dy = -1; break; 
            case 's': dy = 1; break; 
            case 'a': dx = -1; break; 
            case 'd': dx = 1; break; 
            case 'q': 
                if (czyMoznaUmiejetnosc()) {
                    aktywujUmiejetnosc(); 
                    calopalenie();
                }
                break;

            default:
                return; 
        }
        if (dx != 0 || dy != 0) {
        int nx = x + dx; 
        int ny = y + dy; 

        if (nx >= 0 && nx < swiat->getSzerokosc() && ny >= 0 && ny < swiat->getWysokosc()) {
            Organizm* inny = swiat->getOrganizm(nx, ny); 

            if (inny != nullptr) {
                kolizja(inny); 
            } else {
                setPozycja(nx, ny); 
                if(skillAktywny){
                    calopalenie(); 
                }
            }
        }
    }
    
}

void Czlowiek::aktywujUmiejetnosc(){
    skillAktywny = true;
    czasUmiejetnosci = 5; 
    swiat ->dodajLog("Czlowiek aktywuje umiejetnosc calopalenia!"); 
}

void Czlowiek :: dezaktywujUmiejetnosc() {
    skillAktywny = false; 
    cooldownUmiejetnosci = 5; 
    swiat->dodajLog("Czlowiek dezaktywuje umiejetnosc calopalenia!"); 
}


bool Czlowiek::czyUmiejetnoscAktywna() const {
    return skillAktywny; 
}

bool Czlowiek::czyMoznaUmiejetnosc(){
    return (cooldownUmiejetnosci == 0 && !skillAktywny); 
}

void Czlowiek::calopalenie() {
    if (!skillAktywny) {
        return; 
    }

   int kierunki [8][2] = {{-1,-1}, {-1,0}, {-1,1}, {0,-1}, {0,1}, {1,-1}, {1,0}, {1,1}};

   for (int i = 0; i < 8; i++){
        int nx = x + kierunki[i][0];
        int ny = y + kierunki[i][1];

        if (nx >= 0 && nx < swiat->getSzerokosc() && ny >= 0 && ny < swiat->getWysokosc()) {
            Organizm* organizm = swiat->getOrganizm(nx, ny);
            if (organizm != nullptr) {
                swiat->dodajLog("Calopalenie niszy " + organizm->getNazwa());
                organizm->setZywy(false); 
                swiat->usunOrganizm(organizm); 
            }
            else {
                Organizm* organizm2 = swiat->getOrganizmDoDodania(nx, ny);
                if (organizm2 != nullptr) {
                    swiat->dodajLog("Calopalenie niszy " + organizm2->getNazwa());
                    organizm2->setZywy(false); 
                    swiat->usunOrganizm(organizm2);
                }
            }
        }



   }
}
