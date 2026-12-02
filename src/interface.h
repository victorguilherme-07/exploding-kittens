// interface.h
// Tudo o que aparece na tela e o que o usuario digita

#ifndef INTERFACE_H
#define INTERFACE_H

#include "logica.h"

void mostrar_logo();
void preparar_terminal();
void limpar_tela();
void esperar_enter();

int ler_qtd_jogadores();
Jogo ler_nomes(Jogo jogo, int qtd);
int ler_cartas_iniciais(int bombas);

void mostrar_placar(Jogo jogo);
int ler_opcao_turno();
void mostrar_mensagem(char mensagem[]);
void mostrar_vencedor(Jogo jogo);

#endif
