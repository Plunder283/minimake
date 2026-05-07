#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include "parser.h"
#include "debug.h"
#include "utils.h"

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

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            print_options();
            return 0;
        } else if (strcmp(argv[i], "-f") == 0) {
            if (i == argc - 1) {
                printf("Error no file is given after \"-f\"");
                return 3;
            } else if (argv[i+1][0] == '-') {
                printf("Error no file is given after \"-f\"");
                return 2;
            }
            file_str = argv[i+1];
            i++;
        } else if (strcmp(argv[i], "-p") == 0) {
            print = 1;
        }
    }

    char **lines = file_to_str_char(file_str);
    if (lines == NULL) {
        printf("Error: could not open file\n");
        return 1;
    }

    pretty_lines(lines);

    struct variable **var_list = list_variable(lines);
    struct rule **rule_list = list_rule(lines);
    lines = partially_replace_by_variable_content(lines, var_list);

    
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
    
    // DEBUG
    //partially_replace_by_variable_content(lines, var_list);
    //print_lines(lines);
    // DEBUG END


    /*
        TODO:
            - Execution + Choix de la target -> Faire (exec.c exec.h) -> Faudra update le Makefile
            - Verifier si y a pas de loop dans les targets (Casse couille à implementer, à voir si vraiment necessaire)
            - Rajouter des gestions d'erreur (J'aurais du le faire plus tôt malheureusement)

        POST TODO:
            - Faire tags pour voir si c'est ok
            - Me barrer sur une île deserte et creer une ferme
    */


    free_lines(lines);
    free_variables(var_list);
    free_rules(rule_list);
    return 0;
}