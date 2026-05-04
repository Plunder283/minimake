#ifndef PARSERH
#define PARSERH

struct rule {
    char *target;
    char *recipe;
    struct rule *dependencies;
};

int count_lines(FILE *file);
char **file_to_str_char(char *file_str);
void free_lines(char **buff);
void pretty_lines(char **lines);
char *parse_line(char *str);

#endif /* PARSERH */