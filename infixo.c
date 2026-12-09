#include "arvore.h"

/* =====================================================
   PARTE 1: LER A CONTA E GUARDAR NUMA LISTA
   "12 + 3"  ->  [1] -> [2] -> [+] -> [3]
   ===================================================== */

/* diz se o caractere é um dígito (0 a 9) */
bool lernumIn(char temp) {
    return isdigit((unsigned char)temp);
}

/* cria um nó da lista para um caractere */
caracterconta* criar_no(char c) {
    caracterconta *novo = (caracterconta *)malloc(sizeof(caracterconta));
    if (novo == NULL) {
        printf("Erro de Alocacao de memoria\n");
        return NULL;
    }
    novo->valor = c;
    novo->Enum = lernumIn(c);                    // true se for dígito
    novo->numero = novo->Enum ? c - '0' : 0;     // '7' vira o número 7
    novo->proxCaracter = NULL;
    return novo;
}

/* apaga a lista inteira */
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

/* percorre o texto e coloca na lista só dígitos e símbolos válidos
   (espaços e outros caracteres são ignorados) */
void LercontaInfixo(int i, char *temp, caracterconta *atual, conta *c) {
    if (temp[i] == '\0') return;

    if (lernumIn(temp[i]) || strchr("+-*/()[]{}", temp[i])) {
        caracterconta *novo = criar_no(temp[i]);
        if (novo == NULL) return;

        if (c->comeco == NULL) c->comeco = novo;     // primeiro da lista
        else atual->proxCaracter = novo;             // liga no anterior

        c->fim = novo;
        atual = novo;
    }
    LercontaInfixo(i + 1, temp, atual, c);
}

/* junta dígitos vizinhos: [1] -> [2]  vira  [12] */
void juntarNums(caracterconta *uni, conta *c) {
    if (uni == NULL) return;
    caracterconta *prox = uni->proxCaracter;

    if (uni->Enum && prox != NULL && prox->Enum) {
        uni->numero = uni->numero * 10 + prox->numero;
        uni->proxCaracter = prox->proxCaracter;      // pula o nó absorvido
        if (c->fim == prox) c->fim = uni;
        free(prox);
        juntarNums(uni, c);                          // vê se tem mais dígitos
    } else {
        juntarNums(prox, c);
    }
}

/* =====================================================
   PARTE 2: MONTAR A ARVORE
   Cada função cuida de um nível de prioridade:
     expressao -> + e -
     termo     -> * e /
     fator     -> número ou ( ... )
   ===================================================== */

/* cria um nó da árvore (número ou operador) */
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

NoArvore* expressao(caracterconta **p);      // aviso: ela é definida mais abaixo

/* NIVEL MAIS FORTE: um número, ou algo dentro de ( ) [ ] { } */
NoArvore* fator(caracterconta **p) {
    caracterconta *t = *p;
    if (t == NULL) return NULL;                      // faltou um valor

    if (t->Enum) {                                   // é número
        *p = t->proxCaracter;
        return novoNo(true, t->numero, 0, NULL, NULL);
    }

    if (strchr("([{", t->valor)) {                   // abriu parêntese
        char fecha = t->valor == '(' ? ')' : t->valor == '[' ? ']' : '}';
        *p = t->proxCaracter;
        NoArvore *dentro = expressao(p);             // resolve o que está dentro
        if (*p == NULL || (*p)->valor != fecha) {    // não fechou, ou fechou errado
            liberar(dentro);
            return NULL;
        }
        *p = (*p)->proxCaracter;                     // pula o fechamento
        return dentro;
    }

    return NULL;                                     // símbolo no lugar errado
}

/* NIVEL DO MEIO: * e / */
NoArvore* termo(caracterconta **p) {
    NoArvore *esq = fator(p);
    while (esq && *p && ((*p)->valor == '*' || (*p)->valor == '/')) {
        char op = (*p)->valor;
        *p = (*p)->proxCaracter;                     // pula o operador
        NoArvore *dir = fator(p);
        if (!dir) { liberar(esq); return NULL; }
        esq = novoNo(false, 0, op, esq, dir);        // o que já tinha vira filho esquerdo
    }
    return esq;
}

/* NIVEL MAIS FRACO: + e - */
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

/* começa a montagem; devolve NULL se a conta for inválida */
NoArvore* montarArvoreInfixa(conta *c) {
    caracterconta *p = c->comeco;
    NoArvore *raiz = expressao(&p);
    if (p != NULL) {                                 // sobrou coisa, ex.: "(2+3))"
        liberar(raiz);
        return NULL;
    }
    return raiz;
}

/* =====================================================
   PARTE 3: CALCULAR A ARVORE
   número -> devolve ele mesmo
   operador -> calcula esquerda e direita e aplica a conta
   ===================================================== */
float calcularArvore(NoArvore *raiz, bool *erro) {
    if (raiz->Enum) return raiz->numero;

    float a = calcularArvore(raiz->esq, erro);
    float b = calcularArvore(raiz->dir, erro);
    if (*erro) return 0;

    if (raiz->valor == '+') return a + b;
    if (raiz->valor == '-') return a - b;
    if (raiz->valor == '*') return a * b;

    if (b == 0) {                                    // divisão por zero
        *erro = true;
        return 0;
    }
    return a / b;
}

/* =====================================================
   FUNCAO PRINCIPAL: junta tudo
   ===================================================== */
void Infixo() {
    char temp[100] = "";
    conta c;
    iniciarcontaInfiso(&c);

    if (scanf(" %99[^\n]", temp) == 1) {
        LercontaInfixo(0, temp, c.comeco, &c);       // 1. texto -> lista
        juntarNums(c.comeco, &c);                    // 2. [1][2] -> [12]
    }

    NoArvore *raiz = montarArvoreInfixa(&c);         // 3. lista -> árvore

    if (raiz == NULL) {
        printf("Expressao invalida.\n");
    } else {
        bool erro = false;
        float resultado = calcularArvore(raiz, &erro);   // 4. árvore -> resultado
        if (erro) printf("Erro: divisao por zero.\n");
        else      printf("Resultado: %.2f\n", resultado);
        liberar(raiz);
    }

    liberar_lista(c.comeco);
}