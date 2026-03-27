#include "Swiat.h"
#include <iostream>
#include <ncurses.h>
#include <cstdlib>
#include <ctime>

int main() 
{
    initscr();
    noecho();
    cbreak();
    keypad(stdscr, TRUE);
    curs_set(0);
    start_color();

    init_pair(1, COLOR_WHITE, COLOR_BLACK); // bialy
    init_pair(2, COLOR_RED, COLOR_BLACK); // czerwony
    init_pair(3, COLOR_GREEN, COLOR_BLACK); // zielony
    init_pair(4, COLOR_YELLOW, COLOR_BLACK); // zolty

    srand(time(nullptr));    
    Swiat symulacja(20,20);
    symulacja.uruchom();
   
    endwin();
    return 0;
}

