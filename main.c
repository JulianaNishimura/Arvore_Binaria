#include <stdio.h>
#include <string.h>
#include "binary_tree.h"

void handle_create(t_binary_tree **tree, const char *argument){
    t_binary_tree *new_tree = create(argument);

    if (new_tree == NULL) {
        printf("invalid\n");
        return;
    }
    destroy(*tree);
    *tree = new_tree;
}

void handle_height(const t_binary_tree *tree, const char *argument){
    char label;
    int value;

    if (sscanf(argument, " %c", &label) != 1) {
        printf("invalid\n");
        return;
    }
    value = height(tree, label);

    if (value < 0)
        printf("node not found\n");
    else
        printf("%d\n", value);
}

void execute(t_binary_tree **tree, const char *command, const char *argument){
    if (strcmp(command, "create") == 0) {
        handle_create(tree, argument);
    } else if (*tree == NULL) {
        printf("no tree created\n");
    } else if (strcmp(command, "pre") == 0) {
        pre(*tree);
    } else if (strcmp(command, "in") == 0) {
        in(*tree);
    } else if (strcmp(command, "post") == 0) {
        post(*tree);
    } else if (strcmp(command, "height") == 0) {
        handle_height(*tree, argument);
    } else if (strcmp(command, "print") == 0) {
        print(*tree);
    } else {
        printf("unknown command\n");
    }
}

int main(void){
    char line[1000];
    char command[1000];
    char argument[1000];
    t_binary_tree *tree = NULL;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        argument[0] = '\0';
        
        if (sscanf(line, " %15s %4095[^\n]", command, argument) < 1)continue;
        if (strcmp(command, "exit") == 0)break;

        execute(&tree, command, argument);
    }

    destroy(tree);
    return 0;
}