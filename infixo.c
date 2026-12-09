#include "arvore.h"


bool lernumIn(char temp) {
    return isdigit((unsigned char)temp);
}

NoArvore* novoNo(bool Enum, int numero, char op, NoArvore *esq, NoArvore *dir) {
    NoArvore *temp = (NoArvore *)malloc(sizeof(NoArvore));
    if (temp == NULL) return NULL;
    NoArvore *no=temp;
    no->Enum = Enum;
    no->valor=op;
    no->numero = numero;
    no->esq = esq;
    no->dir = dir;
    return no;
}

NoArvore* montarArvoreInfixa(conta *c) {
    caracterconta *p = c->comeco;
    if (p == NULL || p->Enum==false) return NULL; 

    NoArvore *raiz = novoNo(true, p->numero, 0, NULL, NULL);
    p = p->proxCaracter;

    // enquanto vier "+ número": o que já tem vira filho esquerdo
    while (p != NULL && p->valor == '+' && p->proxCaracter != NULL && p->proxCaracter->Enum) {
        NoArvore *dir = novoNo(true, p->proxCaracter->numero, 0, NULL, NULL);
        raiz = novoNo(false, 0, '+', raiz, dir);
        p = p->proxCaracter->proxCaracter;
    }

    if (p != NULL) { 
        liberar(raiz);
        return NULL;
    }
    return raiz;
}

caracterconta* criar_no(char c) {
    caracterconta *novo = (caracterconta *)malloc(sizeof(caracterconta));
    if (novo == NULL) {
        printf("Erro de Alocacao de memoria\n");
        return NULL;
    }
    novo->valor = c;
    novo->Enum = lernumIn(c);
    if (novo->Enum) {
        novo->numero = c - '0';
    } else {
        novo->numero = 0;
    }
    novo->proxCaracter = NULL;
    return novo;
}

void liberar_lista(caracterconta *inicio) {
    caracterconta *atual = inicio;
    while (atual != NULL) {
        caracterconta *proximo = atual->proxCaracter;
        free(atual);
        atual = proximo;
    }
}

void iniciarcontaInfiso(conta *containteira) {
    containteira->comeco = NULL;
    containteira->fim = NULL;
}

void LercontaInfixo(int i, char *temp, caracterconta *atual, conta *c) {
    if (temp[i] == '\0') {
        return;
    }

    if (temp[i] == ' ') {
        LercontaInfixo(i + 1, temp, atual, c);
        return;
    }

    if (lernumIn(temp[i]) ||
        temp[i] == '/' || temp[i] == '*' || temp[i] == '-' || temp[i] == '+' ||
        temp[i] == '(' || temp[i] == ')' || temp[i] == '{' || temp[i] == '}' ||
        temp[i] == '[' || temp[i] == ']') {

        caracterconta *novo = criar_no(temp[i]);
        if (novo == NULL) {
            return;
        }

        if (c->comeco == NULL) {
            c->comeco = novo;
            c->fim = novo;
        } else {
            atual->proxCaracter = novo;
            c->fim = novo;
        }

        LercontaInfixo(i + 1, temp, novo, c);
        return;
    }
    LercontaInfixo(i + 1, temp, atual, c);
}


void juntarNums(caracterconta *uni, conta *c) {
    if (uni == NULL) return;
    caracterconta *prox = uni->proxCaracter;
    if (uni->Enum && prox != NULL && prox->Enum) 
    {
        uni->numero = uni->numero * 10 + prox->numero;
        uni->proxCaracter = prox->proxCaracter;
        if (c->fim == prox) c->fim = uni;
        free(prox);
        juntarNums(uni, c);
        return;
    }
    juntarNums(prox, c);
    return;
}

  
 
void Infixo() {
    char *temp = (char *) malloc(100 * sizeof(char));
    if (temp == NULL) {
        printf("Erro ao alocar memoria para a expressao.\n");
        return;
    }
    conta c;

    iniciarcontaInfiso(&c);

    if (scanf(" %99[^\n]", temp) == 1) {
        LercontaInfixo(0, temp, c.comeco, &c);
        juntarNums(c.comeco, &c);
    }

    NoArvore *raiz = montarArvoreInfixa(&c);
    

    liberar_lista(c.comeco);
    free(temp);
    //verificar depois se a vazamento de memoria
}