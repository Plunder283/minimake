#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "parser.h"

// Je met ces fonctions dans utils parce qu'elles seront pratique pour le -p
void print_variable_from_list(struct variable **var_list) {
    for (int i = 0; var_list[i] != NULL; i++) {
        printf("%s = %s\n", var_list[i]->name, var_list[i]->value);
    }
}

void print_rules_from_list(struct rule **rule_list) {
    for (int i = 0; rule_list[i] != NULL; i++) {
        printf("target: %s\n", rule_list[i]->target);
        printf("dependencies: %s\n", rule_list[i]->dependencies ? rule_list[i]->dependencies : "(none)");
        printf("recipe: %s\n", rule_list[i]->recipe ? rule_list[i]->recipe : "(none)");
    }
}

static void print_variable_from_list_for_print_makefile(struct variable **var_list) {
    for (int i = 0; var_list[i] != NULL; i++) {
        printf("'%s' = '%s'\n", var_list[i]->name, var_list[i]->value);
    }
}

static void print_rules_from_list_for_print_makefile(struct rule **rule_list) {
    for (int i = 0; rule_list[i] != NULL; i++) {
        printf("(%s):", rule_list[i]->target);
        printf("[%s] ", rule_list[i]->dependencies ? rule_list[i]->dependencies : "(none)");
        printf("recipe: %s\n", rule_list[i]->recipe ? rule_list[i]->recipe : "(none)");
    }
}

/* 
    TODO :
        - Creer des fonctions statique pour print_makefile comme sur le sujet
        - Une fois le remplacement de variable par valeur implémenté faire en sorte que -p print le contenu des variables

*/

void print_makefile(struct variable **var_list, struct rule **rule_list) {
    printf("# variable\n");
    print_variable_from_list_for_print_makefile(var_list);
    printf("\n");
    printf("# rules\n");
    print_rules_from_list_for_print_makefile(rule_list);
}