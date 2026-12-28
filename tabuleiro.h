//Semelhante à uma interface que pode ser implementada por classes java
typedef struct tabuleiro Tabuleiro;

Tabuleiro *criarTabuleiro(int, int);              //linhas, colunas
void distribuirPecas(Tabuleiro *, int, int);      //peças por jogador, jogadores
void embaralha(Tabuleiro *, int);                 //total de peças
void posicionaDescartes(Tabuleiro *, int);        //sobra da divisão
int existeMeioPerfeito(Tabuleiro *);              //1 = existe, 0 = não existe
void exibeTabuleiro(Tabuleiro *);
void destruirTabuleiro(Tabuleiro *);