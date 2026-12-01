#ifndef LOGICA_H
#define LOGICA_H

#define MAX_JOGADORES 5
#define MIN_JOGADORES 3
#define MAX_NOME 30

typedef struct {
    char nome[MAX_NOME];
    int vivo;
} Jogador;

typedef struct {
    Jogador jogadores[MAX_JOGADORES];
    int qtdJogadores;
    int atual;              /* indice do jogador da vez */
    int turnosRestantes;    /* 1 = normal, 2+ = efeito do Atacar */
    int cartas;             /* cartas no baralho (incluindo bombas) */
    int bombas;             /* bombas no baralho */
} Jogo;

/* Prepara o jogo. Bombas = jogadores - 1. Os nomes ja devem estar em j->jogadores. */
void iniciar_jogo(Jogo *j, int qtdJogadores, int cartasIniciais);

int  contar_vivos(const Jogo *j);
int  fim_de_jogo(const Jogo *j);
int  indice_vencedor(const Jogo *j);          /* -1 se ainda nao ha vencedor */
double chance_explodir(const Jogo *j);        /* em porcentagem */

/* Eventos do turno. Retornam 1 se foram aplicados, 0 se invalidos. */
int compra_segura(Jogo *j);
int bomba_desarmada(Jogo *j);
int bomba_explodiu(Jogo *j);
int pular(Jogo *j);
int atacar(Jogo *j);

#endif
