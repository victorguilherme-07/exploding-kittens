#include "logica.h"

void iniciar_jogo(Jogo *j, int qtdJogadores, int cartasIniciais) {
    j->qtdJogadores = qtdJogadores;
    for (int i = 0; i < qtdJogadores; i++) j->jogadores[i].vivo = 1;
    j->atual = 0;
    j->turnosRestantes = 1;
    j->cartas = cartasIniciais;
    j->bombas = qtdJogadores - 1;
}

int contar_vivos(const Jogo *j) {
    int c = 0;
    for (int i = 0; i < j->qtdJogadores; i++)
        if (j->jogadores[i].vivo) c++;
    return c;
}

int fim_de_jogo(const Jogo *j) {
    return contar_vivos(j) <= 1;
}

int indice_vencedor(const Jogo *j) {
    if (!fim_de_jogo(j)) return -1;
    for (int i = 0; i < j->qtdJogadores; i++)
        if (j->jogadores[i].vivo) return i;
    return -1;
}

double chance_explodir(const Jogo *j) {
    if (j->cartas <= 0) return 0.0;
    return 100.0 * j->bombas / j->cartas;
}

/* Passa a vez para o proximo jogador vivo (pula os eliminados). */
static void proximo_jogador(Jogo *j) {
    do {
        j->atual = (j->atual + 1) % j->qtdJogadores;
    } while (!j->jogadores[j->atual].vivo);
}

/* Encerra UM turno do jogador atual. */
static void encerrar_turno(Jogo *j) {
    j->turnosRestantes--;
    if (j->turnosRestantes <= 0) {
        proximo_jogador(j);
        j->turnosRestantes = 1;
    }
}

int compra_segura(Jogo *j) {
    if (j->cartas - j->bombas < 1) return 0;   /* nao ha carta segura no baralho */
    j->cartas--;
    encerrar_turno(j);
    return 1;
}

int bomba_desarmada(Jogo *j) {
    if (j->bombas < 1) return 0;
    /* A bomba sai do baralho e volta: o numero de cartas nao muda. */
    encerrar_turno(j);
    return 1;
}

int bomba_explodiu(Jogo *j) {
    if (j->bombas < 1) return 0;
    j->cartas--;
    j->bombas--;
    j->jogadores[j->atual].vivo = 0;
    if (!fim_de_jogo(j)) {
        proximo_jogador(j);
        j->turnosRestantes = 1;     /* turnos acumulados do eliminado se perdem */
    }
    return 1;
}

int pular(Jogo *j) {
    encerrar_turno(j);               /* termina um turno sem comprar */
    return 1;
}

int atacar(Jogo *j) {
    int pendentes = j->turnosRestantes;
    proximo_jogador(j);              /* encerra todos os turnos do atacante */
    /* Se o atacante ja estava sob ataque, os turnos se acumulam. */
    j->turnosRestantes = (pendentes <= 1) ? 2 : pendentes + 2;
    return 1;
}
