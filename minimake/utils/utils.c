#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

/* ========== Fonction Free ============= */

void free_rules(struct rule **rule_list) {
    if (rule_list == NULL)
        return;
    for (int i = 0; rule_list[i] != NULL; i++) {
        free(rule_list[i]->name);
        if (rule_list[i]->dependencies != NULL) {
            for (int j = 0; rule_list[i]->dependencies[j] != NULL; j++)
                free(rule_list[i]->dependencies[j]);
            free(rule_list[i]->dependencies);
        }
        if (rule_list[i]->recipe != NULL) {
            for (int j = 0; rule_list[i]->recipe[j] != NULL; j++)
                free(rule_list[i]->recipe[j]);
            free(rule_list[i]->recipe);
        }
        free(rule_list[i]);
    }
    free(rule_list);
}

void free_variables(struct variable **var_list) {
    if (var_list == NULL)
        return;
    for (int i = 0; var_list[i] != NULL; i++) {
        free(var_list[i]->name);
        free(var_list[i]->value);
        free(var_list[i]);
    }
    free(var_list);
}

void free_lines(char **buff) {
    if (buff == NULL)
        return;

    for (int i=0; buff[i] != NULL; i++) {
        free(buff[i]);
    }
    free(buff);
}

/* ========== Parsing ================= */

enum TYPE get_line_type(char *line) {
    if (line == NULL || line[0] == '\0' || line[0] == '\n')
        return UNDEFINED;

    if (line[0] == '#')
        return COMMENTAIRE;

    int starts_with_whitespace = (line[0] == '\t' || line[0] == ' ');

    for (int i = 0; line[i] != '\0'; i++) {
        if (line[i] == '=')
            return VARIABLE;
        if (line[i] == ':')
            return starts_with_whitespace ? COMMANDE : RECETTE;
    }

    return starts_with_whitespace ? COMMANDE : UNDEFINED;
}

char **detect_and_extract_variable_name_in_line(char *line) {
    /* Cette fonction devra retourner la liste des noms de variables contenu dans la ligne */

    // Compter le nombre de variable
    int var_nb = 0;

    int is_a_var = 0;
    char closing = '\0'; // Savoir si la var est '${}' ou '$()'
    for (int i=0; line[i] != '\0'; i++) {
        if (line[i] == '$') {
            is_a_var = 1;
            continue;
        } else if (is_a_var && (line[i] == '(' || line[i] == '{')) {
            if (line[i] == '(') {
                closing = ')';
            } else {
                closing = '}';
            }
            continue;
        } else if (is_a_var && line[i] == closing) {
            is_a_var = 0;
            closing = '\0';
            var_nb++;
            continue;
        }
    }

    // Variable mal faite (pas refermée)
    if (is_a_var) {
        return NULL;
    }

    char *var = malloc(strlen(line) + 1);
    int var_index = 0;
    char **var_list = malloc(sizeof(char *) * (var_nb + 1)); // +1 Pour NULL
    int var_list_index = 0;
    is_a_var = 0;
    closing = '\0';

    for (int i=0; line[i] != '\0'; i++) {
        if (line[i] == '$') {
            is_a_var = 1;
            continue;
        } else if (is_a_var && (line[i] == '(' || line[i] == '{')) {
            closing = (line[i] == '(') ? ')' : '}';
            continue;
        } else if (is_a_var && line[i] == closing) {
            is_a_var = 0;
            closing = '\0';
            var[var_index] = '\0';
            var_list[var_list_index++] = strdup(var);
            var_index = 0;
            continue;
        } else if (is_a_var) {
            var[var_index++] = line[i];
        }
    }
    free(var);
    var_list[var_list_index] = NULL;
    return var_list;
}

// ================= Printing =====================
void print_variable_from_list(struct variable **var_list) {
    for (int i = 0; var_list[i] != NULL; i++) {
        printf("%s = %s\n", var_list[i]->name, var_list[i]->value);
    }
}

void print_rules_from_list(struct rule **rule_list) {
    for (int i = 0; rule_list[i] != NULL; i++) {
        printf("target: %s\n", rule_list[i]->name);
        if (rule_list[i]->dependencies == NULL || rule_list[i]->dependencies[0] == NULL) {
            printf("dependencies: (none)\n");
        } else {
            printf("dependencies:");
            for (int j = 0; rule_list[i]->dependencies[j] != NULL; j++)
                printf(" %s", rule_list[i]->dependencies[j]);
            printf("\n");
        }
        if (rule_list[i]->recipe == NULL) {
            printf("recipe: (none)\n");
        } else {
            printf("recipe:");
            for (int j = 0; rule_list[i]->recipe[j] != NULL; j++)
                printf(" '%s'", rule_list[i]->recipe[j]);
            printf("\n");
        }
    }
}

/*
    TODO :
        - Creer des fonctions statique pour print_makefile comme sur le sujet
        - Une fois le remplacement de variable par valeur implémenté faire en sorte que -p print le contenu des variables

*/