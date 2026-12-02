// logica.h
// Regras do jogo

#ifndef LOGICA_H
#define LOGICA_H

#define MAX_JOGADORES 5
#define MIN_JOGADORES 3
#define TAM_NOME 30

typedef struct {
    char nome[TAM_NOME];
    int vivo;             // 1 = vivo, 0 = explodiu
} Jogador;

typedef struct {
    Jogador jogadores[MAX_JOGADORES];
    int qtdJogadores;
    int vezAtual;         // posicao do jogador da vez
    int turnosRestantes;  // sobe para 2 quando alguem ataca
    int cartas;
    int bombas;
} Jogo;

// variavel global: guarda o jogo inteiro e todas as funcoes usam a mesma.
// o extern avisa que ela foi criada em outro arquivo (no logica.c)
extern Jogo jogo;

void iniciar_jogo(int qtdJogadores, int cartasIniciais);

int contar_vivos();
int fim_de_jogo();
int posicao_vencedor();
double chance_explodir();

// retornam 1 se a jogada foi feita e 0 se ela era impossivel
int compra_segura();
int bomba_desarmada();
int bomba_explodiu();
int pular();
int atacar();

#endif
