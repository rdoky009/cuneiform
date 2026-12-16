#include <ncurses.h>
#include <iostream>


int main(){
    initscr(); 
    noecho(); 
    cbreak();
    keypad(stdscr,TRUE);
    curs_set(1);

    if(has_colors()==FALSE){
        endwin();
        std::cout << "Your terminal does not support colors." << std::endl;
        return 1;
    }

    start_color();
    init_pair(1,COLOR_WHITE,COLOR_BLUE);
    init_pair(2,COLOR_BLACK,COLOR_YELLOW);


    attron(COLOR_PAIR(2));

    int y,x;

    getmaxyx(stdscr, y, x);
    
    y *= 0.5;
    x *= 0.5;
    x -= 6;

    mvwprintw(stdscr,y,x,"Hello World!");

    attroff(COLOR_PAIR(2));

    attron(COLOR_PAIR(1));
    mvwprintw(stdscr,2,2,"hi, world! (from corner)");
    refresh();

    attroff(COLOR_PAIR(1));
    getch();

    endwin();

    return 0;


}