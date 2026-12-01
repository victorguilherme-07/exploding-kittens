// interface.c
// Tudo o que aparece na tela e tudo o que o usuario digita fica aqui.

#include <stdio.h>
#include <stdlib.h>
#include "interface.h"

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

// No Windows, muda a tela para aceitar acentos
void preparar_terminal(void) {
#ifdef _WIN32
system("cls");
system("chcp 65001 > nul");
#endif
}

// Limpa a tela (o comando muda de acordo com o sistema)
void limpar_tela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

// Limpa o que sobrou digitado no teclado (evita bugs com scanf)
static void limpar_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        // so descarta os caracteres ate o ENTER
    }
}

// Pausa ate o usuario apertar ENTER
void esperar_enter(void) {
    printf("\n[Aperte ENTER para continuar]");
    getchar();
}

// Le um numero e repete a pergunta ate ele estar entre min e max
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

// Pergunta quantos jogadores vao jogar (3 a 5)
int ler_qtd_jogadores(void) {
    mostrar_logo();
    return ler_numero("Quantos jogadores (3 a 5)? ", MIN_JOGADORES, MAX_JOGADORES);
}

// Le o nome de cada jogador
void ler_nomes(Jogo *jogo, int qtd) {
    int i;

    for (i = 0; i < qtd; i++) {
        printf("Nome do jogador %d (sem espaços): ", i + 1);
        scanf("%29s", jogo->jogadores[i].nome);
        limpar_buffer();
    }
}

// Pergunta quantas cartas tem o baralho no comeco
int ler_cartas_iniciais(int bombas) {
    printf("\nO jogo terá %d bomba(s) (jogadores - 1).\n", bombas);
    printf("Depois de distribuir as cartas e colocar as bombas,\n");
    return ler_numero("quantas cartas há no baralho (contando as bombas)? ", bombas + 1, 200);
}

// Mostra o estado do jogo no inicio de cada turno
void mostrar_placar(Jogo *jogo) {
    int i;

    limpar_tela();
    printf("========================================\n");
    printf("Vez de: %s (turnos restantes: %d)\n",
           jogo->jogadores[jogo->vezAtual].nome, jogo->turnosRestantes);
    printf("========================================\n");
    printf("Cartas: %d | Bombas: %d | Chance de explodir: %.1f%%\n",
           jogo->cartas, jogo->bombas, chance_explodir(jogo));

    // lista quem ainda esta vivo
    printf("Vivos: ");
    for (i = 0; i < jogo->qtdJogadores; i++) {
        if (jogo->jogadores[i].vivo == 1) {
            printf("[%s] ", jogo->jogadores[i].nome);
        }
    }

    // lista quem ja foi eliminado
    printf("\nEliminados: ");
    for (i = 0; i < jogo->qtdJogadores; i++) {
        if (jogo->jogadores[i].vivo == 0) {
            printf("%s ", jogo->jogadores[i].nome);
        }
    }
    printf("\n----------------------------------------\n");
}

// Mostra o menu do turno e devolve a opcao escolhida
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

// Mostra um aviso e espera o usuario ler
void mostrar_mensagem(char mensagem[]) {
    printf("\n%s\n", mensagem);
    esperar_enter();
}

// Mostra quem ganhou
void mostrar_vencedor(Jogo *jogo) {
    int posicao = posicao_vencedor(jogo);

    limpar_tela();
    if (posicao >= 0) {
        printf("\n*** %s é o vencedor! ***\n\n", jogo->jogadores[posicao].nome);
    }
}
