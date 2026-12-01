#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "interface.h"

#ifdef _WIN32
#include <windows.h>
#endif

#define VERM  "\033[31m"
#define VERDE "\033[32m"
#define AMAR  "\033[33m"
#define NEG   "\033[1m"
#define RESET "\033[0m"

void preparar_terminal(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);                   /* acentos em UTF-8 */
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);  /* cores ANSI */
    DWORD modo = 0;
    if (GetConsoleMode(h, &modo)) SetConsoleMode(h, modo | 0x0004);
#endif
}

void limpar_tela(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void esperar_enter(void) {
    char buf[16];
    printf("\n[ENTER para continuar]");
    if (!fgets(buf, sizeof buf, stdin)) exit(0);
}

static int ler_int(const char *msg, int min, int max) {
    char buf[64];
    int v;
    for (;;) {
        printf("%s", msg);
        if (!fgets(buf, sizeof buf, stdin)) exit(0);
        if (sscanf(buf, "%d", &v) == 1 && v >= min && v <= max) return v;
        printf("Opção inválida (digite um número de %d a %d).\n", min, max);
    }
}

int ler_qtd_jogadores(void) {
    printf(NEG "=== EXPLODING KITTENS - CaTI's ===\n" RESET "\n");
    return ler_int("Quantos jogadores (3 a 5)? ", MIN_JOGADORES, MAX_JOGADORES);
}

void ler_nomes(Jogo *j, int qtd) {
    for (int i = 0; i < qtd; i++) {
        char buf[64];
        printf("Nome do jogador %d: ", i + 1);
        if (!fgets(buf, sizeof buf, stdin)) exit(0);
        buf[strcspn(buf, "\r\n")] = '\0';
        if (buf[0] == '\0') snprintf(buf, sizeof buf, "Jogador %d", i + 1);
        snprintf(j->jogadores[i].nome, MAX_NOME, "%.*s", MAX_NOME - 1, buf);
    }
}

int ler_cartas_iniciais(int bombas) {
    printf("\nO jogo terá %d bomba(s) (jogadores - 1).\n", bombas);
    printf("Depois de distribuir as cartas e colocar as bombas,\n");
    return ler_int("quantas cartas há no baralho (contando as bombas)? ",
                   bombas + 1, 200);
}

void mostrar_placar(const Jogo *j) {
    double chance = chance_explodir(j);
    const char *cor = chance >= 30 ? VERM : (chance >= 15 ? AMAR : VERDE);

    limpar_tela();
    printf("========================================\n");
    printf(NEG "Vez de: %s" RESET "  (turnos restantes: %d)\n",
           j->jogadores[j->atual].nome, j->turnosRestantes);
    printf("========================================\n");
    printf("Cartas: %d | Bombas: %d | Chance de explodir: %s%.1f%%" RESET "\n",
           j->cartas, j->bombas, cor, chance);
    printf("Vivos: ");
    for (int i = 0; i < j->qtdJogadores; i++)
        if (j->jogadores[i].vivo) printf("[%s] ", j->jogadores[i].nome);
    printf("\nEliminados: ");
    int algum = 0;
    for (int i = 0; i < j->qtdJogadores; i++)
        if (!j->jogadores[i].vivo) { printf("%s ", j->jogadores[i].nome); algum = 1; }
    if (!algum) printf("-");
    printf("\n----------------------------------------\n");
}

int ler_opcao_turno(void) {
    printf("Como terminou o turno?\n"
           "  1 - Comprei carta (segura)\n"
           "  2 - Comprei bomba e desarmei\n"
           "  3 - Comprei bomba e explodi\n"
           "  4 - Pulei\n"
           "  5 - Ataquei\n"
           "  0 - Sair\n");
    return ler_int("> ", 0, 5);
}

void mostrar_mensagem(const char *msg) {
    printf("\n%s\n", msg);
    esperar_enter();
}

void mostrar_vencedor(const Jogo *j) {
    limpar_tela();
    int v = indice_vencedor(j);
    if (v >= 0)
        printf(NEG VERDE "\n*** %s é o vencedor! ***\n\n" RESET, j->jogadores[v].nome);
    else
        printf("\nFim de jogo.\n\n");
}
