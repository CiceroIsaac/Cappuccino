#include <stdio.h>
#include <stdlib.h>

#define MIN_LADO 3
#define MAX_LADO 10

#define MIN_PLAYERS 2
#define MAX_PLAYERS 4

//caso tenhamos um número par de jogadores, para o tabuleiro mínimo teríamos que descartar a peça do meio
//afim de manter condições iguais para os players, caso tenhamos uma quantidade ímpar usamos o tabuleiro completo

//tamanho não precisa ser exato 3x3 ou 4x4, podemos ter um 3x4 mas sempre precisamos distribuir as peças igualmente pra todos os jogadores
//excluir sempre que não for necessário as peças do meio o extremidade da diagonal direita cima, direita baixo, esquerda cima, esquerda baixo

//cada player só pode mexer nas suas respectivas peças, seria interessante se eu validasse cada peça como um char
//já que o c inviabiliza o uso de cores sem determinada complexidade

//PLAYER 1 = W
//PLAYER 2 = O
//PLAYER 3 = X
//PLAYER 4 = H

int defineQuantidade(int min, int max, const char *pergunta) {

    int quantidade;

    do {
        printf("%s", pergunta);
        scanf("%d", &quantidade);

    } while (quantidade < min || quantidade > max);

    return quantidade;

}

int calculaQuantidadeDePecas(int qtdJogadores, int qtdColunas, int qtdLinhas) {

    int quantidadePecasPorJogador, tabuleiroTamanho;

    tabuleiroTamanho = qtdLinhas * qtdColunas;

    if () {

    }


    return quantidadePecasPorJogador;
}

int main(void) {

    //primeiro vamos precisar de uma função que defina o tamanho do nosso tabuleiro

    int qtdLinhas = defineQuantidade(MIN_LADO, MAX_LADO, "Quantidade de linhas: ");
    int qtdColunas = defineQuantidade(MIN_LADO, MAX_LADO, "Quantidade de colunas: ");
    int qtdJogadores = defineQuantidade(MIN_PLAYERS, MAX_PLAYERS, "Quantidade de jogadores: ");


    return 0;
}