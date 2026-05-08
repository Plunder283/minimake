#include <stddef.h>
#include <stdlib.h>
#include "../utils/utils.h"

// S'occuper de ce ficier plus tard

static char *expand_str(char *str, struct variable **var_list) {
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

static char **partially_replace_by_variable_content(char **lines, struct variable **var_list) {
    // Expand les var dans des var
    for (int i = 0; var_list[i] != NULL; i++) {
        char *expanded = expand_str(var_list[i]->value, var_list);
        if (expanded != NULL) {
            free(var_list[i]->value);
            var_list[i]->value = expanded;
        }
    }

    for (int i = 0; lines[i] != NULL; i++) {
        if (get_line_type(lines[i]) == COMMENTAIRE)
            continue;

        char *expanded = expand_str(lines[i], var_list);
        if (expanded == NULL)
            return NULL;

        free(lines[i]);
        lines[i] = expanded;
    }
    return lines;
}