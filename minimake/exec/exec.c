#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#include "../utils/utils.h"
#include "../parser/parser.h"

static int file_exist(char *filename) {
    return access(filename, F_OK) ? 0 : 1; 
}

static struct rule *find_rule(const char *name, struct rule **rule_list) {
    for (int i = 0; rule_list[i] != NULL; i++) {
        if (strcmp(rule_list[i]->name, name) == 0)
            return rule_list[i];
    }

    return NULL;
}

static int run_command(const char *cmd) {
    printf("%s\n", cmd);
    fflush(stdout);
    pid_t pid = fork();
    if (pid < 0)
        return 1;
    
    if (pid == 0) {
        execl("/bin/sh", "sh", "-c", cmd, NULL);
        exit(127);
    }
    int status;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status))
        return WEXITSTATUS(status);
    return 1;
}

static int exec_target(struct rule *target, struct rule **rule_list) {
    for (int i = 0; target->dependencies[i] != NULL; i++) {
        struct rule *dependency = find_rule(target->dependencies[i], rule_list);
        if (dependency == NULL) {
            if (file_exist(target->dependencies[i]))
                continue;
            fprintf(stderr, "minimake: *** No rule to make target '%s', needed by '%s'.  Stop.\n", target->dependencies[i], target->name);
            return 2;
        }
        int ret = exec_target(dependency, rule_list);
        if (ret != 0)
            return ret;
    }

    for (int i = 0; target->recipe[i] != NULL; i++) {
        int ret = run_command(target->recipe[i]);
        if (ret != 0) {
            fprintf(stderr, "minimake: *** [%s] Error %d\n", target->name, ret);
            return 2;
        }
    }
    return 0;
}

int compile(struct variable **var_list, struct rule **rule_list, char **targets) {
    replace_by_variable_content_in_command(rule_list, var_list);

    if (targets[0] == NULL) {
        if (rule_list[0] == NULL) {
            fprintf(stdout, "minimake: *** No targets.  Stop.\n");
            return 2;
        }
        return exec_target(rule_list[0], rule_list);
    }

    for (int i = 0; targets[i] != NULL; i++) {
        struct rule *target = find_rule(targets[i], rule_list);
        if (target == NULL) {
            fprintf(stderr, "minimake: *** No rule to make target '%s'.  Stop.\n", targets[i]);
            return 2;
        }
        int ret = exec_target(target, rule_list);
        if (ret != 0)
            return ret;
    }
    return 0;
}