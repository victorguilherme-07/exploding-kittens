#ifndef INTERFACE_H
#define INTERFACE_H

#include "logica.h"

void preparar_terminal(void);
void limpar_tela(void);
void esperar_enter(void);

/* Cadastro inicial: preenche nomes e retorna cartas iniciais via ponteiro. */
int  ler_qtd_jogadores(void);
void ler_nomes(Jogo *j, int qtd);
int  ler_cartas_iniciais(int bombas);

void mostrar_placar(const Jogo *j);
int  ler_opcao_turno(void);               /* retorna 0..5 */
void mostrar_mensagem(const char *msg);
void mostrar_vencedor(const Jogo *j);

#endif
