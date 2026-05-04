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

void print_makefile() {

}

int count_lines(FILE *file) {
    int count = 0;
    int c;
    
    while ((c = fgetc(file)) != EOF) {
        if (c == '\n')
            count++;
    }

    rewind(file);
    return count + 1; // +1 Pour la dernière ligne
}

char **file_to_str_char(char *file_str) {
    if (file_str == NULL) {
        file_str = strdup("Makefile");
    } 

    FILE *file = fopen(file_str, "r");
    if (file == NULL) {
        return NULL;
    }

    int nb_line = count_lines(file);

    size_t size = 0;
    int index = 0;
    char *lineptr = NULL;
    char **lines = malloc((nb_line + 1) * sizeof(char *)); // +1 pour ajouter NULL pour delim la fin du tableau
    
    while (getline(&lineptr, &size, file) != -1) {
        lines[index++] = strdup(lineptr);
        free(lineptr);
        lineptr = NULL;
        size = 0;
    }
    lines[index] = NULL;
    free(lineptr);
    fclose(file);
    
    // Debug
    for (int i=0; i < index; i++) {
        printf("%s\n", lines[i]);
    }

    free(file_str);
    return lines;
}

void free_lines(char **buff) {
    if (buff == NULL)
        return;

    for (int i=0; buff[i] != NULL; i++) {
        free(buff[i]);
    }
    free(buff);
}

int main(int argc, char *argv[]) {
    char *rule = NULL;
    char *file_str = NULL;
    int print = 0;
    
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
        } else if (strcmp(argv[i], "-p")) {
            // TODO : print_makefile()
            return 0;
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

    if (print == 1)
        printf("print = 1\n");
    else
        printf("print = 0\n");


    char **lines = file_to_str_char(file_str);
    free_lines(lines);
    return 0;
}