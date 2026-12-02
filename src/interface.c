// interface.c
// Tudo o que aparece na tela e o que o usuario digita

#include <stdio.h>
#include <stdlib.h>
#include "interface.h"

#define MAX_CARTAS 200

// cada linha da logo fica em uma linha da matriz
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

    for (i = 0; i < 19; i++) {
        printf("%s\n", logo[i]);
    }
}

// chcp 65001 permite mostrar acentos no terminal
void preparar_terminal() {
    system("cls");
    system("chcp 65001 > nul");
}

void limpar_tela() {
    system("cls");
}

// le e joga fora o que sobrou digitado, ate o ENTER
void limpar_teclado() {
    int tecla = getchar();

    while (tecla != '\n') {
        tecla = getchar();
    }
}

void esperar_enter() {
    printf("\n[Aperte ENTER para continuar]");
    getchar();
}

// repete a pergunta ate o numero ficar entre min e max
// (o scanf devolve 1 quando consegue ler um numero)
int ler_numero(char mensagem[], int min, int max) {
    int numero;
    int lidos;

    printf("%s", mensagem);
    lidos = scanf("%d", &numero);
    limpar_teclado();

    while (lidos != 1 || numero < min || numero > max) {
        printf("Opção inválida! Digite um número de %d a %d.\n", min, max);
        printf("%s", mensagem);
        lidos = scanf("%d", &numero);
        limpar_teclado();
    }
    return numero;
}

int ler_qtd_jogadores() {
    mostrar_logo();
    return ler_numero("Quantos jogadores (3 a 5)? ", MIN_JOGADORES, MAX_JOGADORES);
}

void ler_nomes(int qtd) {
    int i;

    for (i = 0; i < qtd; i++) {
        printf("Nome do jogador %d (sem espaços): ", i + 1);
        scanf("%29s", jogo.jogadores[i].nome);
        limpar_teclado();
    }
}

int ler_cartas_iniciais(int bombas) {
    printf("\nO jogo terá %d bomba(s) (jogadores - 1).\n", bombas);
    printf("Depois de distribuir as cartas e colocar as bombas,\n");
    return ler_numero("quantas cartas há no baralho (contando as bombas)? ", bombas + 1, MAX_CARTAS);
}

void mostrar_placar() {
    int i;

    limpar_tela();
    printf("========================================\n");
    printf("Vez de: %s (turnos restantes: %d)\n",
           jogo.jogadores[jogo.vezAtual].nome, jogo.turnosRestantes);
    printf("========================================\n");
    printf("Cartas: %d | Bombas: %d | Chance de explodir: %.1f%%\n",
           jogo.cartas, jogo.bombas, chance_explodir());

    printf("Vivos: ");
    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 1) {
            printf("[%s] ", jogo.jogadores[i].nome);
        }
    }

    printf("\nEliminados: ");
    for (i = 0; i < jogo.qtdJogadores; i++) {
        if (jogo.jogadores[i].vivo == 0) {
            printf("%s ", jogo.jogadores[i].nome);
        }
    }
    printf("\n----------------------------------------\n");
}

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

void mostrar_mensagem(char mensagem[]) {
    printf("\n%s\n", mensagem);
    esperar_enter();
}

void mostrar_vencedor() {
    int posicao = posicao_vencedor();

    limpar_tela();
    if (posicao >= 0) {
        printf("\n*** %s é o vencedor! ***\n\n", jogo.jogadores[posicao].nome);
    }
}
