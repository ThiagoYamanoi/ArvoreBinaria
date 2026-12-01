#include<stdio.h>
#include<string.h>
#include"binary_tree.h"

int main() {
    t_binary_tree arvore;
    arvore.root = NULL;
    char linha[4096], comando[20], item;
    while (fgets(linha, sizeof(linha), stdin)) {
        int pos;
        if (sscanf(linha, "%19s%n", comando, &pos) != 1) continue;
        if (strcmp(comando, "exit") == 0) break;
        if (strcmp(comando, "create") == 0) {
            if (!create(&arvore, linha + pos)) printf("invalid\n");
        } else if (strcmp(comando, "pre") == 0) {
            pre(arvore.root);
            printf("\n");
        } else if (strcmp(comando, "in") == 0) {
            in(arvore.root);
            printf("\n");
        } else if (strcmp(comando, "post") == 0) {
            post(arvore.root);
            printf("\n");
        } else if (strcmp(comando, "height") == 0) {
            if (sscanf(linha + pos, " %c", &item) == 1) {
                t_node *no = buscar(arvore.root, item);
                if (no == NULL) printf("invalid\n");
                else printf("%d\n", height(no));
            }
        } else if (strcmp(comando, "print") == 0) {
            print(arvore.root, 0);
        }
    }
    destroy(arvore.root);
    return 0;
}
