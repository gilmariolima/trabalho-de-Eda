#include <stdio.h>
#include <stdlib.h>

#define TAM 10

typedef struct No {
    int valor;
    struct No *prox;
} No;

No *tabela[TAM];

void hashIniciar() {
    int i;

    for (i = 0; i < TAM; i++) {
        tabela[i] = NULL;
    }
}

int hash(int valor) {
    return valor % TAM;
}

int hashBuscar(int valor) {
    int indice = hash(valor);
    No *atual = tabela[indice];

    while (atual != NULL) {
        if (atual->valor == valor) {
            return 1;
        }

        atual = atual->prox;
    }

    return 0;
}

void hashInserir(int valor) {
    int indice;
    No *novo;
    No *atual;

    if (hashBuscar(valor)) {
        printf("%d ja existe na tabela!\n", valor);
        return;
    }

    indice = hash(valor);

    novo = (No *) malloc(sizeof(No));

    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }

    novo->valor = valor;
    novo->prox = NULL;

    if (tabela[indice] == NULL) {
        tabela[indice] = novo;
    } else {
        atual = tabela[indice];

        while (atual->prox != NULL) {
            atual = atual->prox;
        }

        atual->prox = novo;
    }
}

void hashImprimir() {
    int i;
    No *atual;

    for (i = 0; i < TAM; i++) {
        printf("[%d] -> ", i);

        atual = tabela[i];

        if (atual == NULL) {
            printf("NULL");
        } else {
            while (atual != NULL) {
                printf("%d", atual->valor);

                if (atual->prox != NULL) {
                    printf(" -> ");
                }

                atual = atual->prox;
            }

            printf(" -> NULL");
        }

        printf("\n");
    }
}

void liberarTabela() {
    int i;
    No *atual;
    No *temp;

    for (i = 0; i < TAM; i++) {
        atual = tabela[i];

        while (atual != NULL) {
            temp = atual;
            atual = atual->prox;
            free(temp);
        }

        tabela[i] = NULL;
    }
}

int main() {
    int buscarChave = 58;

    hashIniciar();

    hashInserir(10);
    hashInserir(20);
    hashInserir(15);
    hashInserir(25);
    hashInserir(35);
    hashInserir(13);
    hashInserir(17);
    hashInserir(58);
    hashInserir(24);

    hashImprimir();

    if (hashBuscar(buscarChave)) {
        printf("\n%d encontrado!\n", buscarChave);
    } else {
        printf("\n%d nao encontrado!\n", buscarChave);
    }

    printf("Mod %d\n", TAM);

    liberarTabela();

    return 0;
}
