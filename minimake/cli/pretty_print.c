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
    for (int i=0; rule_list[i] != NULL; i++) {
        printf("(%s):", rule_list[i]->target);
        
        int first = 1;
        int has_dependencies = 0;
        for (int j=0; rule_list[i]->dependencies[j] != '\0'; j++) {
            has_dependencies = 1;
            if (first) {
                printf(" [%c", rule_list[i]->dependencies[j]);
                first = 0;
            } else if (rule_list[i]->dependencies[j] == ' '){
                printf("]");
                first = 1;
            } else {
                printf("%c", rule_list[i]->dependencies[j]);
            }
        }
        if (has_dependencies)
            printf("]\n");
        printf("%s\n", rule_list[i]->recipe ? rule_list[i]->recipe : "");
    }
}

void print_makefile(struct variable **var_list, struct rule **rule_list) {
    printf("# variable\n");
    print_variable_from_list_for_print_makefile(var_list);
    printf("\n");
    printf("# rules\n");
    print_rules_from_list_for_print_makefile(rule_list);
}