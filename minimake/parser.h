#ifndef PARSERH
#define PARSERH

enum TYPE {
    VARIABLE,
    RECETTE,
    COMMANDE,
    UNDEFINED
};

struct rule {
    char *target;
    char *recipe;
    struct rule *dependencies;
};

struct variable {
    char *name;
    char *value;
};

int count_lines(FILE *file);
char **file_to_str_char(char *file_str);
void free_lines(char **buff);
void pretty_lines(char **lines);
char *parse_line(char *str);
struct variable **list_variable(char **lines);

#endif /* PARSERH */