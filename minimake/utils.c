#include <stdio.h>
#include "parser.h"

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
        printf("\n");
    }
}

void print_makefile(char **lines);