#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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

typedef struct {

    int **casas;
    int linhas;
    int colunas;

} Tabuleiro;

//MISSÃO 2: escrever aqui a criarTabuleiro e a destruirTabuleiro

Tabuleiro *criarTabuleiro(int linhas, int colunas) {

    //verificar se é possivel criar o tabuleiro atraves dos parametros da funcao
    if (linhas <= 0 || colunas <= 0) {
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

void posicionaDescartes(Tabuleiro *t, int totalPecas, int jogadores) {

    if (t == NULL || totalPecas % jogadores == 0) return;

    if (existeMeioPerfeito(t) && totalPecas % jogadores == 1) {

        int midLine = t->linhas / 2, midCol = t->colunas / 2, aux = 0;

        for (int i = 0; i < t->linhas; i++) {
            for (int j = 0; j < t->colunas; j++) {
                if (i == midLine && j == midCol) {
                    aux = t->casas[i][j];
                }
            }
        }

        t->casas[midLine][midCol] = t->casas[t->linhas - 1][t->colunas - 1];
        t->casas[t->linhas - 1][t->colunas - 1] = aux;

    }
    //Nao existe meio perfeito implica que ou linha é par, ou coluna é par, ou os dois, nesse caso removo os cantos
    else {

        int k = 0;

        for (int i = 0; i < t->linhas; i++) {
            if (i == 0 || i == t->linhas - 1) {
                int j = 0;
                if (i != 0) {
                    j = t->colunas - 1;
                }
                t->casas[i][j] = 0;
                j++;
                while (j < t->colunas - 1) {
                    if (k < (totalPecas - 1) * jogadores) {
                        t->casas[i][j] = k / (totalPecas - 1) + 1;
                    }
                    k++; j ++;
                }
            }
            else {
                for (int j = 0; j < t->colunas; j++) {
                    if (k < (totalPecas - 1) * jogadores) {
                        t->casas[i][j] = k / (totalPecas - 1) + 1;
                    }
                    k++;
                }
            }
        }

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

    const char *plural = qtdDescartadas == 1 ? "peca" : "pecas";

    printf("Para %d jogadores, %d linhas e %d colunas, teremos %d pecas p/ cada player e descartaremos %d %s\n", jogadores, linhas, colunas , qtdPecas, qtdDescartadas, plural);

    Tabuleiro *tabuleiro = criarTabuleiro(linhas, colunas);

    //se a criação falhou, avisa e encerra: não existe tabuleiro para usar
    if (tabuleiro == NULL) {
        printf("Erro: nao foi possivel criar o tabuleiro.\n");
        return 1;
    }
    distribuirPecas(tabuleiro, qtdPecas, jogadores);
    posicionaDescartes(tabuleiro, qtdPecas, jogadores);
    embaralha(tabuleiro, qtdPecas*jogadores);
    exibeTabuleiro(tabuleiro);

    destruirTabuleiro(tabuleiro);

    tabuleiro = NULL;

    return 0;
}