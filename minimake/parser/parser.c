#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "parser.h"
#include "../utils/utils.h"

static int count_lines(FILE *file) {
    int count = 0;
    int c;
    
    while ((c = fgetc(file)) != EOF) {
        if (c == '\n')
            count++;
    }

    rewind(file);
    return count + 1; // +1 Pour la dernière ligne
}

char **read_lines_from_file(char *file_str) {
    int allocated = 0;
    if (file_str == NULL) {
        file_str = strdup("Makefile");
        allocated = 1;
    }

    FILE *file = fopen(file_str, "r");
    if (allocated)
        free(file_str);
    if (file == NULL) {
        return NULL;
    }

    int nb_line = count_lines(file);

    size_t size = 0;
    int index = 0;
    char *lineptr = NULL;
    char **lines = malloc((nb_line + 1) * sizeof(char *)); // +1 pour ajouter NULL pour delim la fin du tableau
    
    while (getline(&lineptr, &size, file) != -1) {
        lines[index++] = strdup(lineptr);
        free(lineptr);
        lineptr = NULL;
        size = 0;
    }
    lines[index] = NULL;
    free(lineptr);
    fclose(file);

    return lines;
}

static char *parse_line(char *str) {
    enum TYPE type = get_line_type(str);
    char *new_str = malloc(strlen(str) + 3);
    if (new_str == NULL)
        return str;

    if (type == UNDEFINED || type == COMMENTAIRE || type == COMMANDE) {
        free(new_str);
        return str;
    }

    int index = 0;
    int i = 0;
    switch (type) {

        case VARIABLE:
            while (str[i] != '\0' && str[i] != '=') {
                if (str[i] != ' ' && str[i] != '\t') {
                    new_str[index++] = str[i];
                }
                i++;
            }
            new_str[index++] = ' ';
            new_str[index++] = '=';
            new_str[index++] = ' ';
            if (str[i] == '=') i++;
            while (str[i] == ' ' || str[i] == '\t') {
                i++;
            }
            while (str[i] != '\0') {
                new_str[index++] = str[i];
                i++;
            }
            new_str[index] = '\0';
            break;

        case RECETTE:
            while (str[i] != '\0' && str[i] != ':') {
                if (str[i] != ' ')
                    new_str[index++] = str[i];
                i++;
            }
            if (str[i] == ':') {
                new_str[index++] = ':';
                new_str[index++] = ' ';
                i++;
            }
            while (str[i] == ' ' || str[i] == '\t') i++;
            char prev = '\0';
            while (str[i] != '\0') {
                char c = (str[i] == '\t') ? ' ' : str[i]; // Degager les tabulations inutiles
                if (c == ' ' && prev == ' ') {
                    i++;
                    continue;
                }
                new_str[index++] = c;
                prev = c;
                i++;
            }
            new_str[index] = '\0';
            break;

        default:
            free(new_str);
            return str;
    }
    free(str);
    return new_str;
}

void clean_lines(char **lines) {
    for (int i = 0; lines[i] != NULL; i++) {
        lines[i] = parse_line(lines[i]);
    }
}

struct variable **list_variable(char **lines) {
    int count = 0;

    for (int i = 0; lines[i] != NULL; i++) {
        if (get_line_type(lines[i]) == VARIABLE)
            count++;
    }

    struct variable **var_list = malloc(sizeof(struct variable *) * (count + 1));
    int var_list_index = 0;

    for (int i = 0; lines[i] != NULL; i++) {
        char *str = lines[i];

        if (get_line_type(str) == VARIABLE) {
            struct variable *var = malloc(sizeof(struct variable));
            var->name = malloc(strlen(str) + 1);
            var->value = malloc(strlen(str) + 1);
            int name_index = 0;
            int value_index = 0;
            int j = 0;
            while (str[j] != '\0') {
                if (str[j] == ' ' ) {
                    break;
                }

                (var->name)[name_index++] = str[j];
                j++;
            }
            (var->name)[name_index] = '\0';
            j = j + 3; // Aller après le '=' + ' '
            while (str[j] != '\0' && str[j] != '\n' && str[j] != '\r') {
                (var->value)[value_index++] = str[j];
                j++;
            }
            (var->value)[value_index] = '\0';

            var_list[var_list_index++] = var;
        }
    }
    var_list[var_list_index] = NULL;
    return var_list;
}

static int is_blank_line(const char *line) {
    if (line[0] == '\n' || line[0] == '\r' || line[0] == '\0') {
        return 1;
    }
    return 0;
}

static int continue_after_useless_char(char **lines, int blank_pos) {
    /* Verifie si une tabulation est mise sans rien derriere */
    int next = blank_pos + 1;
    while (lines[next] != NULL && is_blank_line(lines[next])) {
        next++;
    }

    if (lines[next] != NULL && (lines[next][0] == '\t' || lines[next][0] == ' ')) {
        return 1;
    }

    return 0;
}

static int parse_target(struct rule *rule, const char *str) {
    /* Extrait le nom de la target et renvoie l'index du premier caractere après les ':' */

    rule->name = malloc(strlen(str) + 1);
    int pos = 0;
    int target_len = 0;
    while (str[pos] != '\0' && str[pos] != ':') {
        rule->name[target_len++] = str[pos++];
    }
    rule->name[target_len] = '\0';

    if (str[pos] == ':') {
        pos++;
    }

    while (str[pos] == ' ') {
        pos++;
    }

    return pos;
}

static void parse_dependencies(struct rule *rule, const char *str, int dependecies_start) {
    /* 
    Extrait les dependences
        int dependencies_start -> index du premier char des dependences
    */

    int count = 0;
    int in_word = 0;
    for (int i = dependecies_start; str[i] != '\0' && str[i] != '\n'; i++) {
        if (str[i] != ' ' && !in_word) { 
            count++; in_word = 1;
        }
        else if (str[i] == ' ') {
            in_word = 0;
        }
    }

    rule->dependencies = malloc(sizeof(char *) * (count + 1));
    int depencencies_index = 0;
    char buff[strlen(str) + 1]; // Stockage temporaire pour le mot actuel pour le strdup plus tard
    int buff_len = 0;

    // Ajouter les dependences sous forme de char **
    for (int i = dependecies_start; str[i] != '\0' && str[i] != '\n'; i++) {
        if (str[i] != ' ') {
            buff[buff_len++] = str[i];
        } else if (buff_len > 0) {
            buff[buff_len] = '\0';
            rule->dependencies[depencencies_index++] = strdup(buff);
            buff_len = 0;
        }
    }
    if (buff_len > 0) { // Petite dernière
        buff[buff_len] = '\0';
        rule->dependencies[depencencies_index++] = strdup(buff);
    }
    rule->dependencies[depencencies_index] = NULL;
}

static void parse_recipe(struct rule *rule, char **lines, int start) {
    int count = 0;
    int line = start;
    while (lines[line] != NULL) {
        if (lines[line][0] == '\t' || lines[line][0] == ' ') {
            count++; line++;
        }
        else if (is_blank_line(lines[line])) {
            if (continue_after_useless_char(lines, line)) {
                line++;
            } else {
                break;
            }
        } else {
            break;
        }
    }

    rule->recipe = malloc(sizeof(char *) * (count + 1));
    int cmd_index = 0;
    line = start;
    while (lines[line] != NULL) {
        if (lines[line][0] == '\t' || lines[line][0] == ' ') {
            const char *cmd_start = lines[line];
            while (*cmd_start == '\t' || *cmd_start == ' ')
                cmd_start++;
            char *cmd = strdup(cmd_start);
            size_t len = strlen(cmd);
            while (len > 0 && (cmd[len - 1] == '\n' || cmd[len - 1] == '\r'))
                cmd[--len] = '\0';
            rule->recipe[cmd_index++] = cmd;
            line++;
        } else if (is_blank_line(lines[line])) {
            if (continue_after_useless_char(lines, line)) {
                line++;
            } else {
                break;
            }
        } else {
            break;
        }
    }
    rule->recipe[cmd_index] = NULL;
}

struct rule **list_rule(char **lines) {
    int count = 0;
    for (int i = 0; lines[i] != NULL; i++)
        if (get_line_type(lines[i]) == RECETTE)
            count++;

    struct rule **rule_list = malloc(sizeof(struct rule *) * (count + 1));
    int rule_list_index = 0;

    for (int i = 0; lines[i] != NULL; i++) {
        if (get_line_type(lines[i]) != RECETTE)
            continue;
        struct rule *rule = malloc(sizeof(struct rule));
        int dependecies_start = parse_target(rule, lines[i]);
        parse_dependencies(rule, lines[i], dependecies_start);
        parse_recipe(rule, lines, i + 1);
        rule_list[rule_list_index++] = rule;
    }

    rule_list[rule_list_index] = NULL;
    return rule_list;
}

char *expand_str(char *str, struct variable **var_list) {
    char **vars_in_str = detect_and_extract_variable_name_in_line(str);
    if (vars_in_str == NULL)
        return NULL;

    // Calculer la taille exacte de la nouvelle ligne
    size_t out_len = 0;
    int tmp_is_var = 0;
    int tmp_var_index = 0;
    char tmp_closing = '\0';
    for (int j = 0; str[j] != '\0'; j++) {
        if (str[j] == '$') {
            tmp_is_var = 1;
        } else if (tmp_is_var && (str[j] == '(' || str[j] == '{')) {
            tmp_closing = (str[j] == '(') ? ')' : '}';
        } else if (tmp_is_var && str[j] == tmp_closing) {
            tmp_is_var = 0;
            tmp_closing = '\0';
            char *var_name = vars_in_str[tmp_var_index++];
            for (int k = 0; var_list[k] != NULL; k++) {
                if (strcmp(var_list[k]->name, var_name) == 0) {
                    out_len += strlen(var_list[k]->value);
                    break;
                }
            }
        } else if (!tmp_is_var) {
            out_len++;
        }
    }

    char *result = malloc(out_len + 1);
    int result_index = 0;
    int is_a_var = 0;
    int var_index = 0;
    char closing = '\0';

    for (int j = 0; str[j] != '\0'; j++) {
        if (str[j] == '$') {
            is_a_var = 1;
        } else if (is_a_var && (str[j] == '(' || str[j] == '{')) {
            closing = (str[j] == '(') ? ')' : '}';
        } else if (is_a_var && str[j] == closing) {
            is_a_var = 0;
            closing = '\0';
            char *var_name = vars_in_str[var_index++];
            for (int k = 0; var_list[k] != NULL; k++) {
                if (strcmp(var_list[k]->name, var_name) == 0) {
                    for (int l = 0; var_list[k]->value[l] != '\0'; l++)
                        result[result_index++] = var_list[k]->value[l];
                    break;
                }
            }
        } else if (!is_a_var) {
            result[result_index++] = str[j];
        }
    }
    result[result_index] = '\0';

    free_lines(vars_in_str);
    return result;
}

void replace_by_variable_content_in_command(struct rule **rule_list, struct variable **var_list) {
    for (int i = 0; rule_list[i] != NULL; i++) {
        if (rule_list[i]->recipe == NULL)
            continue;
        for (int j = 0; rule_list[i]->recipe[j] != NULL; j++) {
            char *expanded = expand_str(rule_list[i]->recipe[j], var_list);
            if (expanded != NULL) {
                free(rule_list[i]->recipe[j]);
                rule_list[i]->recipe[j] = expanded;
            }
        }
    }
}

static int count_words(const char *str) {
    int count = 0;
    int in_word = 0;
    for (int i = 0; str[i] != '\0'; i++) {
        if (str[i] != ' ' && !in_word) { 
            count++;
            in_word = 1;
        } else if (str[i] == ' ') {
            in_word = 0;
        }
    }
    return count;
}

static char **split_dependency(char **deps, int replace_index, const char *expanded, int word_count) {
    int dep_count = 0;
    while (deps[dep_count] != NULL) {
        dep_count++;
    }

    char **new_deps = malloc(sizeof(char *) * (dep_count + word_count));
    for (int k = 0; k < replace_index; k++) {
        new_deps[k] = deps[k];
    }

    int new_index = replace_index;
    const char *word_ptr = expanded;
    while (*word_ptr != '\0') {
        
        while (*word_ptr == ' ') {
            word_ptr++;
        }

        if (*word_ptr == '\0')
            break;

        const char *dependency_start = word_ptr;
        while (*word_ptr != '\0' && *word_ptr != ' ') {
            word_ptr++;
        }

        new_deps[new_index++] = strndup(dependency_start, word_ptr - dependency_start);
    }

    for (int k = replace_index + 1; k <= dep_count; k++) {
        new_deps[new_index++] = deps[k];
    }

    return new_deps;
}

static void expand_var_values(struct variable **var_list) {
    for (int i = 0; var_list[i] != NULL; i++) {
        struct variable *saved = var_list[i];
        var_list[i] = NULL;
        char *expanded = expand_str(saved->value, var_list);
        var_list[i] = saved;
        if (expanded != NULL) {
            free(var_list[i]->value);
            var_list[i]->value = expanded;
        }
    }
}

static int expand_lines(char **lines, struct variable **var_list) {
    for (int i = 0; lines[i] != NULL; i++) {
        if (get_line_type(lines[i]) == COMMENTAIRE)
            continue;
        if (get_line_type(lines[i]) == RECETTE) // expand des recettes se fait dans exec.c
            continue;
        char *expanded = expand_str(lines[i], var_list);
        if (expanded == NULL)
            return 0;
        free(lines[i]);
        lines[i] = expanded;
    }
    return 1;
}

static void expand_and_filter_rule_names(struct rule **rule_list, struct variable **var_list) {
    /* Expand le nom des rules et le retire de la liste si vide */
    int write_index = 0;
    for (int i = 0; rule_list[i] != NULL; i++) {
        char *expanded = expand_str(rule_list[i]->name, var_list);
        if (expanded != NULL && expanded[0] == '\0') {
            free(expanded);
            free(rule_list[i]->name);
            if (rule_list[i]->dependencies != NULL) {
                
                for (int j = 0; rule_list[i]->dependencies[j] != NULL; j++)
                    free(rule_list[i]->dependencies[j]);
                
                free(rule_list[i]->dependencies);
            }
            if (rule_list[i]->recipe != NULL) {
                for (int j = 0; rule_list[i]->recipe[j] != NULL; j++)
                    free(rule_list[i]->recipe[j]);

                free(rule_list[i]->recipe);
            }
            free(rule_list[i]);
        } else {
            if (expanded != NULL) {
                free(rule_list[i]->name);
                rule_list[i]->name = expanded;
            }
            rule_list[write_index++] = rule_list[i];
        }
    }
    rule_list[write_index] = NULL;
}

static void expand_rule_dependencies(struct rule **rule_list, struct variable **var_list) {
    for (int i = 0; rule_list[i] != NULL; i++) {
        if (rule_list[i]->dependencies == NULL)
            continue;

        int dep_index = 0;
        while (rule_list[i]->dependencies[dep_index] != NULL) {
            char *expanded = expand_str(rule_list[i]->dependencies[dep_index], var_list);
            if (expanded == NULL) {
                dep_index++;
                continue;
            }

            int word_count = count_words(expanded);
            if (word_count == 0) {
                free(expanded);
                free(rule_list[i]->dependencies[dep_index]);
                int k = dep_index;
                while (rule_list[i]->dependencies[k] != NULL) {
                    rule_list[i]->dependencies[k] = rule_list[i]->dependencies[k + 1];
                    k++;
                }
                continue;
            }
            if (word_count == 1) {
                free(rule_list[i]->dependencies[dep_index]);
                rule_list[i]->dependencies[dep_index] = expanded;
                dep_index++;
                continue;
            }

            char **new_deps = split_dependency(rule_list[i]->dependencies, dep_index, expanded, word_count);
            free(rule_list[i]->dependencies[dep_index]);
            free(rule_list[i]->dependencies);
            free(expanded);
            rule_list[i]->dependencies = new_deps;
            dep_index += word_count;
        }
    }
}

char **partially_replace_by_variable_content(char **lines, struct variable **var_list, struct rule **rule_list) {
    expand_var_values(var_list);
    
    if (!expand_lines(lines, var_list))
        return NULL;

    expand_and_filter_rule_names(rule_list, var_list);
    expand_rule_dependencies(rule_list, var_list);
    return lines;
}


