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
    int jogadaValida;     // 0 se a jogada nao era possivel
} Jogo;

// as funcoes recebem o jogo e devolvem o jogo atualizado
Jogo iniciar_jogo(Jogo jogo, int qtdJogadores, int cartasIniciais);

int contar_vivos(Jogo jogo);
int fim_de_jogo(Jogo jogo);
int posicao_vencedor(Jogo jogo);
double chance_explodir(Jogo jogo);

Jogo compra_segura(Jogo jogo);
Jogo bomba_desarmada(Jogo jogo);
Jogo bomba_explodiu(Jogo jogo);
Jogo pular(Jogo jogo);
Jogo atacar(Jogo jogo);

#endif
