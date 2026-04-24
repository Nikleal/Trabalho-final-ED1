#include <stdio.h>
#include <stdlib.h>

#include "Pilha.h"

/**
 * @brief Estrutura de dados para representar um nó da pilha
 * 
 */
typedef struct no {
    Imagem *imagem;
    struct no *proximo;
} No;

/**
 * @brief Estrutura de dados para representar uma pilha
 * 
 */
struct pilha {
    No *inicio;
    int n;
};

/**
 * @brief Cria uma nova pilha vazia
 * 
 * @return Pilha* Ponteiro para a pilha criada
 */
Pilha *criaPilha() {
    Pilha *p = malloc(sizeof(Pilha));
    p->inicio = NULL;
    p->n = 0;
    return p;
}

/**
 * @brief Libera a memória alocada para uma pilha
 * 
 * @param pilha Ponteiro para a pilha a ser liberada
 */
void liberaPilha(Pilha *pilha) {

    if(pilha == NULL) 
        return;
    No *aux = pilha->inicio;
    
    while(aux != NULL){
        No *prox = aux->proximo;
        
        liberaImagem(aux->imagem); 
        free(aux);
        aux = prox;
    }
    free(pilha);
}

/**
 * @brief Adiciona um elemento na pilha
 * 
 * @param pilha Ponteiro para a pilha
 * @param img Ponteiro para a imagem a ser adicionada
 */
void pushPilha(Pilha *pilha, Imagem *img) {

    No *novo = malloc(sizeof(No));    
    if(novo == NULL){
        printf("Erro de alocacao\n");
        exit(1);
    }

    novo->imagem = img;
    if(novo->imagem == NULL){
        free(novo);
        return;
    }

    novo->proximo = pilha->inicio;
    pilha->inicio = novo;
    pilha->n++;
}

/**
 * @brief Remove o elemento do topo da pilha
 * 
 * @param pilha Ponteiro para a pilha
 */
void popPilha(Pilha *pilha) {

    if(pilhaVazia(pilha)){
        return; 
    }

    No *removido = pilha->inicio;
    pilha->inicio = removido->proximo;

    liberaImagem(removido->imagem);
    free(removido);

    pilha->n--;    
}

/**
 * @brief Retorna o elemento do topo da pilha
 * 
 * @param pilha Ponteiro para a pilha
 * @return Imagem* Ponteiro para a imagem do topo da pilha
 */
Imagem *topPilha(Pilha *pilha){

    if(pilhaVazia(pilha)){
        return NULL;
    }

    return pilha->inicio->imagem;   
}

/**
 * @brief Verifica se a pilha está vazia
 * 
 * @param pilha Ponteiro para a pilha
 * @return true Se a pilha estiver vazia
 * @return false Se a pilha não estiver vazia
 */
bool pilhaVazia(Pilha *pilha) {
    return pilha == NULL || pilha->inicio == NULL;
}

/**
 * @brief Retorna o tamanho da pilha
 * 
 * @param pilha Ponteiro para a pilha
 * @return int Tamanho da pilha
 */
int tamanhoPilha(Pilha *pilha) {
    return pilha->n;
}
