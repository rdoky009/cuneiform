#include <ncurses.h>
#include <string.h>

#define SPLASH_STRING "Cuneiform -- v.0.0.1"

enum class ColorPair{
    WHITE_FOREGROUND_BLACK_BACKGROUND,
    BLACK_FOREGROUND_WHITE_BACKGROUND,
};


int main(){

    initscr();
    raw();
    keypad(stdscr,TRUE);
    noecho();
    start_color();
    use_default_colors();

    int screen_height, screen_width;
    getmaxyx(stdscr,screen_height,screen_width);
    int curr_y, curr_x;

    init_pair(static_cast<short>(ColorPair::BLACK_FOREGROUND_WHITE_BACKGROUND),COLOR_BLACK,COLOR_WHITE);
    init_pair(static_cast<short>(ColorPair::WHITE_FOREGROUND_BLACK_BACKGROUND),COLOR_WHITE,COLOR_BLACK);


    attron(COLOR_PAIR(static_cast<short>(ColorPair::WHITE_FOREGROUND_BLACK_BACKGROUND)));
    mvwprintw(stdscr,screen_height*0.5,screen_width*0.5 - strlen(SPLASH_STRING)/2,SPLASH_STRING);
    
    for (int i=0; i<screen_height; i++){
        mvwprintw(stdscr,i,0,"~");
    }

    attroff(COLOR_PAIR(static_cast<short>(ColorPair::WHITE_FOREGROUND_BLACK_BACKGROUND)));

    attron(COLOR_PAIR(static_cast<short>(ColorPair::BLACK_FOREGROUND_WHITE_BACKGROUND)));
    mvwprintw(stdscr,screen_height-1,0,"HELP: Press any key to continue");
    
    getyx(stdscr,curr_y,curr_x);
    
    for(int i=curr_x;i<screen_width;i++){
        mvwprintw(stdscr,screen_height-1,i," ");
    }
    
    attroff(COLOR_PAIR(static_cast<short>(ColorPair::BLACK_FOREGROUND_WHITE_BACKGROUND)));
    refresh();
    getch();
    
    
    
    endwin();
    return 0;

}