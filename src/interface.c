// interface.c
// Tudo o que aparece na tela e tudo o que o usuario digita.

#include <stdio.h>
#include <stdlib.h>
#include "interface.h"

#define MAX_CARTAS 200   // maximo de cartas aceito no baralho

// Desenha a logo. Cada linha do desenho fica em uma linha da matriz.
void mostrar_logo() {
    int i;
    char logo[19][200] = {
        "                ######",
        "          ###+-........-+###                #--------------------##---------###.....+#",
        "        #+..................##              #-...................##.........###.....+#",
        "      #+.....................-##            #-...................##.........###.....+#",
        "     #-........................#            #-.----.........-----##........-# ##--.-#",
        "    #+.........+#####+---------##   ##########    #+.......+#    ##........-# #+---#####+++####",
        "   ##----------#    ##---------+###-.........-##  #+-------+#    ##---------##+--###-.........-##",
        "   #+---------+#    ##-----++++##-.............+# #+-------+#    ##---------######-............-##",
        "   #+---------+#     ####      #------###+......+##+-------+#    ##---------#   ##.....-###-----+#",
        "   #----------+#              #+-----+# ##------+##+-------+#    ##---------#   #+------###-++++##",
        "   #----------+#     ##################+--------+##+-------+#    ##---------#    #---------+###",
        "   #----------+#    ##--------####+-------------+##+-------+#    ##---------#     #+-----------##",
        "   #+---------+#    ##--------##+------###------+##+-------+#    ##---------#       ###+--------##",
        "   ##--++---+++#    #+-------+#------+# ##------+##++------##    ##-----+--+#   ##+++--+##+------#",
        "    #+++++++++++###++++++++++##------+###+------+##++++++++##    ##+++++++++#   #+-----+###-----+#",
        "    ##++++++++++++++++++++++###++++++++++++++++++##++++++++##    ##+++++++++#   ##++++++++++++++##",
        "      ##++++++++++++++++++### ##+++++++++##+++++####+++++++##    ##+++++++++#    ##++++++++++++##",
        "       ####++++++++++++####    ###++++#######################    ############     ####++++++###",
        "           ############           ####                                                #####"
    };

    // o for percorre as 19 linhas da matriz e imprime uma por uma
    for (i = 0; i < 19; i++) {
        printf("%s\n", logo[i]);
    }
}

// Deixa o terminal pronto (limpa e permite acentos no Windows)
void preparar_terminal() {
    system("cls");
    system("chcp 65001 > nul");
}

// Limpa a tela
void limpar_tela() {
    system("cls");
}

// Pausa ate o usuario apertar ENTER
void esperar_enter() {
    printf("\n[Aperte ENTER para continuar]");
    getchar();
}

// Le um numero entre min e max.
// Se o usuario digitar algo invalido, pergunta de novo.
int ler_numero(char mensagem[], int min, int max) {
    int numero = min - 1;   // comeca invalido so para entrar no while

    while (numero < min || numero > max) {
        printf("%s", mensagem);
        scanf("%d", &numero);

        // descarta o que sobrou digitado (como o ENTER) ate o fim da linha
        while (getchar() != '\n') {
        }

        if (numero < min || numero > max) {
            printf("Opção inválida! Digite um número de %d a %d.\n", min, max);
        }
    }

    return numero;
}

// Pergunta quantos jogadores vao jogar
int ler_qtd_jogadores() {
    mostrar_logo();
    return ler_numero("Quantos jogadores (3 a 5)? ", MIN_JOGADORES, MAX_JOGADORES);
}

// Le o nome de cada jogador
Jogo ler_nomes(Jogo jogo, int qtd) {
    int i;

    for (i = 0; i < qtd; i++) {
        printf("Nome do jogador %d (sem espaços): ", i + 1);
        // %29s le no maximo 29 letras, para caber no vetor de 30 posicoes
        scanf("%29s", jogo.jogadores[i].nome);

        // descarta o que sobrou digitado
        while (getchar() != '\n') {
        }
    }
    return jogo;
}

// Pergunta quantas cartas tem o baralho no comeco
int ler_cartas_iniciais(int bombas) {
    printf("\nO jogo terá %d bomba(s) (jogadores - 1).\n", bombas);
    printf("Depois de distribuir as cartas e colocar as bombas,\n");
    return ler_numero("quantas cartas há no baralho (contando as bombas)? ", bombas + 1, MAX_CARTAS);
}

// Mostra o estado do jogo no inicio de cada turno
void mostrar_placar(Jogo jogo) {
    int i;

    limpar_tela();
    printf("========================================\n");
    printf("Vez de: %s (turnos restantes: %d)\n",
           jogo.jogadores[jogo.vezAtual].nome, jogo.turnosRestantes);
    printf("========================================\n");
    printf("Cartas: %d | Bombas: %d | Chance de explodir: %.1f%%\n",
           jogo.cartas, jogo.bombas, chance_explodir(jogo));

    // lista quem ainda esta vivo
    printf("Vivos: ");
    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 1) {
            printf("[%s] ", jogo.jogadores[i].nome);
        }
    }

    // lista quem ja foi eliminado
    printf("\nEliminados: ");
    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 0) {
            printf("%s ", jogo.jogadores[i].nome);
        }
    }
    printf("\n----------------------------------------\n");
}

// Mostra o menu do turno e devolve a opcao escolhida
int ler_opcao_turno() {
    printf("Como terminou o turno?\n");
    printf("  1 - Comprei carta (segura)\n");
    printf("  2 - Comprei bomba e desarmei\n");
    printf("  3 - Comprei bomba e explodi\n");
    printf("  4 - Pulei\n");
    printf("  5 - Ataquei\n");
    printf("  0 - Sair\n");
    return ler_numero("> ", 0, 5);
}

// Mostra um aviso e espera o usuario ler
void mostrar_mensagem(char mensagem[]) {
    printf("\n%s\n", mensagem);
    esperar_enter();
}

// Mostra quem ganhou
void mostrar_vencedor(Jogo jogo) {
    int posicao = posicao_vencedor(jogo);

    limpar_tela();
    if (posicao >= 0) {
        printf("\n*** %s é o vencedor! ***\n\n", jogo.jogadores[posicao].nome);
    }
}
