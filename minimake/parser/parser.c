#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "../utils/utils.h"

static int count_lines(FILE *file) {
    int count = 0;
    int c;
    
    while ((c = fgetc(file)) != EOF) {
        if (c == '\n')
            count++;
    }

    rewind(file);
    return count + 1; // +1 Pour la dernière ligne
}

char **read_lines_from_file(char *file_str) {
    int allocated = 0;
    if (file_str == NULL) {
        file_str = strdup("Makefile");
        allocated = 1;
    }

    FILE *file = fopen(file_str, "r");
    if (allocated)
        free(file_str);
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

    return lines;
}

static char *parse_line(char *str) {
    enum TYPE type = get_line_type(str);
    char *new_str = malloc(strlen(str) + 3);
    if (new_str == NULL)
        return str;

    if (type == UNDEFINED || type == COMMENTAIRE || type == COMMANDE) {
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

        default:
            free(new_str);
            return str;
    }
    free(str);
    return new_str;
}

void clean_lines(char **lines) {
    for (int i = 0; lines[i] != NULL; i++) {
        lines[i] = parse_line(lines[i]);
    }
}

struct variable **list_variable(char **lines) {
    int count = 0;

    for (int i = 0; lines[i] != NULL; i++) {
        if (get_line_type(lines[i]) == VARIABLE)
            count++;
    }

    struct variable **var_list = malloc(sizeof(struct variable *) * (count + 1));
    int var_list_index = 0;

    for (int i = 0; lines[i] != NULL; i++) {
        char *str = lines[i];

        if (get_line_type(str) == VARIABLE) {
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
            while (str[j] != '\0' && str[j] != '\n' && str[j] != '\r') {
                (var->value)[value_index++] = str[j];
                j++;
            }
            (var->value)[value_index] = '\0';

            var_list[var_list_index++] = var;
        }
    }
    var_list[var_list_index] = NULL;
    return var_list;
}

struct rule **list_rule(char **lines) {
    int count = 0;

    for (int i = 0; lines[i] != NULL; i++) {
        if (get_line_type(lines[i]) == RECETTE)
            count++;
    }

    struct rule **rule_list = malloc(sizeof(struct rule *) * (count + 1));
    int rule_list_index = 0;

    for (int i = 0; lines[i] != NULL; i++) {
        char *str = lines[i];

        if (get_line_type(str) == RECETTE) {
            struct rule *rule = malloc(sizeof(struct rule));
            rule->target = malloc(strlen(str) + 1);
            rule->dependencies = malloc(strlen(str) + 1);

            int dependencies_index = 0;
            int target_index = 0;
            int j = 0;

            while (str[j] != '\0' && str[j] != ':') {
                rule->target[target_index++] = str[j];
                j++;
            }
            rule->target[target_index] = '\0';

            if (str[j] == ':') j++;
            while (str[j] == ' ') j++;

            while (str[j] != '\0' && str[j] != '\n') {
                rule->dependencies[dependencies_index++] = str[j];
                j++;
            }
            rule->dependencies[dependencies_index] = '\0';

            int recipe_len = 0;
            int k = i + 1;
            while (lines[k] != NULL && lines[k][0] == '\t') {
                recipe_len += strlen(lines[k]) + 1;
                k++;
            }
            rule->recipe = malloc(recipe_len + 1);
            int recipe_index = 0;
            k = i + 1;
            while (lines[k] != NULL && lines[k][0] == '\t') {
                int len = strlen(lines[k]);
                memcpy(rule->recipe + recipe_index, lines[k], len);
                recipe_index += len;
                rule->recipe[recipe_index++] = '\n';
                k++;
            }
            rule->recipe[recipe_index] = '\0';

            rule_list[rule_list_index++] = rule;
        }
    }

    rule_list[rule_list_index] = NULL;
    return rule_list;
}

char **partially_replace_by_variable_content(char **lines, struct variable **var_list, struct rule **rule_list) {
    /* Expand les var dans toutes les lignes sauf dans les commandes et met à jour la var list*/

    // Expand les var dans des var
    for (int i = 0; var_list[i] != NULL; i++) {
        char *expanded = expand_str(var_list[i]->value, var_list);
        if (expanded != NULL) {
            free(var_list[i]->value);
            var_list[i]->value = expanded;
        }
    }

    for (int i = 0; lines[i] != NULL; i++) {
        if (get_line_type(lines[i]) == COMMENTAIRE)
            continue;
        if (get_line_type(lines[i]) == RECETTE) // Pour expand les recettes ça se fait dans exec.c
            continue;

        char *expanded = expand_str(lines[i], var_list);
        if (expanded == NULL)
            return NULL;

        free(lines[i]);
        lines[i] = expanded;
    }

    // Expand les var dans les dépendances des regles
    for (int i = 0; rule_list[i] != NULL; i++) {
        if (rule_list[i]->dependencies == NULL)
            continue;
        char *expanded = expand_str(rule_list[i]->dependencies, var_list);
        if (expanded != NULL) {
            free(rule_list[i]->dependencies);
            rule_list[i]->dependencies = expanded;
        }
    }

    return lines;
}


