// logica.h
// Aqui ficam as estruturas e as funcoes que controlam as regras do jogo.

#ifndef LOGICA_H
#define LOGICA_H

#define MAX_JOGADORES 5   // maximo de jogadores
#define MIN_JOGADORES 3   // minimo de jogadores
#define TAM_NOME 30       // tamanho maximo do nome

// Guarda os dados de um jogador
typedef struct {
    char nome[TAM_NOME];
    int vivo;             // 1 = ainda esta no jogo, 0 = explodiu
} Jogador;

// Guarda tudo o que o jogo precisa saber
typedef struct {
    Jogador jogadores[MAX_JOGADORES];
    int qtdJogadores;     // quantos jogadores a partida tem
    int vezAtual;         // posicao do jogador da vez no vetor
    int turnosRestantes;  // quantos turnos o jogador da vez ainda joga
    int cartas;           // cartas que restam no baralho
    int bombas;           // bombas que restam no baralho
} Jogo;

// Prepara o jogo para comecar (os nomes ja devem estar preenchidos)
void iniciar_jogo(Jogo *jogo, int qtdJogadores, int cartasIniciais);

// Conta quantos jogadores ainda estao vivos
int contar_vivos(Jogo *jogo);

// Retorna 1 se o jogo acabou (sobrou so um jogador vivo)
int fim_de_jogo(Jogo *jogo);

// Retorna a posicao do vencedor (ou -1 se o jogo nao acabou)
int posicao_vencedor(Jogo *jogo);

// Calcula a chance (em %) de explodir na proxima compra
double chance_explodir(Jogo *jogo);

// Cada funcao abaixo representa uma opcao do menu.
// Retornam 1 se deu certo e 0 se a jogada nao e possivel.
int compra_segura(Jogo *jogo);
int bomba_desarmada(Jogo *jogo);
int bomba_explodiu(Jogo *jogo);
int pular(Jogo *jogo);
int atacar(Jogo *jogo);

#endif
