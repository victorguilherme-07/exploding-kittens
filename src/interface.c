/**
 * @file interface.c
 * @brief Implementação da interface: tudo o que aparece na tela e tudo
 *        o que o usuário digita.
 */

#include <stdio.h>
#include <stdlib.h>
#include "interface.h"

/** Quantidade máxima de cartas aceita no baralho inicial. */
#define MAX_CARTAS 200

void mostrar_logo(){
    char LOGO_JOGO[][200] = {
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

    int quantidadeLinhas = sizeof(LOGO_JOGO) / sizeof(LOGO_JOGO[0]);

    for (int i = 0; i < quantidadeLinhas; i++) {
        printf("%s\n", LOGO_JOGO[i]);
    }

}

void preparar_terminal(void) {
#ifdef _WIN32
system("cls");
system("chcp 65001 > nul");
#endif
}

void limpar_tela(void) {
    /* O comando muda de acordo com o sistema operacional. */
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/**
 * @brief Descarta o que sobrou digitado no teclado até o ENTER.
 *
 * Evita bugs de leitura em chamadas seguidas de scanf.
 */
static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* Só descarta os caracteres até o ENTER. */
    }
}

void esperar_enter(void) {
    printf("\n[Aperte ENTER para continuar]");
    getchar();
}

/**
 * @brief Lê um número inteiro, repetindo a pergunta até ele ser válido.
 * @param mensagem Texto exibido antes da leitura.
 * @param min      Menor valor aceito.
 * @param max      Maior valor aceito.
 * @return Número digitado, garantidamente entre min e max.
 */
static int ler_numero(char mensagem[], int min, int max) {
    int numero;
    int lidos;

    do {
        printf("%s", mensagem);
        lidos = scanf("%d", &numero);
        limpar_buffer();

        if (lidos != 1 || numero < min || numero > max) {
            printf("Opção inválida! Digite um número de %d a %d.\n", min, max);
        }
    } while (lidos != 1 || numero < min || numero > max);

    return numero;
}

int ler_qtd_jogadores(void) {
    char pergunta[40];

    mostrar_logo();

    /* Monta o texto com os limites reais, para não ficarem fixos no código. */
    snprintf(pergunta, sizeof(pergunta), "Quantos jogadores (%d a %d)? ",
             MIN_JOGADORES, MAX_JOGADORES);
    return ler_numero(pergunta, MIN_JOGADORES, MAX_JOGADORES);
}

void ler_nomes(Jogo *jogo, int qtd) {
    int i;

    for (i = 0; i < qtd; i++) {
        printf("Nome do jogador %d (sem espaços): ", i + 1);
        /* %29s lê no máximo 29 letras: TAM_NOME (30) menos 1 espaço para o '\0'. */
        scanf("%29s", jogo->jogadores[i].nome);
        limpar_buffer();
    }
}

int ler_cartas_iniciais(int bombas) {
    printf("\nO jogo terá %d bomba(s) (jogadores - 1).\n", bombas);
    printf("Depois de distribuir as cartas e colocar as bombas,\n");
    return ler_numero("quantas cartas há no baralho (contando as bombas)? ", bombas + 1, MAX_CARTAS);
}

void mostrar_placar(Jogo *jogo) {
    int i;

    limpar_tela();
    printf("========================================\n");
    printf("Vez de: %s (turnos restantes: %d)\n",
           jogo->jogadores[jogo->vezAtual].nome, jogo->turnosRestantes);
    printf("========================================\n");
    printf("Cartas: %d | Bombas: %d | Chance de explodir: %.1f%%\n",
           jogo->cartas, jogo->bombas, chance_explodir(jogo));

    /* Lista quem ainda está vivo. */
    printf("Vivos: ");
    for (i = 0; i < jogo->qtdJogadores; i++) {
        if (jogo->jogadores[i].vivo == 1) {
            printf("[%s] ", jogo->jogadores[i].nome);
        }
    }

    /* Lista quem já foi eliminado. */
    printf("\nEliminados: ");
    for (i = 0; i < jogo->qtdJogadores; i++) {
        if (jogo->jogadores[i].vivo == 0) {
            printf("%s ", jogo->jogadores[i].nome);
        }
    }
    printf("\n----------------------------------------\n");
}

int ler_opcao_turno(void) {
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

void mostrar_vencedor(Jogo *jogo) {
    int posicao = posicao_vencedor(jogo);

    limpar_tela();
    if (posicao >= 0) {
        printf("\n*** %s é o vencedor! ***\n\n", jogo->jogadores[posicao].nome);
    }
}
