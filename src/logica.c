// logica.c
// Regras do jogo: turnos, bombas, ataque e probabilidade.

#include "logica.h"

// Prepara o jogo para o comeco da partida
Jogo iniciar_jogo(Jogo jogo, int qtdJogadores, int cartasIniciais) {
    int i;

    jogo.qtdJogadores = qtdJogadores;

    // todos os jogadores comecam vivos
    for (i = 0; i < qtdJogadores; i++) {
        jogo.jogadores[i].vivo = 1;
    }

    jogo.vezAtual = 0;                  // o primeiro jogador comeca
    jogo.turnosRestantes = 1;           // um turno normal
    jogo.cartas = cartasIniciais;
    jogo.bombas = qtdJogadores - 1;     // regra: bombas = jogadores - 1
    jogo.jogadaValida = 1;

    return jogo;
}

// Conta quantos jogadores ainda nao explodiram
int contar_vivos(Jogo jogo) {
    int i;
    int total = 0;

    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 1) {
            total = total + 1;
        }
    }
    return total;
}

// O jogo acaba quando sobra apenas um jogador vivo
int fim_de_jogo(Jogo jogo) {
    if (contar_vivos(jogo) <= 1) {
        return 1;
    }
    return 0;
}

// Procura quem ganhou (o unico que ainda esta vivo)
int posicao_vencedor(Jogo jogo) {
    int i;

    if (fim_de_jogo(jogo) == 0) {
        return -1;   // ainda nao tem vencedor
    }

    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 1) {
            return i;
        }
    }
    return -1;
}

// Chance de explodir = bombas / cartas * 100
double chance_explodir(Jogo jogo) {
    if (jogo.cartas <= 0) {
        return 0.0;   // evita dividir por zero
    }
    // usamos 100.0 (com ponto) para o resultado nao perder as casas decimais
    return jogo.bombas * 100.0 / jogo.cartas;
}

// Passa a vez para o proximo jogador que ainda esta vivo
Jogo passar_vez(Jogo jogo) {
    jogo.vezAtual = jogo.vezAtual + 1;
    if (jogo.vezAtual >= jogo.qtdJogadores) {
        jogo.vezAtual = 0;   // passou do ultimo, volta para o primeiro
    }

    // se o jogador da vez ja explodiu, pula para o proximo
    while (jogo.jogadores[jogo.vezAtual].vivo == 0) {
        jogo.vezAtual = jogo.vezAtual + 1;
        if (jogo.vezAtual >= jogo.qtdJogadores) {
            jogo.vezAtual = 0;
        }
    }

    return jogo;
}

// Termina um turno do jogador atual.
// Se ainda restam turnos (por causa do Ataque), ele joga de novo.
Jogo terminar_turno(Jogo jogo) {
    jogo.turnosRestantes = jogo.turnosRestantes - 1;

    if (jogo.turnosRestantes <= 0) {
        jogo = passar_vez(jogo);
        jogo.turnosRestantes = 1;
    }
    return jogo;
}

// Opcao 1: comprou uma carta que nao era bomba
Jogo compra_segura(Jogo jogo) {
    // se so restam bombas no baralho, nao existe carta segura
    if (jogo.cartas - jogo.bombas < 1) {
        jogo.jogadaValida = 0;
        return jogo;
    }

    jogo.cartas = jogo.cartas - 1;   // uma carta saiu do baralho
    jogo = terminar_turno(jogo);
    jogo.jogadaValida = 1;
    return jogo;
}

// Opcao 2: comprou a bomba, mas tinha um Desarmar
Jogo bomba_desarmada(Jogo jogo) {
    if (jogo.bombas < 1) {
        jogo.jogadaValida = 0;
        return jogo;
    }

    // a bomba volta para o baralho, entao cartas e bombas nao mudam
    jogo = terminar_turno(jogo);
    jogo.jogadaValida = 1;
    return jogo;
}

// Opcao 3: comprou a bomba e nao tinha Desarmar
Jogo bomba_explodiu(Jogo jogo) {
    if (jogo.bombas < 1) {
        jogo.jogadaValida = 0;
        return jogo;
    }

    jogo.cartas = jogo.cartas - 1;
    jogo.bombas = jogo.bombas - 1;
    jogo.jogadores[jogo.vezAtual].vivo = 0;   // o jogador foi eliminado

    // se o jogo nao acabou, passa a vez para o proximo
    if (fim_de_jogo(jogo) == 0) {
        jogo = passar_vez(jogo);
        jogo.turnosRestantes = 1;
    }

    jogo.jogadaValida = 1;
    return jogo;
}

// Opcao 4: usou a carta Pular (termina o turno sem comprar)
Jogo pular(Jogo jogo) {
    jogo = terminar_turno(jogo);
    jogo.jogadaValida = 1;
    return jogo;
}

// Opcao 5: usou a carta Atacar
// O jogador atual nao compra e o proximo joga 2 turnos
Jogo atacar(Jogo jogo) {
    int turnosAntes = jogo.turnosRestantes;

    jogo = passar_vez(jogo);

    if (turnosAntes <= 1) {
        jogo.turnosRestantes = 2;
    } else {
        // se quem atacou ja estava sendo atacado, os turnos se somam
        jogo.turnosRestantes = turnosAntes + 2;
    }

    jogo.jogadaValida = 1;
    return jogo;
}
