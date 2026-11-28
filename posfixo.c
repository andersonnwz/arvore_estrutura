#include "arvore.h"



NoArvore* montarArvore (char *exp){
    NoArvore *pilha[500];
    int topo = -1;
    int erro = 0;

    for (int i = 0; exp[i] != '\0' && erro == 0; i++){
        char c = exp[i];
        
        if (c == ' ' || c == '\n'){
            continue;
        }
        else if (isdigit ((unsigned char) c)){
            topo++;
            pilha[topo] = criarNo (c);
        }
        else if (c == '+' || c == '-' || c == '*' || c == '/'){
            if (topo < 1){
                erro = 1;
            }
            else{
                NoArvore *op = criarNo (c);
                op->dir = pilha[topo];
                topo--;
                op->esq = pilha[topo];
                pilha[topo] = op;
            }
        }
        else{
            erro = 1;
        }
    }
                                            //libera se der erro
    if (erro == 1 || topo != 0){
        for (int j = 0; j <= topo; j++){
            liberar (pilha[j]);
        }
        return NULL;
    }
    else{                                   
        return pilha[0];                     //deu certo
    }
}

void Posfixo (){
    char exp[500];
    scanf (" %499[^\n]", exp);

    NoArvore *raiz = montarArvore (exp);

    if (raiz == NULL){
        printf ("\nExpressao invalida!\n\n");
    }
    else{
        int erro = 0;
        int resultado = calcular (raiz, &erro);

        printf ("\nInfixa:   ");
        mostrarInfixa (raiz);
        printf ("\nPrefixa:  ");
        mostrarPrefixa (raiz);
        printf ("\nPos-fixa: ");
        mostrarPosfixa (raiz);

        if (erro == 1){
            printf ("\nResultado: Erro (divisao por zero)\n\n");
        }
        else{
            printf ("\nResultado: %d\n\n", resultado);
        }

        liberar (raiz);
    }
}