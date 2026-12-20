#include <string>
#include <stdio.h>
#include <unordered_map>
#include <stdlib.h>

int main(){

    std::unordered_map<int,std::string> strings_map;

    // char *random_ass_string = (char*)malloc(sizeof(char)*10);

    for(int i = 0; i < 10; i++){


        strings_map[i]="";

        printf("%s\n",strings_map[i].c_str());    
    }
    // printf("%s\n",random_ass_string);
    

    return 0;
}