/* includes */

#include <ncurses.h>
#include <cstring>
#include <bits/stdc++.h>
#include <string>
#include <iostream>
#include <unordered_map>

#define CTRL_Q 0x11
#define ENTER_KEY 10
#define BACKSPACE 127


#define SPLASH_STRING "Cuneiform -- v.0.0.1"
#define OFFSET 5
#define OFFSET_Y 1

/* enums */
enum class ColorPair{
    WHITE_FOREGROUND_BLACK_BACKGROUND,
    BLACK_FOREGROUND_WHITE_BACKGROUND,
};


typedef struct row{
    std::string row_str; //the content of the row
    int len; //strlen
}row;

/* editorConfig */
struct editor{
    int screen_height, screen_width; //screen width
    int curr_y, curr_x; //cursor positions


    int ecy, ecx; //editing cursor positions
    //always move the editing cursor positions when inserting or removing text, or moving around the text canvas
    //ecx represents the position index of the characters of the string in memory
    //ecy represents the index of the string, which is in relation to its row

    // std::string editor_string;

    std::unordered_map<int,row> editor_rows; //content in editor represented in memory as a map of rows
};



static struct editor Editor;

void addRow(int idy, std::string row_str, int len){
    
    row new_row = {row_str,len};

    Editor.editor_rows[idy]=new_row;
}

void init(){
    initscr();
    raw();
    keypad(stdscr,TRUE);
    noecho();
    start_color();
    use_default_colors();
    // nonl();
    // nodelay(stdscr,TRUE);

    init_pair(static_cast<short>(ColorPair::BLACK_FOREGROUND_WHITE_BACKGROUND),COLOR_BLACK,COLOR_WHITE);
    init_pair(static_cast<short>(ColorPair::WHITE_FOREGROUND_BLACK_BACKGROUND),COLOR_WHITE,COLOR_BLACK);


    getmaxyx(stdscr,Editor.screen_height,Editor.screen_width);
}

void updateCursorPosition(int y,int x){

    move(y,x); //move cursor to y and x position
    getyx(stdscr,Editor.curr_y,Editor.curr_x); //update the cursor position in editor struct
}



void addChar(int ch){
    addch(ch);
    getyx(stdscr,Editor.curr_y,Editor.curr_x);
}


void lineNumbering(int start,int end){

    int i = 0;
    for (int j=start; j<end; j++){
        mvwprintw(stdscr,i,0,"%4d",j);
        i++;
    }
}

void bottomTab(){
        int saved_curr_y = Editor.curr_y;
        int saved_curr_x = Editor.curr_x;
        attron(COLOR_PAIR(static_cast<short>(ColorPair::BLACK_FOREGROUND_WHITE_BACKGROUND)));
        mvwprintw(stdscr,Editor.screen_height-1,0,"HELP: Ctrl Q to Quit | Cursor position: %d,%d | ECY: %d, ECX: %d",Editor.curr_y,Editor.curr_x,Editor.ecy,Editor.ecx);


        getyx(stdscr,Editor.curr_y,Editor.curr_x);
        for(int i=Editor.curr_x;i<Editor.screen_width;i++){
            mvwprintw(stdscr,Editor.screen_height-1,i," ");
        }
        
        attroff(COLOR_PAIR(static_cast<short>(ColorPair::BLACK_FOREGROUND_WHITE_BACKGROUND)));
        updateCursorPosition(saved_curr_y,saved_curr_x);//bring cursor back to editing position
}

void printLanding(){
        getyx(stdscr,Editor.curr_y,Editor.curr_x);

        attron(COLOR_PAIR(static_cast<short>(ColorPair::WHITE_FOREGROUND_BLACK_BACKGROUND)));
        mvwprintw(stdscr,Editor.screen_height*0.5,Editor.screen_width*0.5 - strlen(SPLASH_STRING)/2,SPLASH_STRING);

        // lineNumbering();

        attroff(COLOR_PAIR(static_cast<short>(ColorPair::WHITE_FOREGROUND_BLACK_BACKGROUND)));
        // bottomTab();



        refresh();
}

void render(int y1, int y2){
    lineNumbering(y1,y2);
    
    int j = 0;
    for(int i = y1; i<y2 ; i++){
        if(Editor.editor_rows[i].len != 0)
            mvwprintw(stdscr,j,OFFSET,"%s",Editor.editor_rows[i].row_str.c_str());
        j++;    
    }

    bottomTab();
    // printw("%d:%d",y1,y2);
    refresh();
    // move(Editor.curr_y,Editor.curr_x);
}


int main(){


    //initialization
    init();    
    int ch;
    

    printLanding();

    updateCursorPosition(0,OFFSET);
    Editor.ecx=0;
    Editor.ecy=0;
    getch();    
    clear();

    int rolling_window_start = 0 ;
    int rolling_window_end = getmaxy(stdscr) - OFFSET_Y;

    while(ch != CTRL_Q){ //main program loop
        clear();
        render(rolling_window_start,rolling_window_end); 
        ch = getch();
        switch (ch)
        {

        // case '\033':
        //     getch();
        //     switch(getch()){
        //         case 'A': //up
        //             updateCursorPosition(Editor.curr_y-1,Editor.editor_rows[Editor.ecy-1].len+OFFSET);
        //             Editor.ecx = Editor.editor_rows[Editor.ecy-1].len+OFFSET;
        //             Editor.ecy -= 1;
        //             break;
        //         case 'B': //down
        //             if (Editor.curr_x>Editor.editor_rows[Editor.ecy+1].len+OFFSET){
        //                 updateCursorPosition(Editor.curr_y+1,Editor.editor_rows[Editor.ecy+1].len+OFFSET);
        //                 Editor.ecx = Editor.editor_rows[Editor.ecy+1].len+OFFSET;
        //                 Editor.ecy += 1;
        //             } else{
        //                 updateCursorPosition(Editor.curr_y+1,Editor.curr_x+OFFSET);
        //                 Editor.ecx = Editor.curr_x+OFFSET;
        //                 Editor.ecy += 1;
        //             }
                    
        //         case 'C': //right 
        //         case 'D': //down
        //         default:
        //             break;
        //     }

        case KEY_UP:
            if ( Editor.curr_y == 0 && Editor.ecy != 0 ){
                rolling_window_end--;
                rolling_window_start--;
                // Editor.ecx = OFFSET;
                // Editor.ecy -= 1;
            }
            if ( Editor.curr_x > Editor.editor_rows[Editor.ecy-1].len ) {
                updateCursorPosition(Editor.curr_y-1,Editor.editor_rows[Editor.ecy-1].len+OFFSET);
                Editor.ecx = Editor.editor_rows[Editor.ecy-1].len;
                Editor.ecy -= 1;
                printw("L");
            } else if (Editor.curr_y == 0 && Editor.ecy == 0) {
                Editor.curr_x = 0+OFFSET;
                Editor.ecx = 0;
            } else{
                updateCursorPosition(Editor.curr_y-1,Editor.curr_x);
                Editor.ecy -=1;
            }
            
            break;
        case KEY_DOWN:
            if (Editor.curr_x>Editor.editor_rows[Editor.ecy+1].len+OFFSET){
                updateCursorPosition(Editor.curr_y+1,Editor.editor_rows[Editor.ecy+1].len+OFFSET);
                Editor.ecx = Editor.editor_rows[Editor.ecy+1].len;
                Editor.ecy += 1;
            } else{
                updateCursorPosition(Editor.curr_y+1,(Editor.editor_rows[Editor.ecy+1].len) == 0 ? OFFSET : Editor.curr_x);
                // Editor.ecx = Editor.curr_x;
                Editor.ecy += 1;
            }
        case KEY_RIGHT:
        case KEY_LEFT:
            break;

        case CTRL_Q:
            break;

        case ENTER_KEY:
            if(Editor.curr_y >= getmaxy(stdscr) - OFFSET_Y-1){
                rolling_window_end++;
                rolling_window_start++;
                // printw("%d,%d",rolling_window_start,rolling_window_end);
            }
            else{
                updateCursorPosition(Editor.curr_y+1,OFFSET);
            }
            Editor.ecx = 0;
            Editor.ecy += 1;
            break;
        case KEY_BACKSPACE:
            if(Editor.curr_x <= OFFSET){
                updateCursorPosition(Editor.curr_y-1,Editor.editor_rows[Editor.ecy-1].len+OFFSET);
                Editor.ecx = Editor.editor_rows[Editor.ecy-1].len;
                Editor.ecy -= 1;
            }
            else{

                Editor.editor_rows[Editor.ecy].row_str.erase(Editor.editor_rows[Editor.ecy].len-1);
                Editor.editor_rows[Editor.ecy].len--;

                updateCursorPosition(Editor.curr_y,Editor.curr_x-1);
                Editor.ecx -= 1;
                // clrtoeol(); //erase the current line to the right of the cursor, inclusive, to the end of the current line. 
                // delch();
            }
            break;
        default:
            // addChar(ch);

            if(Editor.ecx >= Editor.editor_rows[Editor.ecy].len){

                Editor.editor_rows[Editor.ecy].row_str += ch;
            }
            else{
                Editor.editor_rows[Editor.ecy].row_str.insert(Editor.ecx,1,ch);
            }
            Editor.editor_rows[Editor.ecy].len++;
            updateCursorPosition(Editor.curr_y,Editor.curr_x+1);
            Editor.ecx+=1;
            // printw("%d",Editor.editor_rows[Editor.curr_y].len);
            break;
        }
    }
    
    endwin();
    return 0;

}