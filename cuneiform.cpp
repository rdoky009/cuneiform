/* includes */

#include <ncurses.h>
#include <cstring>
#include <bits/stdc++.h>
#include <string>
#include <iostream>
#include <unordered_map>
#include <fstream> 


#define CTRL_Q 0x11
#define CTRL_S 0x13
#define ENTER_KEY 10
#define BACKSPACE 127


#define SPLASH_STRING "Cuneiform -- v.0.0.1"
#define OFFSET 5
#define OFFSET_Y 2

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
    std::unordered_map<int,row> editor_rows; //content in editor represented in memory as a map of rows
    // std::string editor_string;

    int rolling_window_start;
    int rolling_window_end;


    int lines;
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
        // std::string raw_string = (R"%s",Editor.editor_rows[Editor.ecy].row_str);

        // std::for_each(raw_string.begin(),raw_string.end(),[](char c){
        //     if c=='\':

        // });
        mvwprintw(stdscr,Editor.screen_height-2,0,"Cursor position: %d,%d | ECY: %d, ECX: %d | Raw String: %s",Editor.curr_y,Editor.curr_x,Editor.ecy,Editor.ecx, Editor.editor_rows[Editor.ecy].row_str.c_str());
        attron(COLOR_PAIR(static_cast<short>(ColorPair::BLACK_FOREGROUND_WHITE_BACKGROUND)));
        mvwprintw(stdscr,Editor.screen_height-1,0,"HELP: Ctrl Q to Quit | Ctrl S to Save");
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
        attroff(COLOR_PAIR(static_cast<short>(ColorPair::WHITE_FOREGROUND_BLACK_BACKGROUND)));
        refresh();
}


void render(){
    lineNumbering(Editor.rolling_window_start,Editor.rolling_window_end);
    int j = 0;
    for(int i = Editor.rolling_window_start; i<Editor.rolling_window_end ; i++){
        if(Editor.editor_rows[i].len != 0 || Editor.editor_rows[i].row_str[0] == '\n'){

            std::string row_str = Editor.editor_rows[i].row_str;
            // mvwprintw(stdscr,j,OFFSET,"%s",row_str.c_str());
            int k = 0;
            std::for_each(row_str.begin(),row_str.end(), [&j,&k] (char c) {
                if (c=='\n'){
                    j+=1;
                }
                else{
                    mvwprintw(stdscr,j,k+OFFSET,"%c",c);
                    k+=1;   
                }

            });

        }
        // else if(Editor.editor_rows[i].row_str[0] == '\n'){
        //     printw("hey...");
        // }  
    }
    bottomTab();
    refresh();
}

void handleArrowKey(int ch){
    switch (ch){
        case KEY_UP:

            if ( Editor.curr_y == 0 && Editor.ecy != 0 ){ 
                Editor.rolling_window_end--;
                Editor.rolling_window_start--;
                updateCursorPosition(Editor.curr_y,OFFSET);
                Editor.ecy -= 1;
                Editor.ecx = 0;
            } else if (Editor.ecy == 0) {
                Editor.curr_x = 0+OFFSET;
                Editor.ecx = 0;
            } else if ( Editor.curr_x  > Editor.editor_rows[Editor.ecy-1].len + OFFSET) {
                updateCursorPosition(Editor.curr_y-1,Editor.editor_rows[Editor.ecy-1].len+OFFSET);
                Editor.ecx = Editor.editor_rows[Editor.ecy-1].len;
                Editor.ecy -= 1;
            } else{
                updateCursorPosition(Editor.curr_y-1,Editor.curr_x);
                Editor.ecy -=1;
            }
            
            break;
        case KEY_DOWN:
            if(Editor.ecy >= Editor.lines-1){
                //do nothing
            } else if (Editor.curr_y >= Editor.screen_height - OFFSET_Y-1){
                Editor.rolling_window_end++;
                Editor.rolling_window_start++;
                if (Editor.curr_x>Editor.editor_rows[Editor.ecy+1].len+OFFSET){
                    updateCursorPosition(Editor.curr_y,Editor.editor_rows[Editor.ecy+1].len+OFFSET);
                    Editor.ecx = Editor.editor_rows[Editor.ecy+1].len;
                    Editor.ecy += 1;
                } else{
                    updateCursorPosition(Editor.curr_y,(Editor.editor_rows[Editor.ecy+1].len) == 0 ? OFFSET : Editor.curr_x);
                    Editor.ecy += 1;
                }
            }else if (Editor.curr_x>Editor.editor_rows[Editor.ecy+1].len+OFFSET){
                updateCursorPosition(Editor.curr_y+1,Editor.editor_rows[Editor.ecy+1].len+OFFSET);
                Editor.ecx = Editor.editor_rows[Editor.ecy+1].len;
                Editor.ecy += 1;
            }else{
                updateCursorPosition(Editor.curr_y+1,(Editor.editor_rows[Editor.ecy+1].len) == 0 ? OFFSET : Editor.curr_x);
                Editor.ecy += 1;
            }
            break;
        case KEY_RIGHT:
        
        // Editor.ecx=100;
            if (Editor.ecx >= Editor.editor_rows[Editor.ecy].len){
                //do nothing
            
            }
            else{
                //go right
                Editor.curr_x += 1;
                Editor.ecx += 1;
            }
            break;
        case KEY_LEFT:
            if (Editor.ecx <= 0){
                //do nothing
            }
            else{
                //go left
                Editor.curr_x-=1;
                Editor.ecx -=1;
            }
            break;
    }
}


std::string parseFileToString(){
    std::string parsed_file;
    for(int i = 0; i < Editor.lines; i++){
        
        if(Editor.editor_rows[i].len!=0 || Editor.editor_rows[i].row_str[0]=='\n'){
            parsed_file+=Editor.editor_rows[i].row_str;
        }
    }

    return parsed_file;
}

void handleSave(std::string parsed_file){
    std::ofstream file("default_fn.txt");
    file << parsed_file;
    file.close();
}

int main(){
    //initialization
    init();    
    int ch;
    curs_set(0);
    printLanding();
    updateCursorPosition(0,OFFSET);
    Editor.ecx=0;
    Editor.ecy=0;
    Editor.lines=1;
    getch();    
    clear();
    curs_set(1);

    Editor.rolling_window_start = 0 ;
    Editor.rolling_window_end = getmaxy(stdscr) - OFFSET_Y;

    while(ch != CTRL_Q){ //main program loop
        clear();
        render(); 
        ch = getch();
        switch (ch){
            case KEY_UP:
            case KEY_DOWN:
            case KEY_RIGHT:
            case KEY_LEFT:
                handleArrowKey(ch);
            case CTRL_Q:
                break;
            case CTRL_S:
                handleSave(parseFileToString());
                break;
            case ENTER_KEY:

                if(Editor.ecx < Editor.editor_rows[Editor.ecy].len){
                    Editor.rolling_window_end++;
                    Editor.rolling_window_start++;
                    updateCursorPosition(Editor.curr_y+1,OFFSET);
                    Editor.editor_rows[Editor.ecy+1].row_str = std::string_view(Editor.editor_rows[Editor.ecy].row_str).substr(Editor.ecx); 
                    Editor.editor_rows[Editor.ecy].row_str.erase(Editor.editor_rows[Editor.ecy].len-(Editor.ecx+1));
                    Editor.editor_rows[Editor.ecy].len-= Editor.ecx+1;


                } else if(Editor.curr_y >= Editor.screen_height - OFFSET_Y-1){
                    Editor.rolling_window_end++;
                    Editor.rolling_window_start++;
                    // printw("%d,%d",rolling_window_start,rolling_window_end);
                    updateCursorPosition(Editor.curr_y,OFFSET);
                }
                else{
                    updateCursorPosition(Editor.curr_y+1,OFFSET);
                }
                Editor.editor_rows[Editor.ecy].row_str += '\n';
                // Editor.editor_rows[Editor.ecy].len+=1;
                Editor.ecx = 0;
                Editor.ecy += 1;
                Editor.lines+=1;
                break;
            case KEY_BACKSPACE:
                if(Editor.editor_rows[Editor.ecy].len != 0){

                    Editor.editor_rows[Editor.ecy].row_str.erase(Editor.editor_rows[Editor.ecy].len-1);
                    Editor.editor_rows[Editor.ecy].len--;
                    // printw("u2");
                }

                if ( Editor.curr_y == 0 && Editor.ecy != 0 ){
                    Editor.rolling_window_end--;
                    Editor.rolling_window_start--;
                    // Editor.ecx = OFFSET;
                    // Editor.ecy -= 1;
                } 
                if (Editor.curr_y == 0 && Editor.ecy == 0 && Editor.curr_x == OFFSET) {
                    Editor.curr_x = 0+OFFSET;
                    Editor.ecx = 0;
                }
                else if(Editor.curr_x <= OFFSET){
                    updateCursorPosition(Editor.curr_y-1,Editor.editor_rows[Editor.ecy-1].len+OFFSET);
                    Editor.ecx = Editor.editor_rows[Editor.ecy-1].len;
                    Editor.ecy -= 1;
                    Editor.lines-=1;
                }
                else{

                    updateCursorPosition(Editor.curr_y,Editor.curr_x-1);
                    Editor.ecx -= 1;
                }
                break;
            default:

                if(Editor.ecx >= Editor.editor_rows[Editor.ecy].len){
                    Editor.editor_rows[Editor.ecy].row_str += ch;
                }
                else{
                    Editor.editor_rows[Editor.ecy].row_str.insert(Editor.ecx,1,ch);
                }

                Editor.editor_rows[Editor.ecy].len++;
                updateCursorPosition(Editor.curr_y,Editor.curr_x+1);
                Editor.ecx+=1;

                break;
        }
    }
    
    endwin();
    return 0;

}