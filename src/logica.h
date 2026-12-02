/**
 * @file logica.h
 * @brief Regras do jogo: estruturas de dados e funções que controlam
 *        turnos, bombas, ataques e probabilidade de explosão.
 */

#ifndef LOGICA_H
#define LOGICA_H

#define MAX_JOGADORES 5   /**< Quantidade máxima de jogadores. */
#define MIN_JOGADORES 3   /**< Quantidade mínima de jogadores. */
#define TAM_NOME 30       /**< Tamanho máximo do nome (com o '\0'). */

/**
 * @brief Dados de um jogador.
 */
typedef struct {
    char nome[TAM_NOME];  /**< Nome do jogador. */
    int vivo;             /**< 1 = ainda está no jogo, 0 = foi eliminado. */
} Jogador;

/**
 * @brief Estado completo de uma partida.
 */
typedef struct {
    Jogador jogadores[MAX_JOGADORES];  /**< Jogadores cadastrados. */
    int qtdJogadores;                  /**< Quantidade de jogadores da partida. */
    int vezAtual;                      /**< Posição do jogador da vez no vetor. */
    int turnosRestantes;               /**< Turnos que o jogador da vez ainda joga. */
    int cartas;                        /**< Cartas que restam no baralho. */
    int bombas;                        /**< Bombas que restam no baralho. */
} Jogo;

/**
 * @brief Prepara o jogo para começar.
 * @param jogo           Jogo a ser iniciado (os nomes já devem estar preenchidos).
 * @param qtdJogadores   Quantidade de jogadores da partida.
 * @param cartasIniciais Total de cartas no baralho, contando as bombas.
 */
void iniciar_jogo(Jogo *jogo, int qtdJogadores, int cartasIniciais);

/**
 * @brief Conta quantos jogadores ainda estão vivos.
 * @param jogo Jogo a ser consultado.
 * @return Número de jogadores vivos.
 */
int contar_vivos(Jogo *jogo);

/**
 * @brief Verifica se a partida terminou.
 * @param jogo Jogo a ser consultado.
 * @return 1 se sobrou apenas um jogador vivo, 0 caso contrário.
 */
int fim_de_jogo(Jogo *jogo);

/**
 * @brief Procura o vencedor da partida.
 * @param jogo Jogo a ser consultado.
 * @return Posição do vencedor no vetor de jogadores, ou -1 se o jogo
 *         ainda não acabou.
 */
int posicao_vencedor(Jogo *jogo);

/**
 * @brief Calcula a chance de explodir na próxima compra.
 * @param jogo Jogo a ser consultado.
 * @return Probabilidade em porcentagem (0.0 se o baralho estiver vazio).
 */
double chance_explodir(Jogo *jogo);

/*
 * As funções abaixo representam as opções do menu de turno.
 * Todas retornam 1 se a jogada foi aplicada e 0 se ela não é possível
 * com o baralho atual.
 */

/**
 * @brief Registra a compra de uma carta que não era bomba.
 * @param jogo Jogo a ser atualizado.
 * @return 1 em caso de sucesso, 0 se o baralho só tem bombas.
 */
int compra_segura(Jogo *jogo);

/**
 * @brief Registra a compra de uma bomba que foi desarmada.
 * @param jogo Jogo a ser atualizado.
 * @return 1 em caso de sucesso, 0 se não há bombas no baralho.
 */
int bomba_desarmada(Jogo *jogo);

/**
 * @brief Registra a compra de uma bomba sem Desarme (jogador eliminado).
 * @param jogo Jogo a ser atualizado.
 * @return 1 em caso de sucesso, 0 se não há bombas no baralho.
 */
int bomba_explodiu(Jogo *jogo);

/**
 * @brief Registra o uso da carta Pular (termina o turno sem comprar).
 * @param jogo Jogo a ser atualizado.
 * @return Sempre 1.
 */
int pular(Jogo *jogo);

/**
 * @brief Registra o uso da carta Atacar (o próximo jogador joga 2 turnos).
 * @param jogo Jogo a ser atualizado.
 * @return Sempre 1.
 */
int atacar(Jogo *jogo);

#endif