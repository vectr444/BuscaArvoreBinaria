#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int valor;
    struct No *esq;
    struct No *dir;
} No;

No *criar_no(int valor) {
    No *novo = (No *)malloc(sizeof(No));
    if (novo == NULL) {
        fprintf(stderr, "Erro: memoria insuficiente.\n");
        exit(EXIT_FAILURE);
    }
    novo->valor = valor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

No *inserir(No *raiz, int valor) {
    if (raiz == NULL) {
        return criar_no(valor);
    }
    if (valor < raiz->valor) {
        raiz->esq = inserir(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = inserir(raiz->dir, valor);
    }
    return raiz;
}

No *menor(No *raiz) {
    while (raiz != NULL && raiz->esq != NULL) {
        raiz = raiz->esq;
    }
    return raiz;
}

No *remover(No *raiz, int valor) {
    if (raiz == NULL) {
        return NULL;
    }
    if (valor < raiz->valor) {
        raiz->esq = remover(raiz->esq, valor);
    } else if (valor > raiz->valor) {
        raiz->dir = remover(raiz->dir, valor);
    } else {
        if (raiz->esq == NULL) {
            No *temp = raiz->dir;
            free(raiz);
            return temp;
        }
        if (raiz->dir == NULL) {
            No *temp = raiz->esq;
            free(raiz);
            return temp;
        }
        No *sucessor = menor(raiz->dir);
        raiz->valor = sucessor->valor;
        raiz->dir = remover(raiz->dir, sucessor->valor);
    }
    return raiz;
}

void destruir(No *raiz) {
    if (raiz == NULL) {
        return;
    }
    destruir(raiz->esq);
    destruir(raiz->dir);
    free(raiz);
}

int buscar(No *raiz, int valor) {
    if (raiz == NULL) {
        return 0;
    }
    if (valor == raiz->valor) {
        return 1;
    }
    if (valor < raiz->valor) {
        return buscar(raiz->esq, valor);
    }
    return buscar(raiz->dir, valor);
}

void em_ordem(No *raiz) {
    if (raiz == NULL) {
        return;
    }
    em_ordem(raiz->esq);
    printf("%d ", raiz->valor);
    em_ordem(raiz->dir);
}

void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

int ler_inteiro(const char *mensagem) {
    int valor;
    int lidos;
    printf("%s", mensagem);
    lidos = scanf("%d", &valor);
    if (lidos != 1) {
        limpar_buffer();
        return -2147483648;
    }
    limpar_buffer();
    return valor;
}

void exibir_menu(void) {
    printf("\n--- Arvore Binaria de Busca ---\n");
    printf("1 - Inserir valor\n");
    printf("2 - Remover valor\n");
    printf("3 - Buscar valor\n");
    printf("4 - Exibir arvore (em-ordem)\n");
    printf("5 - Destruir arvore\n");
    printf("0 - Sair\n");
    printf("Opcao: ");
}

int main(void) {
    No *raiz = NULL;
    int opcao;
    int valor;

    do {
        exibir_menu();
        if (scanf("%d", &opcao) != 1) {
            limpar_buffer();
            printf("Opcao invalida.\n");
            continue;
        }
        limpar_buffer();

        switch (opcao) {
        case 1:
            valor = ler_inteiro("Informe o valor a inserir: ");
            if (valor == -2147483648) {
                printf("Entrada invalida.\n");
                break;
            }
            raiz = inserir(raiz, valor);
            printf("Valor %d inserido.\n", valor);
            break;

        case 2:
            valor = ler_inteiro("Informe o valor a remover: ");
            if (valor == -2147483648) {
                printf("Entrada invalida.\n");
                break;
            }
            if (!buscar(raiz, valor)) {
                printf("Valor %d nao encontrado na arvore.\n", valor);
            } else {
                raiz = remover(raiz, valor);
                printf("Valor %d removido.\n", valor);
            }
            break;

        case 3:
            valor = ler_inteiro("Informe o valor a buscar: ");
            if (valor == -2147483648) {
                printf("Entrada invalida.\n");
                break;
            }
            if (buscar(raiz, valor)) {
                printf("Valor %d encontrado na arvore.\n", valor);
            } else {
                printf("Valor %d nao encontrado na arvore.\n", valor);
            }
            break;

        case 4:
            if (raiz == NULL) {
                printf("Arvore vazia.\n");
            } else {
                printf("Valores (em-ordem): ");
                em_ordem(raiz);
                printf("\n");
            }
            break;

        case 5:
            destruir(raiz);
            raiz = NULL;
            printf("Arvore destruida.\n");
            break;

        case 0:
            destruir(raiz);
            printf("Encerrando programa.\n");
            break;

        default:
            printf("Opcao invalida.\n");
            break;
        }
    } while (opcao != 0);

    return 0;
}
