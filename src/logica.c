// logica.c
// Regras do jogo

#include "logica.h"

// variavel global onde o jogo fica guardado
Jogo jogo;

void iniciar_jogo(int qtdJogadores, int cartasIniciais) {
    int i;

    jogo.qtdJogadores = qtdJogadores;
    for (i = 0; i < qtdJogadores; i++) {
        jogo.jogadores[i].vivo = 1;
    }

    jogo.vezAtual = 0;
    jogo.turnosRestantes = 1;
    jogo.cartas = cartasIniciais;
    jogo.bombas = qtdJogadores - 1;
}

int contar_vivos() {
    int i;
    int total = 0;

    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 1) {
            total++;
        }
    }
    return total;
}

int fim_de_jogo() {
    if (contar_vivos() <= 1) {
        return 1;
    }
    return 0;
}

// retorna a posicao de quem ganhou, ou -1 se o jogo ainda nao acabou
int posicao_vencedor() {
    int i;

    if (fim_de_jogo() == 0) {
        return -1;
    }
    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 1) {
            return i;
        }
    }
    return -1;
}

double chance_explodir() {
    if (jogo.cartas <= 0) {
        return 0;
    }
    return jogo.bombas * 100.0 / jogo.cartas;
}

// passa a vez para o proximo jogador vivo
void passar_vez() {
    jogo.vezAtual++;
    if (jogo.vezAtual >= jogo.qtdJogadores) {
        jogo.vezAtual = 0;
    }

    // pula quem ja explodiu
    while (jogo.jogadores[jogo.vezAtual].vivo == 0) {
        jogo.vezAtual++;
        if (jogo.vezAtual >= jogo.qtdJogadores) {
            jogo.vezAtual = 0;
        }
    }
}

// gasta um turno; quando acabam os turnos, passa a vez
void terminar_turno() {
    jogo.turnosRestantes--;
    if (jogo.turnosRestantes <= 0) {
        passar_vez();
        jogo.turnosRestantes = 1;
    }
}

int compra_segura() {
    // se so restam bombas, nao existe carta segura
    if (jogo.cartas - jogo.bombas < 1) {
        return 0;
    }
    jogo.cartas--;
    terminar_turno();
    return 1;
}

// a bomba volta para o baralho, entao cartas e bombas nao mudam
int bomba_desarmada() {
    if (jogo.bombas < 1) {
        return 0;
    }
    terminar_turno();
    return 1;
}

int bomba_explodiu() {
    if (jogo.bombas < 1) {
        return 0;
    }
    jogo.cartas--;
    jogo.bombas--;
    jogo.jogadores[jogo.vezAtual].vivo = 0;

    if (fim_de_jogo() == 0) {
        passar_vez();
        jogo.turnosRestantes = 1;
    }
    return 1;
}

int pular() {
    terminar_turno();
    return 1;
}

// o proximo jogador joga 2 turnos (se ja estava atacado, soma 2)
int atacar() {
    int turnosAntes = jogo.turnosRestantes;

    passar_vez();
    if (turnosAntes <= 1) {
        jogo.turnosRestantes = 2;
    } else {
        jogo.turnosRestantes = turnosAntes + 2;
    }
    return 1;
}
