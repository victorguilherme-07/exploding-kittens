// logica.c
// Regras do jogo

#include "logica.h"

Jogo iniciar_jogo(Jogo jogo, int qtdJogadores, int cartasIniciais) {
    int i;

    jogo.qtdJogadores = qtdJogadores;
    for (i = 0; i < qtdJogadores; i++) {
        jogo.jogadores[i].vivo = 1;
    }

    jogo.vezAtual = 0;
    jogo.turnosRestantes = 1;
    jogo.cartas = cartasIniciais;
    jogo.bombas = qtdJogadores - 1;
    jogo.jogadaValida = 1;
    return jogo;
}

int contar_vivos(Jogo jogo) {
    int i;
    int total = 0;

    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 1) {
            total++;
        }
    }
    return total;
}

int fim_de_jogo(Jogo jogo) {
    if (contar_vivos(jogo) <= 1) {
        return 1;
    }
    return 0;
}

// retorna a posicao de quem ganhou, ou -1 se o jogo ainda nao acabou
int posicao_vencedor(Jogo jogo) {
    int i;

    if (fim_de_jogo(jogo) == 0) {
        return -1;
    }
    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 1) {
            return i;
        }
    }
    return -1;
}

double chance_explodir(Jogo jogo) {
    if (jogo.cartas <= 0) {
        return 0;
    }
    return jogo.bombas * 100.0 / jogo.cartas;
}

// passa a vez para o proximo jogador vivo
Jogo passar_vez(Jogo jogo) {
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
    return jogo;
}

// gasta um turno; quando acabam os turnos, passa a vez
Jogo terminar_turno(Jogo jogo) {
    jogo.turnosRestantes--;
    if (jogo.turnosRestantes <= 0) {
        jogo = passar_vez(jogo);
        jogo.turnosRestantes = 1;
    }
    return jogo;
}

Jogo compra_segura(Jogo jogo) {
    // se so restam bombas, nao existe carta segura
    if (jogo.cartas - jogo.bombas < 1) {
        jogo.jogadaValida = 0;
        return jogo;
    }
    jogo.cartas--;
    jogo = terminar_turno(jogo);
    jogo.jogadaValida = 1;
    return jogo;
}

// a bomba volta para o baralho, entao cartas e bombas nao mudam
Jogo bomba_desarmada(Jogo jogo) {
    if (jogo.bombas < 1) {
        jogo.jogadaValida = 0;
        return jogo;
    }
    jogo = terminar_turno(jogo);
    jogo.jogadaValida = 1;
    return jogo;
}

Jogo bomba_explodiu(Jogo jogo) {
    if (jogo.bombas < 1) {
        jogo.jogadaValida = 0;
        return jogo;
    }
    jogo.cartas--;
    jogo.bombas--;
    jogo.jogadores[jogo.vezAtual].vivo = 0;

    if (fim_de_jogo(jogo) == 0) {
        jogo = passar_vez(jogo);
        jogo.turnosRestantes = 1;
    }
    jogo.jogadaValida = 1;
    return jogo;
}

Jogo pular(Jogo jogo) {
    jogo = terminar_turno(jogo);
    jogo.jogadaValida = 1;
    return jogo;
}

// o proximo jogador joga 2 turnos (se ja estava atacado, soma 2)
Jogo atacar(Jogo jogo) {
    int turnosAntes = jogo.turnosRestantes;

    jogo = passar_vez(jogo);
    if (turnosAntes <= 1) {
        jogo.turnosRestantes = 2;
    } else {
        jogo.turnosRestantes = turnosAntes + 2;
    }
    jogo.jogadaValida = 1;
    return jogo;
}
