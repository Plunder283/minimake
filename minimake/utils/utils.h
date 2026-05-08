#ifndef UTILSH
#define UTILSH

enum TYPE {
    VARIABLE,
    RECETTE,
    COMMANDE,
    COMMENTAIRE,
    UNDEFINED
};

struct rule {
    char *target;
    char **recipe;
    char **dependencies;
};

struct variable {
    char *name;
    char *value;
};

enum TYPE get_line_type(char *line);

void free_variables(struct variable **var_list);
void free_rules(struct rule **rule_list);
void free_lines(char **buff);

void print_variable_from_list(struct variable **var_list);
void print_rules_from_list(struct rule **rule_list);

char **detect_and_extract_variable_name_in_line(char *line);
char *expand_str(char *str, struct variable **var_list);
#endif /* UTILSH */