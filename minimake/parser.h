#ifndef PARSERH
#define PARSERH

enum TYPE {
    VARIABLE,
    RECETTE,
    COMMANDE,
    COMMENTAIRE,
    UNDEFINED
};

struct rule {
    char *target;
    char *recipe;
    char *dependencies;
};

struct variable {
    char *name;
    char *value;
};

enum TYPE get_line_type(char *line);
int count_lines(FILE *file);
char **file_to_str_char(char *file_str);
void free_lines(char **buff);
void pretty_lines(char **lines);
struct variable **list_variable(char **lines);
void free_variables(struct variable **var_list);
struct rule **list_rule(char **lines);
void free_rules(struct rule **rule_list);
char **partially_replace_by_variable_content(char **lines, struct variable **var_list);

#endif /* PARSERH */