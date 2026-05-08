#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "debug/debug.h"
#include "utils/utils.h"
#include "parser/parser.h"
#include "cli/pretty_print.h"

void print_options() {
    printf("Usage: minimake [OPTIONS] [TARGETS]\n");
    printf("\tOPTIONS can be:\n");
    printf("\t\"-h\"            to display the helper\n");
    printf("\t\"-p\"            to print the rules and variables\n");
    printf("\t\"-f\" <filename> to change the make config file, \"Makefile\" by default\n");
    printf("\tTARGETS are target name of makefile rule to execute");
}

int main(int argc, char *argv[]) {
    char *file_str = NULL;
    int print = 0;
    char **targets = malloc(argc * sizeof(char *));
    int target_count = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            print_options();
            free(targets);
            return 0;
        } else if (strcmp(argv[i], "-f") == 0) {
            if (i == argc - 1) {
                printf("Error no file is given after \"-f\"");
                free(targets);
                return 3;
            } else if (argv[i+1][0] == '-') {
                printf("Error no file is given after \"-f\"");
                free(targets);
                return 2;
            }
            file_str = argv[i+1];
            i++;
        } else if (strcmp(argv[i], "-p") == 0) {
            print = 1;
        } else {
            targets[target_count++] = argv[i];
        }
    }
    targets[target_count] = NULL;

    char **lines = read_lines_from_file(file_str);
    if (lines == NULL) {
        printf("Error: could not open file\n");
        return 2;
    }

    clean_lines(lines);

    struct variable **var_list = list_variable(lines);
    struct rule **rule_list = list_rule(lines);
    lines = partially_replace_by_variable_content(lines, var_list, rule_list);

    
    if (lines == NULL) {
        printf("Erreur: Makefile Incorrect (Variable non refermée)\n");
        return 2;
    }


    if (print && var_list != NULL) {
        print_makefile(var_list, rule_list);
        free_lines(lines);
        free_variables(var_list);
        free_rules(rule_list);
        return 0;
    }


    /*
        TODO:
            - Execution + Choix de la target -> Faire (exec.c exec.h) -> Faudra update le Makefile
            - Verifier si y a pas de loop dans les targets (Casse couille à implementer, à voir si vraiment necessaire)
            - Rajouter des gestions d'erreur (J'aurais du le faire plus tôt malheureusement)

        POST TODO:
            - Faire tags pour voir si c'est ok
            - Me barrer sur une île deserte et creer une ferme
    */


    free(targets);
    free_lines(lines);
    free_variables(var_list);
    free_rules(rule_list);
    return 0;
}