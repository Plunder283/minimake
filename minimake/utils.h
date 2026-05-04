#ifndef UTILSH
#define UTILSH

#include "parser.h"

void print_makefile(struct variable **var_list, struct rule **rule_list);
void print_variable_from_list(struct variable **var_list);
void print_rules_from_list(struct rule **rule_list);
#endif /* UTILSH */