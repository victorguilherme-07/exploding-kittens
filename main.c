// main.c
// Programa principal: junta a interface (tela) com a logica (regras).
//
// Como o jogo funciona: as cartas ficam na mesa (fisicas). O programa nao
// sorteia nem guarda cartas. A cada turno o jogador informa o que aconteceu
// e o programa atualiza o placar: cartas e bombas restantes, jogadores vivos,
// de quem e a vez e a chance de explodir.

#include <stdio.h>
#include "src/logica.h"
#include "src/interface.h"

int main() {
    Jogo jogo;
    int qtd;
    int cartas;
    int opcao;

    preparar_terminal();

    // 1) Cadastro inicial
    qtd = ler_qtd_jogadores();
    jogo = ler_nomes(jogo, qtd);
    cartas = ler_cartas_iniciais(qtd - 1);
    jogo = iniciar_jogo(jogo, qtd, cartas);

    // 2) Repete os turnos ate sobrar apenas um jogador vivo
    while (fim_de_jogo(jogo) == 0) {
        mostrar_placar(jogo);
        opcao = ler_opcao_turno();

        // cada opcao do menu chama uma funcao da logica
        if (opcao == 1) {
            jogo = compra_segura(jogo);
        } else if (opcao == 2) {
            jogo = bomba_desarmada(jogo);
        } else if (opcao == 3) {
            jogo = bomba_explodiu(jogo);
        } else if (opcao == 4) {
            jogo = pular(jogo);
        } else if (opcao == 5) {
            jogo = atacar(jogo);
        } else {
            return 0;   // opcao 0: sai do programa
        }

        // se a jogada nao foi possivel, avisa o usuario
        if (jogo.jogadaValida == 0) {
            mostrar_mensagem("Jogada impossível com o baralho atual. Confira as contagens.");
        }
    }

    // 3) Fim de jogo
    mostrar_vencedor(jogo);
    return 0;
}
