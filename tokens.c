#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define p(...) printf(__VA_ARGS__)

#define DEL " "


void cell_split_line(char *line){

    char *chTokens[6] = {0};
    int intPosition;

    intPosition = 0;

    for (char *token = strtok(line, DEL); token; token=strtok(NULL, DEL) ){
        chTokens[intPosition++] = token;
    }

    intPosition = 0;
    while(chTokens[intPosition])
        p("%s \n", chTokens[intPosition++]);

}


int main (void){
    char str[] = "ls - la file.txt | cat";

    cell_split_line(str);

    return EXIT_SUCCESS;
}
