#include <stdio.h>
#include <stdlib.h>

typedef struct No {
 	int chave;         
    struct No *esq;    
    struct No *dir;     
} No;

No *criarArvore(void) {
    return NULL;           
}


No *criarNo(int chave) {
    No *novo = (No *) malloc(sizeof(No));
    if (novo == NULL) {                      
        fprintf(stderr, "Erro: memoria insuficiente\n");
        exit(EXIT_FAILURE);
    }
    novo->chave = chave;
    novo->esq = NULL;                        
    novo->dir = NULL;
    return novo;
}

No *inserir(No *raiz, int chave) {
    if (raiz == NULL)                        
        return criarNo(chave);
    if (chave < raiz->chave)
        raiz->esq = inserir(raiz->esq, chave);
    else if (chave > raiz->chave)
        raiz->dir = inserir(raiz->dir, chave);
   
    return raiz;
}

No *minimo(No *raiz) {                
    while (raiz != NULL && raiz->esq != NULL)
        raiz = raiz->esq;
    return raiz;
}

No *remover(No *raiz, int chave) {
    if (raiz == NULL) return NULL;           

    if (chave < raiz->chave) {
        raiz->esq = remover(raiz->esq, chave);
    } else if (chave > raiz->chave) {
        raiz->dir = remover(raiz->dir, chave);
    } else {
        //nó folha
        if (raiz->esq == NULL && raiz->dir == NULL) {
            free(raiz);
            return NULL;
        }
        //nó com um filho
        if (raiz->esq == NULL || raiz->dir == NULL) {
            No *filho = (raiz->esq != NULL) ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }
        //nó com dois filhos
        No *sucessor = minimo(raiz->dir);
        raiz->chave = sucessor->chave;
        raiz->dir = remover(raiz->dir, sucessor->chave);
    }
    return raiz;
}

void destruir(No *raiz) {
    if (raiz == NULL) return;
    destruir(raiz->esq);   
    destruir(raiz->dir);   
    free(raiz);            
}
    
void preOrdem(No *raiz) {
    if (raiz == NULL) return;
    printf("%d ", raiz->chave);  
    preOrdem(raiz->esq);         
    preOrdem(raiz->dir);         
}

void emOrdem(No *raiz) {
    if (raiz == NULL) return;
    emOrdem(raiz->esq);          
    printf("%d ", raiz->chave);  
    emOrdem(raiz->dir);          
}

void posOrdem(No *raiz) {
    if (raiz == NULL) return;
    posOrdem(raiz->esq);         
    posOrdem(raiz->dir);         
    printf("%d ", raiz->chave);  
}

int altura(No *raiz) {           
    if (raiz == NULL) return -1;
    int he = altura(raiz->esq);
    int hd = altura(raiz->dir);
    return (he > hd ? he : hd) + 1;
}

No *buscar(No *raiz, int chave) {
    while (raiz != NULL && raiz->chave != chave) {
        if (chave < raiz->chave)
            raiz = raiz->esq;    
        else
            raiz = raiz->dir;    
    }
    return raiz;                 
}

int main(void) {
    No *raiz = criarArvore();
    int valores[] = {50, 30, 70, 20, 40, 60, 80}, i;
    for (i = 0; i < 7; i++){
        raiz = inserir(raiz, valores[i]);
	}
	
    printf("Pre-ordem: "); preOrdem(raiz); printf("\n");
    printf("Em-ordem:  "); emOrdem(raiz);  printf("\n");
    printf("Pos-ordem: "); posOrdem(raiz); printf("\n");
    printf("Altura: %d\n", altura(raiz));
    printf("Busca 60: %s\n", buscar(raiz, 60) ? "encontrado" : "nao encontrado");

    raiz = remover(raiz, 20);  
    raiz = remover(raiz, 30);  
    raiz = remover(raiz, 50);  
    printf("Apos remocoes (em-ordem): "); emOrdem(raiz); printf("\n");

    destruir(raiz);
    raiz = NULL;
    return 0;
}


