
#include "arvore.h"  

NoArvore* criarNo (char valordigitado){
    NoArvore *no = (NoArvore*) malloc (sizeof(*no));
    if (no == NULL){
        printf ("Erro ao alocar\n");
        exit (1);
    }
    else{
        no->valor = valordigitado;
        no->esq = NULL;
        no->dir = NULL;
        return no; 
    }
}

void descricaoopcao(){
    printf("\n----------------------------------------\nNotacao Infixa\nO que e:\n E o formato tradicional que usamos no dia a dia escolar, onde o operador fica entre os operandos (X op Y)\nExemplo: A + B ou (A + B) * C\n\n----------------------------------------\nNotacao Pos-fixa (Notacao Polonesa Reversa)\nO que e: \nE o formato onde o operador vem depois dos operandos (X Y op).\nExemplo: A expressao A + B vira AB +; a expressao (A + B) * C vira AB + C *.\nCaracteristica: Nao precisa de parenteses e e muito mais facil e rapida para um computador calcular usando uma estrutura de dados do tipo pilha (stack), pois a ordem das operacoes e exatamente a sequencia de leitura da esquerda para a direita.\n\n");
    return;
}


int calcular (NoArvore *raiz, int *erro){
    if (raiz == NULL){
        return 0;
    }
    if (isdigit ((unsigned char) raiz->valor)){
        return raiz->valor - '0';
    }

    int esq = calcular (raiz->esq, erro);
    int dir = calcular (raiz->dir, erro);

    if (raiz->valor == '+'){
        return esq + dir;
    }
    else if (raiz->valor == '-'){
        return esq - dir;
    }
    else if (raiz->valor == '*'){
        return esq * dir;
    }
    else{
        if (dir == 0){
            *erro = 1;
            return 0;
        }
        return esq / dir;
    }
}

void mostrarInfixa (NoArvore *raiz){
    if (raiz != NULL){
        if (!isdigit ((unsigned char) raiz->valor)){
            printf ("(");
        }
        mostrarInfixa (raiz->esq);
        printf ("%c", raiz->valor);
        mostrarInfixa (raiz->dir);
        if (!isdigit ((unsigned char) raiz->valor)){
            printf (")");
        }
    }
}

void mostrarPrefixa (NoArvore *raiz){
    if (raiz != NULL){
        printf ("%c ", raiz->valor);
        mostrarPrefixa (raiz->esq);
        mostrarPrefixa (raiz->dir);
    }
}

void mostrarPosfixa (NoArvore *raiz){
    if (raiz != NULL){
        mostrarPosfixa (raiz->esq);
        mostrarPosfixa (raiz->dir);
        printf ("%c ", raiz->valor);
    }
}

void liberar (NoArvore *raiz){
    if (raiz != NULL){
        liberar (raiz->esq);
        liberar (raiz->dir);
        free (raiz);
    }
}


