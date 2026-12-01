// logica.c
// Aqui ficam as regras do jogo: turnos, bombas, ataque e probabilidade.

#include "logica.h"

// Prepara o jogo para o inicio da partida
void iniciar_jogo(Jogo *jogo, int qtdJogadores, int cartasIniciais) {
    int i;

    jogo->qtdJogadores = qtdJogadores;

    // todos os jogadores comecam vivos
    for (i = 0; i < qtdJogadores; i++) {
        jogo->jogadores[i].vivo = 1;
    }

    jogo->vezAtual = 0;          // quem cadastrou primeiro comeca
    jogo->turnosRestantes = 1;   // um turno normal
    jogo->cartas = cartasIniciais;
    jogo->bombas = qtdJogadores - 1;   // regra: bombas = jogadores - 1
}

// Conta quantos jogadores ainda nao explodiram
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

// O jogo acaba quando sobra apenas um jogador vivo
int fim_de_jogo(Jogo *jogo) {
    if (contar_vivos(jogo) <= 1) {
        return 1;
    }
    return 0;
}

// Procura quem ganhou (o unico que ainda esta vivo)
int posicao_vencedor(Jogo *jogo) {
    int i;

    if (fim_de_jogo(jogo) == 0) {
        return -1;   // ainda nao tem vencedor
    }

    for (i = 0; i < jogo->qtdJogadores; i++) {
        if (jogo->jogadores[i].vivo == 1) {
            return i;
        }
    }
    return -1;
}

// Probabilidade = bombas / cartas * 100
double chance_explodir(Jogo *jogo) {
    if (jogo->cartas <= 0) {
        return 0.0;   // evita dividir por zero
    }
    return (double) jogo->bombas / jogo->cartas * 100;
}

// Passa a vez para o proximo jogador que ainda esta vivo
static void passar_vez(Jogo *jogo) {
    do {
        jogo->vezAtual++;
        // se passou do ultimo jogador, volta para o primeiro
        if (jogo->vezAtual >= jogo->qtdJogadores) {
            jogo->vezAtual = 0;
        }
    } while (jogo->jogadores[jogo->vezAtual].vivo == 0);   // pula eliminados
}

// Termina um turno do jogador atual.
// Se ainda restam turnos (por causa do Ataque), ele joga de novo.
static void terminar_turno(Jogo *jogo) {
    jogo->turnosRestantes--;

    if (jogo->turnosRestantes <= 0) {
        passar_vez(jogo);
        jogo->turnosRestantes = 1;
    }
}

// Opcao 1: comprou uma carta que nao era bomba
int compra_segura(Jogo *jogo) {
    // se so restam bombas no baralho, nao existe carta segura
    if (jogo->cartas - jogo->bombas < 1) {
        return 0;
    }

    jogo->cartas--;          // uma carta saiu do baralho
    terminar_turno(jogo);
    return 1;
}

// Opcao 2: comprou a bomba, mas tinha um Desarmar
int bomba_desarmada(Jogo *jogo) {
    if (jogo->bombas < 1) {
        return 0;
    }

    // a bomba volta para o baralho, entao as contagens nao mudam
    terminar_turno(jogo);
    return 1;
}

// Opcao 3: comprou a bomba e nao tinha Desarmar
int bomba_explodiu(Jogo *jogo) {
    if (jogo->bombas < 1) {
        return 0;
    }

    jogo->cartas--;
    jogo->bombas--;
    jogo->jogadores[jogo->vezAtual].vivo = 0;   // o jogador foi eliminado

    // se o jogo nao acabou, passa a vez para o proximo
    if (fim_de_jogo(jogo) == 0) {
        passar_vez(jogo);
        jogo->turnosRestantes = 1;
    }
    return 1;
}

// Opcao 4: usou a carta Pular (termina o turno sem comprar)
int pular(Jogo *jogo) {
    terminar_turno(jogo);
    return 1;
}

// Opcao 5: usou a carta Atacar
// O jogador atual nao compra e o proximo joga 2 turnos
int atacar(Jogo *jogo) {
    int turnosAntes = jogo->turnosRestantes;

    passar_vez(jogo);

    if (turnosAntes <= 1) {
        jogo->turnosRestantes = 2;
    } else {
        // se o atacante ja tinha sido atacado, os turnos se acumulam
        jogo->turnosRestantes = turnosAntes + 2;
    }
    return 1;
}
