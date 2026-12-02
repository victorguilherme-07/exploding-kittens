// interface.h
// Funcoes que mostram informacoes na tela e leem o que o usuario digita.

#ifndef INTERFACE_H
#define INTERFACE_H

#include "logica.h"

// Mostra o logo do jogo na tela
void mostrar_logo(void);

// Prepara o terminal para mostrar acentos (so faz algo no Windows)
void preparar_terminal(void);

// Limpa a tela
void limpar_tela(void);

// Espera o usuario apertar ENTER
void esperar_enter(void);

// Cadastro inicial do jogo
int ler_qtd_jogadores(void);
void ler_nomes(Jogo *jogo, int qtd);
int ler_cartas_iniciais(int bombas);

// Mostra o placar do turno e le a opcao escolhida (0 a 5)
void mostrar_placar(Jogo *jogo);
int ler_opcao_turno(void);

// Mostra um aviso na tela
void mostrar_mensagem(char mensagem[]);

// Mostra o vencedor no final
void mostrar_vencedor(Jogo *jogo);

#endif
