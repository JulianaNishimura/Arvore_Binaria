#include "binary_tree.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void skip_spaces(const char **cursor){
    while (isspace(**cursor))
        (*cursor)++;
}

int consume(const char **cursor, char expected){
    skip_spaces(cursor);
    if (**cursor != expected) return 0;
    (*cursor)++;
    return 1;
}

int is_label(char c){
    return !isspace(c) && !strchr(",()", c);
}

t_node *create_node(char label){
    t_node *node = calloc(1, sizeof(t_node));
    if (node != NULL) node->label = label;
    return node;
}

int parse_subtree(const char **cursor, t_node **out){
    *out = NULL;
    if (!consume(cursor, '('))return 0;

    if (consume(cursor, ')'))return 1;

    skip_spaces(cursor);
    if (!is_label(**cursor))return 0;

    *out = create_node(*(*cursor)++);
    return *out != NULL && consume(cursor, ',')
        && parse_subtree(cursor, &(*out)->left)
        && consume(cursor, ',')
        && parse_subtree(cursor, &(*out)->right)
        && consume(cursor, ')');
}

t_binary_tree *create(const char *text){
    t_binary_tree *tree = calloc(1, sizeof(t_binary_tree));

    if (tree == NULL) return NULL;
    if (!parse_subtree(&text, &tree->root) || !consume(&text, '\0')) {
        destroy(tree);
        return NULL;
    }
    return tree;
}

void print_label(const t_node *node, int *first){
    printf(*first ? "%c" : " %c", node->label);
    *first = 0;
}

void pre_nodes(const t_node *node, int *first){
    if (node == NULL)return;
    print_label(node, first);
    pre_nodes(node->left, first);
    pre_nodes(node->right, first);
}

void in_nodes(const t_node *node, int *first){
    if (node == NULL)return;
    in_nodes(node->left, first);
    print_label(node, first);
    in_nodes(node->right, first);
}

void post_nodes(const t_node *node, int *first){
    if (node == NULL)return;
    post_nodes(node->left, first);
    post_nodes(node->right, first);
    print_label(node, first);
}

void pre(const t_binary_tree *tree){
    int first = 1;
    pre_nodes(tree->root, &first);
    printf("\n");
}

void in(const t_binary_tree *tree){
    int first = 1;
    in_nodes(tree->root, &first);
    printf("\n");
}

void post(const t_binary_tree *tree){
    int first = 1;
    post_nodes(tree->root, &first);
    printf("\n");
}

const t_node *find_node(const t_node *node, char label){
    const t_node *found;

    if (node == NULL || node->label == label)return node;
    found = find_node(node->left, label);
    return found != NULL ? found : find_node(node->right, label);
}

int node_height(const t_node *node){
    int left, right;

    if (node == NULL)return -1;
    left = node_height(node->left);
    right = node_height(node->right);
    return 1 + (left > right ? left : right);
}

int height(const t_binary_tree *tree, char label){
    return node_height(find_node(tree->root, label));
}

void print_nodes(const t_node *node, int depth){
    if (node == NULL)return;
    print_nodes(node->right, depth + 1);
    printf("%*s%c\n", depth * 4, "", node->label);
    print_nodes(node->left, depth + 1);
}

void print(const t_binary_tree *tree){
    print_nodes(tree->root, 0);
}

void destroy_nodes(t_node *node){
    if (node == NULL)return;
    destroy_nodes(node->left);
    destroy_nodes(node->right);
    free(node);
}

void destroy(t_binary_tree *tree){
    if (tree == NULL)return;
    destroy_nodes(tree->root);
    free(tree);
}