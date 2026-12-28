#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "tabuleiro.h"

#define MIN_LADO 3
#define MAX_LADO 10

#define MIN_PLAYERS 2
#define MAX_PLAYERS 4

//DISTRIBUIÇÃO DAS PEÇAS
//o tabuleiro não precisa ser quadrado (pode ser 3x4, 4x5...), mas todos os jogadores recebem a mesma quantidade de peças
//peças por jogador = (linhas * colunas) / jogadores
//peças descartadas = (linhas * colunas) % jogadores  -> no máximo (jogadores - 1)
//ex.: 3x3 com 2 jogadores -> 4 peças cada e 1 descartada | 3x4 com 4 jogadores -> 3 peças cada e nenhuma descartada

//ONDE DESCARTAR (regra do professor)
//se o tabuleiro tiver um meio perfeito, descartamos a casa do meio
//se não tiver, descartamos das extremidades (cantos): esquerda cima, direita cima, esquerda baixo, direita baixo
//a casa descartada precisa ser liberada da memória (free)

//JOGADORES
//cada jogador só pode mexer nas pilhas que tenham a sua peça no topo
//a peça guarda o dono como int (1 a 4) e só vira símbolo na hora de mostrar o tabuleiro,
//já que usar cores no console em C exige mais complexidade

//PLAYER 1 = O
//PLAYER 2 = X
//PLAYER 3 = @
//PLAYER 4 = #

int defineQuantidade(int min, int max, const char *pergunta) {

    int quantidade;

    do {
        //a pergunta vem de fora, e a faixa é montada aqui com os próprios min e max,
        //assim o texto nunca fica diferente dos #define
        printf("%s (entre %d e %d): ", pergunta, min, max);
        scanf("%d", &quantidade);

        if (quantidade < min || quantidade > max) {
            printf("Valor invalido! Digite um numero entre %d e %d.\n", min, max);
        }

    } while (quantidade < min || quantidade > max);

    return quantidade;

}

int calcularQuantidadeDePecas(int linhas, int colunas, int jogadores) {

    return linhas * colunas / jogadores;

}
int calcularQuantidadeDeDescartes(int linhas, int colunas, int jogadores) {

    return linhas * colunas % jogadores;

}

int main(void) {

    //lê a configuração do jogo e calcula a distribuição das peças

    srand(time(NULL));

    int linhas = defineQuantidade(MIN_LADO, MAX_LADO, "Quantas linhas vai ter o tabuleiro");
    int colunas = defineQuantidade(MIN_LADO, MAX_LADO, "Quantas colunas vai ter o tabuleiro");
    int jogadores = defineQuantidade(MIN_PLAYERS, MAX_PLAYERS, "Quantas pessoas vao jogar");

    int qtdPecas = calcularQuantidadeDePecas(linhas, colunas, jogadores);
    int qtdDescartadas = calcularQuantidadeDeDescartes(linhas, colunas, jogadores);

    Tabuleiro *tabuleiro = criarTabuleiro(linhas, colunas);

    //se a criação falhou, avisa e encerra: não existe tabuleiro para usar
    if (tabuleiro == NULL) {
        printf("Erro: nao foi possivel criar o tabuleiro.\n");
        return 1;
    }

    //sem meio perfeito e com sobra: tira os 4 cantos e uma peça de cada jogador
    if (!existeMeioPerfeito(tabuleiro) && qtdDescartadas > 0) {
        qtdPecas--;
    }

    //conta os vazios depois do ajuste acima, para o texto bater com o tabuleiro
    int qtdVazias = linhas * colunas - qtdPecas * jogadores;
    const char *plural = qtdVazias == 1 ? "peca" : "pecas";

    printf("Para %d jogadores, %d linhas e %d colunas, teremos %d pecas p/ cada player e descartaremos %d %s\n", jogadores, linhas, colunas, qtdPecas, qtdVazias, plural);

    distribuirPecas(tabuleiro, qtdPecas, jogadores);
    embaralha(tabuleiro, qtdPecas*jogadores);
    posicionaDescartes(tabuleiro, qtdDescartadas);
    exibeTabuleiro(tabuleiro);

    destruirTabuleiro(tabuleiro);

    tabuleiro = NULL;

    return 0;
}