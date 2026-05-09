#include <stddef.h>
#include <stdio.h>

#include "../utils/utils.h"
#include "../cli/pretty_print.h"

static void print_variable_from_list_for_print_makefile(struct variable **var_list) {
    for (int i = 0; var_list[i] != NULL; i++) {
        printf("'%s' = '%s'\n", var_list[i]->name, var_list[i]->value);
    }
}

static void print_rules_from_list_for_print_makefile(struct rule **rule_list) {
    for (int i = 0; rule_list[i] != NULL; i++) {
        printf("(%s):", rule_list[i]->name);

        if (rule_list[i]->dependencies != NULL) {
            for (int j = 0; rule_list[i]->dependencies[j] != NULL; j++)
                printf(" [%s]", rule_list[i]->dependencies[j]);
        }
        printf("\n");

        char **recipe = rule_list[i]->recipe;
        if (recipe == NULL)
            continue;
        for (int j = 0; recipe[j] != NULL; j++)
            printf("\t'%s'\n", recipe[j]);
    }
}

void print_makefile(struct variable **var_list, struct rule **rule_list) {
    printf("# variables\n");
    
    if (var_list != NULL && var_list[0] != NULL)
        print_variable_from_list_for_print_makefile(var_list);

    printf("\n# rules\n");

    if (rule_list != NULL && rule_list[0] != NULL)
        print_rules_from_list_for_print_makefile(rule_list);
}