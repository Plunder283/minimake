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
    char *rule = NULL;
    char *file_str = NULL;
    
    for (int i=1; i != argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            print_options();
            return 0;
        } else if (strcmp(argv[i], "-f") == 0) {
            
            if (i == argc-1) {
                printf("Error no file is given after \"-f\"");
                return 3;
            } else if (argv[i+1][0] == '-') {
                printf("Error no file is given after \"-f\"");
                return 2;
            }

            file_str = argv[i+1];
        }
    }

    
    // DEBUG (A commenter après)
    if (file_str != NULL)
        printf("File_str = %s\n", file_str);
    else 
        printf("File_str = NULL\n");

    if (rule != NULL)
        printf("rule = %s\n", file_str);
    else 
        printf("rule = NULL\n");

    return 0;
}