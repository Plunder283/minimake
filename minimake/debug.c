#include <stdio.h>

void print_lines(char **lines) {
    for (int i=0; lines[i]; i++) {
        printf("%s\n", lines[i]);
    }
}