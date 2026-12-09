#include "arvore.h"

bool lernumIn(char temp) {
    return isdigit((unsigned char)temp);
}

caracterconta* criar_no(char c) {
    caracterconta *novo = (caracterconta *)malloc(sizeof(caracterconta));
    if (novo == NULL) {
        printf("Erro de Alocacao de memoria\n");
        return NULL;
    }
    novo->valor = c;
    novo->Enum = lernumIn(c);
    novo->numero = novo->Enum ? c - '0' : 0;
    novo->proxCaracter = NULL;
    return novo;
}

void liberar_lista(caracterconta *inicio) {
    while (inicio != NULL) {
        caracterconta *proximo = inicio->proxCaracter;
        free(inicio);
        inicio = proximo;
    }
}

void iniciarcontaInfiso(conta *containteira) {
    containteira->comeco = NULL;
    containteira->fim = NULL;
}

void LercontaInfixo(int i, char *temp, caracterconta *atual, conta *c) {
    if (temp[i] == '\0') return;

    if (lernumIn(temp[i]) || strchr("+-*/()[]{}", temp[i])) {
        caracterconta *novo = criar_no(temp[i]);
        if (novo == NULL) return;

        if (c->comeco == NULL) c->comeco = novo;
        else atual->proxCaracter = novo;

        c->fim = novo;
        atual = novo;
    }
    LercontaInfixo(i + 1, temp, atual, c);
}

void juntarNums(caracterconta *uni, conta *c) {
    if (uni == NULL) return;
    caracterconta *prox = uni->proxCaracter;

    if (uni->Enum && prox != NULL && prox->Enum) {
        uni->numero = uni->numero * 10 + prox->numero;
        uni->proxCaracter = prox->proxCaracter;
        if (c->fim == prox) c->fim = uni;
        free(prox);
        juntarNums(uni, c);                  
    } else {
        juntarNums(prox, c);
    }
}

NoArvore* novoNo(bool Enum, int numero, char op, NoArvore *esq, NoArvore *dir) {
    NoArvore *no = (NoArvore *)malloc(sizeof(NoArvore));
    if (no == NULL) return NULL;
    no->Enum = Enum;
    no->valor = op;
    no->numero = numero;
    no->esq = esq;
    no->dir = dir;
    return no;
}

NoArvore* expressao(caracterconta **p);   

NoArvore* fator(caracterconta **p) {
    caracterconta *t = *p;
    if (t == NULL) return NULL;               

    if (t->Enum) {                          
        *p = t->proxCaracter;
        return novoNo(true, t->numero, 0, NULL, NULL);
    }

    if (strchr("([{", t->valor)) {                   
        char fecha = t->valor == '(' ? ')' : t->valor == '[' ? ']' : '}';
        *p = t->proxCaracter;
        NoArvore *dentro = expressao(p);          
        if (*p == NULL || (*p)->valor != fecha) {    
            liberar(dentro);
            return NULL;
        }
        *p = (*p)->proxCaracter;                
        return dentro;
    }

    return NULL;                              
}

NoArvore* termo(caracterconta **p) {
    NoArvore *esq = fator(p);
    while (esq && *p && ((*p)->valor == '*' || (*p)->valor == '/')) {
        char op = (*p)->valor;
        *p = (*p)->proxCaracter; 
        NoArvore *dir = fator(p);
        if (!dir) { liberar(esq); return NULL; }
        esq = novoNo(false, 0, op, esq, dir);
    }
    return esq;
}

NoArvore* expressao(caracterconta **p) {
    NoArvore *esq = termo(p);
    while (esq && *p && ((*p)->valor == '+' || (*p)->valor == '-')) {
        char op = (*p)->valor;
        *p = (*p)->proxCaracter;
        NoArvore *dir = termo(p);
        if (!dir) { liberar(esq); return NULL; }
        esq = novoNo(false, 0, op, esq, dir);
    }
    return esq;
}

NoArvore* montarArvoreInfixa(conta *c) {
    caracterconta *p = c->comeco;
    NoArvore *raiz = expressao(&p);
    if (p != NULL) {                                
        liberar(raiz);
        return NULL;
    }
    return raiz;
}

float calcularArvore(NoArvore *raiz, bool *erro) {
    if (raiz->Enum) return raiz->numero;

    float a = calcularArvore(raiz->esq, erro);
    float b = calcularArvore(raiz->dir, erro);
    if (*erro) return 0;

    if (raiz->valor == '+') return a + b;
    if (raiz->valor == '-') return a - b;
    if (raiz->valor == '*') return a * b;

    if (b == 0) {
        *erro = true;
        return 0;
    }
    return a / b;
}

void Infixo() {
    char temp[100] = "";
    conta c;
    iniciarcontaInfiso(&c);

    if (scanf(" %99[^\n]", temp) == 1) {
        LercontaInfixo(0, temp, c.comeco, &c);
        juntarNums(c.comeco, &c);
    }

    NoArvore *raiz = montarArvoreInfixa(&c);

    if (raiz == NULL) {
        printf("Expressao invalida.\n");
    } else {
        bool erro = false;
        float resultado = calcularArvore(raiz, &erro);
        if (erro) printf("Erro: divisao por zero.\n");
        else      printf("Resultado: %.2f\n", resultado);
        liberar(raiz);
    }

    liberar_lista(c.comeco);
}