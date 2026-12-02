// interface.h
// Funcoes que mostram informacoes na tela e leem o que o usuario digita.

// Evita que o arquivo seja incluido duas vezes
#ifndef INTERFACE_H
#define INTERFACE_H

#include "logica.h"

void mostrar_logo();           // desenha a logo do jogo
void preparar_terminal();      // deixa o terminal pronto para mostrar acentos
void limpar_tela();            // limpa a tela
void esperar_enter();          // espera o usuario apertar ENTER

// Cadastro inicial da partida
int ler_qtd_jogadores();
Jogo ler_nomes(Jogo jogo, int qtd);
int ler_cartas_iniciais(int bombas);

// Mostra o placar do turno
void mostrar_placar(Jogo jogo);

// Mostra o menu e devolve a opcao escolhida (0 a 5)
int ler_opcao_turno();

// Mostra um aviso na tela
void mostrar_mensagem(char mensagem[]);

// Mostra o vencedor no fim do jogo
void mostrar_vencedor(Jogo jogo);

#endif
