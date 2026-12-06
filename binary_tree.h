#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct t_node {
    char label;
    struct t_node *left;
    struct t_node *right;
} t_node;

typedef struct t_binary_tree {
    t_node *root;
} t_binary_tree;

t_binary_tree *create(const char *text);

void destroy(t_binary_tree *tree);

void pre(const t_binary_tree *tree);
void in(const t_binary_tree *tree);
void post(const t_binary_tree *tree);

int height(const t_binary_tree *tree, char label);

void print(const t_binary_tree *tree);

#endif