#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {

    system("clear");

    int c;
    for(c = 0; argv[c] != NULL; c++)
        printf("%s\n", argv[c]);
        
    return 0;
}

