/**
 * @file interface.h
 * @brief Funções que mostram informações na tela e leem o que o
 *        usuário digita.
 */

#ifndef INTERFACE_H
#define INTERFACE_H

#include "logica.h"

/**
 * @brief Opções do menu de turno (o número digitado pelo usuário).
 */
typedef enum {
    OPCAO_SAIR = 0,             /**< Encerra o programa. */
    OPCAO_COMPRA_SEGURA = 1,    /**< Comprou uma carta que não era bomba. */
    OPCAO_BOMBA_DESARMADA = 2,  /**< Comprou uma bomba e usou o Desarme. */
    OPCAO_BOMBA_EXPLODIU = 3,   /**< Comprou uma bomba e explodiu. */
    OPCAO_PULAR = 4,            /**< Usou a carta Pular. */
    OPCAO_ATACAR = 5            /**< Usou a carta Atacar. */
} OpcaoTurno;

/**
 * @brief Mostra a logo do jogo na tela.
 */
void mostrar_logo(void);

/**
 * @brief Prepara o terminal para mostrar acentos (só tem efeito no Windows).
 */
void preparar_terminal(void);

/**
 * @brief Limpa a tela do terminal.
 */
void limpar_tela(void);

/**
 * @brief Pausa a execução até o usuário apertar ENTER.
 */
void esperar_enter(void);

/**
 * @brief Pergunta quantos jogadores vão participar.
 * @return Quantidade escolhida, entre MIN_JOGADORES e MAX_JOGADORES.
 */
int ler_qtd_jogadores(void);

/**
 * @brief Lê o nome de cada jogador.
 * @param jogo Jogo onde os nomes serão gravados.
 * @param qtd  Quantidade de jogadores a cadastrar.
 */
void ler_nomes(Jogo *jogo, int qtd);

/**
 * @brief Pergunta quantas cartas há no baralho no início da partida.
 * @param bombas Quantidade de bombas da partida (jogadores - 1).
 * @return Total de cartas informado, contando as bombas.
 */
int ler_cartas_iniciais(int bombas);

/**
 * @brief Mostra o placar do turno: jogador da vez, cartas, bombas,
 *        chance de explodir, vivos e eliminados.
 * @param jogo Jogo a ser exibido.
 */
void mostrar_placar(Jogo *jogo);

/**
 * @brief Mostra o menu do turno e lê a opção escolhida.
 * @return Opção digitada, um dos valores de OpcaoTurno.
 */
int ler_opcao_turno(void);

/**
 * @brief Mostra um aviso na tela e espera o usuário apertar ENTER.
 * @param mensagem Texto do aviso.
 */
void mostrar_mensagem(char mensagem[]);

/**
 * @brief Mostra o vencedor da partida.
 * @param jogo Jogo já finalizado.
 */
void mostrar_vencedor(Jogo *jogo);

#endif
