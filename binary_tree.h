#ifndef BINARY_TREE_H
#define BINARY_TREE_H

typedef struct node {
    char item;
    struct node *left, *right;
} t_node;

typedef struct {
    t_node *root;
} t_binary_tree;

int create(t_binary_tree *arvore, char *texto);
void destroy(t_node *no);
void pre(t_node *no);
void in(t_node *no);
void post(t_node *no);
int height(t_node *no);
t_node *buscar(t_node *no, char item);
void print(t_node *no, int nivel);
#endif
