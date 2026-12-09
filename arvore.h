
#ifndef ARVORE_H
#define ARVORE_H

#include <stdio.h>   
#include <stdlib.h> 
#include <ctype.h>   
#include <string.h>
#include <stdbool.h>
#include <math.h>

typedef struct noArvore {   
    char valor;                               
    struct noArvore *esq;       
    struct noArvore *dir;    
    int numero;
    bool Enum;
} NoArvore;

typedef struct pilha{
    
    NoArvore *topo;
    struct pilha *proximo;
    
}pilha;


typedef struct caracterconta {
    char valor;                               
    int numero;
    bool Enum;
    struct caracterconta *proxCaracter;
} caracterconta;
typedef struct conta {                  
    caracterconta *comeco;
    caracterconta *fim; 
} conta;



void descricaoopcao();

caracterconta* criar_no(char c);
void liberar_lista(caracterconta *inicio);
void iniciarcontaInfiso(conta *containteira);
bool lernumIn(char temp);
void  LercontaInfixo(int i, char *temp, caracterconta *atual, conta *c);
void juntarNums(caracterconta *uni, conta *c);
void Infixo();

NoArvore* montarArvoreInfixa(conta *c);
NoArvore* criarNo (char valor);
int calcular (NoArvore *raiz, int *erro);
void mostrarInfixa (NoArvore *raiz);
void mostrarPrefixa (NoArvore *raiz);
void mostrarPosfixa (NoArvore *raiz);
void liberar (NoArvore *raiz);
NoArvore* expressao(caracterconta **p);   

NoArvore* montarArvore (char *exp);
void Posfixo ();

#endif