#include <ncurses.h>
#include <string.h>
int main(){
    int ch;
    initscr(); //start curses mode
    raw();  //enable raw mode
    keypad(stdscr,TRUE); //enable keypad and function keys for the regular screen
    noecho(); //do not echo while getch

    mvwprintw(stdscr,0,0,"Type any character to see it in bold");

    ch = getch();

    if(ch==KEY_F(1)) mvwprintw(stdscr,1,0,"F1 key pressed");
    else {
        mvwprintw(stdscr,1,0,"The pressed key is: ");
        attron(A_BOLD);
        mvwprintw(stdscr,1,strlen("The pressed key is: "),"%c",ch);
        attroff(A_BOLD);
    }

    refresh();
    getch();
    endwin();

    return 0;


}