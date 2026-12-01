#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include"binary_tree.h"

void destroy(t_node *no) {
    if (no != NULL) {
        destroy(no->left);
        destroy(no->right);
        free(no);
    }
}

void espacos(char *texto, int *i) {
    while (isspace((unsigned char)texto[*i])) (*i)++;
}

int consumir(char *texto, int *i, char c) {
    espacos(texto, i);
    if (texto[*i] != c) return 0;
    (*i)++;
    return 1;
}

t_node *criarNo(char *texto, int *i, int *valido) {
    if (!*valido || !consumir(texto, i, '(')) {
        *valido = 0;
        return NULL;
    }
    if (consumir(texto, i, ')')) return NULL;
    char item = texto[*i];
    if (item == '\0' || item == '(' || item == ',' || item == ')') {
        *valido = 0;
        return NULL;
    }
    (*i)++;
    t_node *no = malloc(sizeof(t_node));
    no->item = item;
    no->left = NULL;
    no->right = NULL;
    if (!consumir(texto, i, ',')) *valido = 0;
    no->left = criarNo(texto, i, valido);
    if (*valido && !consumir(texto, i, ',')) *valido = 0;
    no->right = criarNo(texto, i, valido);
    if (*valido && !consumir(texto, i, ')')) *valido = 0;
    return no;
}

int create(t_binary_tree *arvore, char *texto) {
    int i = 0, valido = 1;
    t_node *raiz = criarNo(texto, &i, &valido);
    espacos(texto, &i);
    if (!valido || texto[i] != '\0') {
        destroy(raiz);
        return 0;
    }
    destroy(arvore->root);
    arvore->root = raiz;
    return 1;
}

void pre(t_node *no) {
    if (no != NULL) {
        printf("%c ", no->item);
        pre(no->left);
        pre(no->right);
    }
}

void in(t_node *no) {
    if (no != NULL) {
        in(no->left);
        printf("%c ", no->item);
        in(no->right);
    }
}

void post(t_node *no) {
    if (no != NULL) {
        post(no->left);
        post(no->right);
        printf("%c ", no->item);
    }
}

int height(t_node *no) {
    if (no == NULL) return -1;
    int esq = height(no->left);
    int dir = height(no->right);
    if (esq > dir) return esq + 1;
    return dir + 1;
}

t_node *buscar(t_node *no, char item) {
    if (no == NULL || no->item == item) return no;
    t_node *aux = buscar(no->left, item);
    if (aux != NULL) return aux;
    return buscar(no->right, item);
}

void print(t_node *no, int nivel) {
    if (no != NULL) {
        print(no->right, nivel + 1);
        for (int i = 0; i < nivel; i++) printf("   ");
        printf("%c\n", no->item);
        print(no->left, nivel + 1);
    }
}
