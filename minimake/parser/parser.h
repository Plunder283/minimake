#ifndef PARSERH
#define PARSERH


char **read_lines_from_file(char *file_str);
void free_lines(char **buff);
void clean_lines(char **lines);
struct variable **list_variable(char **lines);
struct rule **list_rule(char **lines);
void replace_by_variable_content_in_command(struct rule **rule_list, struct variable **var_list);
char **partially_replace_by_variable_content(char **lines, struct variable **var_list, struct rule **rule_list);

#endif /* PARSERH */