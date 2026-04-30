#ifndef PARSERH
#define PARSERH

struct rule {
    char *target;
    char *recipe;
    struct rule *dependencies;
};

#endif