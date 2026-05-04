#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include "parser.h"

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

    free(file_str);
    return lines;
}

char *parse_line(char *str) {
    enum TYPE type = UNDEFINED;
    int has_type = 0;
    char *new_str = malloc(strlen(str) + 3);
    if (new_str == NULL)
        return str;

    if (str[0] == '\t') {
        type = COMMANDE;
        has_type = 1;
    } else {
        for (int i = 0; str[i] != '\0'; i++) {
            if (str[i] == '=') { 
                type = VARIABLE; 
                has_type = 1; 
                break;
            }
            if (str[i] == ':') {
                type = RECETTE;
                has_type = 1;
                break;
            }
        }
    }

    if (!has_type) {
        free(new_str);
        return str;
    }

    int index = 0;
    int i = 0;
    switch (type) {

        case VARIABLE:
            while (str[i] != '\0' && str[i] != '=') {
                if (str[i] != ' ' && str[i] != '\t') {
                    new_str[index++] = str[i];
                }
                i++;
            }
            new_str[index++] = ' ';
            new_str[index++] = '=';
            new_str[index++] = ' ';
            if (str[i] == '=') i++;
            while (str[i] == ' ' || str[i] == '\t') {
                i++;
            }
            char prev_c = '\0';
            while (str[i] != '\0') {
                char c = (str[i] == '\t') ? ' ' : str[i]; // Degager tab inutiles
                if (c == ' ' && prev_c == ' ') {
                    i++;
                    continue;
                }
                new_str[index++] = c;
                prev_c = c;
                i++;
            }
            new_str[index] = '\0';
            break;

        case RECETTE:
            while (str[i] != '\0' && str[i] != ':') {
                if (str[i] != ' ')
                    new_str[index++] = str[i];
                i++;
            }
            if (str[i] == ':') {
                new_str[index++] = ':';
                new_str[index++] = ' ';
                i++;
            }
            while (str[i] == ' ' || str[i] == '\t') i++;
            char prev = '\0';
            while (str[i] != '\0') {
                char c = (str[i] == '\t') ? ' ' : str[i]; // Degager les tabulations inutiles
                if (c == ' ' && prev == ' ') {
                    i++;
                    continue;
                }
                new_str[index++] = c;
                prev = c;
                i++;
            }
            new_str[index] = '\0';
            break;

        case COMMANDE:
            free(new_str);
            return str;
    }
    free(str);
    return new_str;
}

void pretty_lines(char **lines) {
    for (int i = 0; lines[i] != NULL; i++) {
        lines[i] = parse_line(lines[i]);
    }
}

void free_lines(char **buff) {
    if (buff == NULL)
        return;

    for (int i=0; buff[i] != NULL; i++) {
        free(buff[i]);
    }
    free(buff);
}

struct variable **list_variable(char **lines) {
    int count = 0;

    // Compte le nb de definition de variable
    for (int i=0; lines[i] != NULL; i++) {
        char *str = lines[i];
        enum TYPE type = UNDEFINED;

        if (str[0] == '\t') {
            continue;
        }

        for (int i = 0; str[i] != '\0'; i++) {
            if (str[i] == '=') { 
                count++;
                break;
            }
        }
    }

    struct variable **var_list = malloc(sizeof(struct variable *) * (count + 1));
    int var_list_index = 0;

    for (int i=0; lines[i] != NULL; i++) {
        char *str = lines[i];
        enum TYPE type = UNDEFINED;

        if (str[0] == '\t') {
            continue;
        }

        for (int j = 0; str[j] != '\0'; i++) {
            if (str[j] == '=') { 
                type = VARIABLE;
                break;
            }
        }

        if (type = VARIABLE) {
            struct variable *var = malloc(sizeof(struct variable));
            var->name = malloc(strlen(str + 1));
            var->value = malloc(strlen(str + 1));
            int name_index = 0;
            int value_index = 0;
            int j = 0;
            while (str[j] != '\0') {
                if (str[j] == ' ' ) {
                    break;
                }

                (var->name)[name_index++] = str[j];
                j++;
            }
            (var->name)[name_index] = '\0';
            j = j + 3; // Aller après le '=' + ' '
            while (str[j] != '\0') {
                (var->value)[value_index++] = str[j]; 
                j++;
            }
            (var->value)[value_index] = '\0';

            var_list[var_list_index++] = var;
        }
    }

}
