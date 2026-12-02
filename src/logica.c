/**
 * @file logica.c
 * @brief Implementação das regras do jogo: turnos, bombas, ataque e
 *        probabilidade de explosão.
 */

#include "logica.h"

void iniciar_jogo(Jogo *jogo, int qtdJogadores, int cartasIniciais) {
    int i;

    jogo->qtdJogadores = qtdJogadores;

    /* Todos os jogadores começam vivos. */
    for (i = 0; i < qtdJogadores; i++) {
        jogo->jogadores[i].vivo = 1;
    }

    jogo->vezAtual = 0;               /* Quem foi cadastrado primeiro começa. */
    jogo->turnosRestantes = 1;        /* Um turno normal. */
    jogo->cartas = cartasIniciais;
    jogo->bombas = qtdJogadores - 1;  /* Regra: bombas = jogadores - 1. */
}

int contar_vivos(Jogo *jogo) {
    int i;
    int total = 0;

    for (i = 0; i < jogo->qtdJogadores; i++) {
        if (jogo->jogadores[i].vivo == 1) {
            total++;
        }
    }
    return total;
}

int fim_de_jogo(Jogo *jogo) {
    /* O jogo acaba quando sobra apenas um jogador vivo. */
    if (contar_vivos(jogo) <= 1) {
        return 1;
    }
    return 0;
}

int posicao_vencedor(Jogo *jogo) {
    int i;

    if (fim_de_jogo(jogo) == 0) {
        return -1;  /* Ainda não há vencedor. */
    }

    /* O vencedor é o único jogador que ainda está vivo. */
    for (i = 0; i < jogo->qtdJogadores; i++) {
        if (jogo->jogadores[i].vivo == 1) {
            return i;
        }
    }
    return -1;
}

double chance_explodir(Jogo *jogo) {
    if (jogo->cartas <= 0) {
        return 0.0;  /* Evita divisão por zero. */
    }
    /* Probabilidade = bombas / cartas * 100. */
    return (double) jogo->bombas / jogo->cartas * 100;
}

/**
 * @brief Passa a vez para o próximo jogador que ainda está vivo.
 * @param jogo Jogo a ser atualizado.
 */
static void passar_vez(Jogo *jogo) {
    do {
        jogo->vezAtual++;
        /* Se passou do último jogador, volta para o primeiro. */
        if (jogo->vezAtual >= jogo->qtdJogadores) {
            jogo->vezAtual = 0;
        }
    } while (jogo->jogadores[jogo->vezAtual].vivo == 0);  /* Pula eliminados. */
}

/**
 * @brief Termina um turno do jogador atual.
 *
 * Se ainda restam turnos (por causa do Ataque), o mesmo jogador joga
 * de novo; caso contrário, a vez passa para o próximo jogador vivo.
 *
 * @param jogo Jogo a ser atualizado.
 */
static void terminar_turno(Jogo *jogo) {
    jogo->turnosRestantes--;

    if (jogo->turnosRestantes <= 0) {
        passar_vez(jogo);
        jogo->turnosRestantes = 1;
    }
}

int compra_segura(Jogo *jogo) {
    /* Se só restam bombas no baralho, não existe carta segura. */
    if (jogo->cartas - jogo->bombas < 1) {
        return 0;
    }

    jogo->cartas--;  /* Uma carta saiu do baralho. */
    terminar_turno(jogo);
    return 1;
}

int bomba_desarmada(Jogo *jogo) {
    if (jogo->bombas < 1) {
        return 0;
    }

    /* A bomba volta para o baralho, então as contagens não mudam. */
    terminar_turno(jogo);
    return 1;
}

int bomba_explodiu(Jogo *jogo) {
    if (jogo->bombas < 1) {
        return 0;
    }

    jogo->cartas--;
    jogo->bombas--;
    jogo->jogadores[jogo->vezAtual].vivo = 0;  /* O jogador foi eliminado. */

    /* Se o jogo não acabou, passa a vez para o próximo. */
    if (fim_de_jogo(jogo) == 0) {
        passar_vez(jogo);
        jogo->turnosRestantes = 1;
    }
    return 1;
}

int pular(Jogo *jogo) {
    terminar_turno(jogo);
    return 1;
}

int atacar(Jogo *jogo) {
    int turnosAntes = jogo->turnosRestantes;

    passar_vez(jogo);

    if (turnosAntes <= 1) {
        jogo->turnosRestantes = 2;
    } else {
        /* Se o atacante já tinha sido atacado, os turnos se acumulam. */
        jogo->turnosRestantes = turnosAntes + 2;
    }
    return 1;
}