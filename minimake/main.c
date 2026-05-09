#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "debug/debug.h"
#include "utils/utils.h"
#include "parser/parser.h"
#include "cli/pretty_print.h"
#include "exec/exec.h"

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
    int file_explicitly_set = 0;
    int print = 0;
    char **targets = malloc(argc * sizeof(char *));
    int target_count = 0;

    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0) {
            print_options();
            free(targets);
            return 0;
        } else if (strcmp(argv[i], "-f") == 0) {
            if (i == argc - 1 || argv[i+1][0] == '-') {
                fprintf(stderr, "Error: no file is given after \"-f\"\n");
                free(targets);
                return 2;
            }
            file_str = argv[i+1];
            file_explicitly_set = 1;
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
        if (file_explicitly_set) {
            fprintf(stderr, "minimake: %s: No such file or directory\n", file_str);
            free(targets);
            return 3;
        }
        fprintf(stderr, "Error: could not open file\n");
        free(targets);
        return 2;
    }

    clean_lines(lines);

    struct variable **var_list = list_variable(lines);
    struct rule **rule_list = list_rule(lines);
    char **original_lines = lines;
    lines = partially_replace_by_variable_content(lines, var_list, rule_list);

    if (lines == NULL) {
        fprintf(stderr, "Error: Makefile Incorrect (Unterminated variable reference)\n");
        free(targets);
        free_variables(var_list);
        free_rules(rule_list);
        free_lines(original_lines);
        return 2;
    }
    free_lines(original_lines);


    if (print && var_list != NULL) {
        print_makefile(var_list, rule_list);
        free_lines(lines);
        free_variables(var_list);
        free_rules(rule_list);
        return 0;
    }


    int ret = compile(var_list, rule_list, targets);

    free(targets);
    free_lines(lines);
    free_variables(var_list);
    free_rules(rule_list);
    return ret;
}