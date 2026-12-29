#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <limits.h>
#include "tabuleiro.h"

//o lado não tem máximo; menor que 3 não dá jogo e não sobra espaço para trocar os cantos
#define MIN_LADO 3

#define MIN_PLAYERS 2
#define MAX_PLAYERS 4

//DISTRIBUIÇÃO DAS PEÇAS
//o tabuleiro é sempre quadrado (3x3, 4x4, 5x5... sem tamanho máximo), e todos os jogadores recebem a mesma quantidade de peças
//peças por jogador = (lado * lado) / jogadores
//sobra = (lado * lado) % jogadores  -> num tabuleiro quadrado, a sobra é sempre 0 ou 1
//ex.: 3x3 com 2 jogadores -> 4 peças cada e o meio vazio | 4x4 com 4 jogadores -> 4 peças cada e nenhum vazio

//ONDE DESCARTAR (regra do professor)
//lado ímpar: existe um meio perfeito, então descartamos a casa do meio
//lado par: não existe meio, então descartamos os 4 cantos e cada jogador fica com uma peça a menos
//ex.: 4x4 com 3 jogadores -> 4 peças cada e os 4 cantos vazios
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

//igual à defineQuantidade, mas só com mínimo
int defineLado(int min) {

    int lado;

    do {
        printf("Qual vai ser o lado do tabuleiro (no minimo %d): ", min);
        scanf("%d", &lado);

        if (lado < min) {
            printf("Valor invalido! Digite um numero a partir de %d.\n", min);
        }
        //INT_MAX é o maior número que cabe num int: acima disso, a conta lado * lado daria errado
        else if (lado > INT_MAX / lado) {
            printf("Esse tabuleiro e grande demais para o computador, tente um menor.\n");
            lado = 0; //volta para a pergunta
        }

    } while (lado < min);

    return lado;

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

    //o tabuleiro é quadrado: um número só serve para as linhas e para as colunas
    int lado = defineLado(MIN_LADO);
    int jogadores = defineQuantidade(MIN_PLAYERS, MAX_PLAYERS, "Quantas pessoas vao jogar");

    int qtdPecas = calcularQuantidadeDePecas(lado, lado, jogadores);
    int qtdDescartadas = calcularQuantidadeDeDescartes(lado, lado, jogadores);

    Tabuleiro *tabuleiro = criarTabuleiro(lado, lado);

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
    int qtdVazias = lado * lado - qtdPecas * jogadores;
    const char *plural = qtdVazias == 1 ? "peca" : "pecas";

    printf("Para %d jogadores, num tabuleiro %dx%d, teremos %d pecas p/ cada player e descartaremos %d %s\n", jogadores, lado, lado, qtdPecas, qtdVazias, plural);

    distribuirPecas(tabuleiro, qtdPecas, jogadores);
    embaralha(tabuleiro, qtdPecas*jogadores);
    posicionaDescartes(tabuleiro, qtdDescartadas);
    exibeTabuleiro(tabuleiro);

    destruirTabuleiro(tabuleiro);

    tabuleiro = NULL;

    return 0;
}