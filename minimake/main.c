#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>

/*
int parse() {
    FILE *file = fopen();
}
*/

void print_options() {
    printf("Usage: minimake [OPTIONS] [TARGETS]\n");
    printf("\tOPTIONS can be:\n");
    printf("\t\"-h\"            to display the helper\n");
    printf("\t\"-p\"            to print the rules and variables\n");
    printf("\t\"-f\" <filename> to change the make config file, \"Makefile\" by default\n");
    printf("\tTARGETS are target name of makefile rule to execute");
}

int main(int argc, char *argv[]) {
    char *rule = strdup("Makefile");
    
    for (int i=1; i != argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            print_options();
            return 0;
        } else if (strcmp(argv[i], "-f") == 0) {
            if (i == argc-1) {
                printf("Error no file is given after \"-f\"");
                free(rule);
                return 3;
            }
        }
    }

    
    free(rule);
    return 0;
}