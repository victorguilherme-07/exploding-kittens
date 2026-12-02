// logica.h
// Estruturas e funcoes que controlam as regras do jogo.

// Estas duas linhas (e o #endif no final) evitam que o arquivo
// seja incluido duas vezes.
#ifndef LOGICA_H
#define LOGICA_H

#define MAX_JOGADORES 5   // maximo de jogadores
#define MIN_JOGADORES 3   // minimo de jogadores
#define TAM_NOME 30       // tamanho maximo do nome

// Dados de um jogador
typedef struct {
    char nome[TAM_NOME];
    int vivo;             // 1 = ainda esta no jogo, 0 = explodiu
} Jogador;

// Dados de toda a partida
typedef struct {
    Jogador jogadores[MAX_JOGADORES];
    int qtdJogadores;     // quantos jogadores a partida tem
    int vezAtual;         // posicao do jogador da vez no vetor
    int turnosRestantes;  // quantos turnos o jogador da vez ainda joga
    int cartas;           // cartas que restam no baralho
    int bombas;           // bombas que restam no baralho
    int jogadaValida;     // 1 = a ultima jogada foi aplicada, 0 = era impossivel
} Jogo;

// As funcoes que mudam o jogo recebem o jogo, alteram e devolvem o jogo
// atualizado. Por isso, na main, usamos: jogo = nome_da_funcao(jogo);

Jogo iniciar_jogo(Jogo jogo, int qtdJogadores, int cartasIniciais);

// Funcoes que so consultam o jogo (nao alteram nada)
int contar_vivos(Jogo jogo);
int fim_de_jogo(Jogo jogo);          // retorna 1 se sobrou so um jogador
int posicao_vencedor(Jogo jogo);     // retorna a posicao do vencedor ou -1
double chance_explodir(Jogo jogo);   // retorna a chance em porcentagem

// Uma funcao para cada opcao do menu
Jogo compra_segura(Jogo jogo);
Jogo bomba_desarmada(Jogo jogo);
Jogo bomba_explodiu(Jogo jogo);
Jogo pular(Jogo jogo);
Jogo atacar(Jogo jogo);

#endif
