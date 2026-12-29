#include <stdlib.h>
#include <stdio.h>
#include "tabuleiro.h"

struct tabuleiro {
    int **casas;
    int linhas;
    int colunas;
};

Tabuleiro *criarTabuleiro(int linhas, int colunas) {

    //verificar se é possivel criar o tabuleiro atraves dos parametros da funcao
    //o jogo só aceita tabuleiro quadrado, então linhas e colunas têm que ser iguais
    if (linhas <= 0 || linhas != colunas) {
        return NULL;
    }

    //mallocar pra um tabuleiro t, um tamanho que comporte ele
    Tabuleiro *t = malloc(sizeof(Tabuleiro));

    if (t == NULL) {
        return NULL;
    }

    //passar linhas e colunas como parametro
    t->linhas = linhas;
    t->colunas = colunas;

    //aloco em casas setas que vão apontar para as linhas correspondentes
    t->casas = malloc(linhas * sizeof(int *));

    //verificar se temos casas nulas por erro de alocação ou espaço na memória pra saber se será necessário liberar
    if (t->casas == NULL) {
        free(t);
        return NULL;
    }

    //comeca a preencher as casas da matriz em linhas e colunas
    for (int i = 0; i < linhas; i++) {
        //t->casas identifica um ponteiro que aponta para as casas dentro de uma struct tabuleiro
        //estamos reservado em cada casa enquanto todas as linhas não tiverem sido preenchidadas um espaço para n colunas
        t->casas[i] = malloc(colunas * sizeof(int));

        //verifica se alocação deu errado, se tiver dado libera a estrutura e por todas as linhas que foram preenchidas antes e
        //em seguida libera a própria struct retornando nulo
        if (t->casas[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(t->casas[j]);
            }
            free(t->casas);
            free(t);
            return NULL;

        }

        for (int k = 0; k < t->colunas; k++) {
            t->casas[i][k] = 0;
        }


    }

    return t;
}

void distribuirPecas(Tabuleiro *t, int qtdPecas, int qtdJogadores) {

    int k = 0;

    for (int i = 0; i < t->linhas; i++) {
        for (int j = 0; j < t->colunas; j++) {
            if (k < qtdPecas * qtdJogadores) {
                t->casas[i][j] = (k / qtdPecas) + 1;
            }
            k++;
        }
    }

}

int existeMeioPerfeito(Tabuleiro *t) {

    if (t->linhas * t->colunas % 2 != 0) {
        return 1;
    }
    return 0;


}

void trocaCasas(Tabuleiro *t, int lin1, int lin2, int col1, int col2) {

    int aux = t->casas[lin1][col1];
    t->casas[lin1][col1] = t->casas[lin2][col2];
    t->casas[lin2][col2] = aux;

}

void posicionaDescartes(Tabuleiro *t, int qtdDescartes) {

    if (t == NULL || qtdDescartes == 0) return;

    int ultimaLinha = t->linhas - 1, ultimaColuna = t->colunas - 1;

    if (existeMeioPerfeito(t) && qtdDescartes == 1) {
        trocaCasas(t, t->linhas / 2, ultimaLinha, t->colunas / 2, ultimaColuna);
    }

    //sem meio perfeito: os vazios estão no fim, então cada canto troca com um deles
    else {

        //o canto de baixo à direita já é o último vazio, faltam três
        trocaCasas(t, 0, ultimaLinha, 0, ultimaColuna - 1);    //cima esquerda
        trocaCasas(t, 0, ultimaLinha, ultimaColuna, ultimaColuna - 2); //cima direita

        int pos = t->linhas * t->colunas - 4;
        trocaCasas(t, ultimaLinha, pos / t->colunas, 0, pos % t->colunas);
    }


}

void embaralha(Tabuleiro *t, int totalPecas) {

    //começa na última peça (totalPecas - 1, porque a contagem começa no 0) e vai descendo
    for (int i = totalPecas - 1; i > 0; i--) {

        //sorteia uma posição de 0 até i. É i + 1 porque o resto da divisão nunca chega no próprio divisor
        int s = rand() % (i + 1);

        //transforma a posição i em linha e coluna
        int linhaI = i / t->colunas;
        int colunaI = i % t->colunas;

        //faz o mesmo com a posição sorteada
        int linhaS = s / t->colunas;
        int colunaS = s % t->colunas;

        //troca as duas peças de lugar, guardando uma delas na auxiliar para não perder o valor
        int aux = t->casas[linhaI][colunaI];
        t->casas[linhaI][colunaI] = t->casas[linhaS][colunaS];
        t->casas[linhaS][colunaS] = aux;

    }

}

void exibeTabuleiro(Tabuleiro *t){

    if (t == NULL) {
        return;
    }

    //                  0    1    2    3    4
    char simbolos[] = {'.', 'O', 'X', '@', '#'};

    //cada volta do i imprime uma linha do tabuleiro
    for (int i = 0; i < t->linhas; i++) {
        for (int j = 0; j < t->colunas; j++) {
            printf("%c ", simbolos[t->casas[i][j]]);
        }
        printf("\n"); //terminou a linha i, pula para a de baixo
    }

}

void destruirTabuleiro(Tabuleiro *t) {

    if (t == NULL) {
        return;
    }

    for (int i = 0; i < t->linhas; i++) {
        free(t->casas[i]);
    }
    free(t->casas);
    free(t);

}
