// main.c
// As cartas ficam na mesa. O programa so controla turnos, vidas, bombas
// e a chance de explodir.

#include <stdio.h>
#include "src/logica.h"
#include "src/interface.h"

int main() {
    Jogo jogo;
    int qtd;
    int cartas;
    int opcao;

    preparar_terminal();

    qtd = ler_qtd_jogadores();
    jogo = ler_nomes(jogo, qtd);
    cartas = ler_cartas_iniciais(qtd - 1);
    jogo = iniciar_jogo(jogo, qtd, cartas);

    // repete os turnos ate sobrar um jogador vivo
    while (fim_de_jogo(jogo) == 0) {
        mostrar_placar(jogo);
        opcao = ler_opcao_turno();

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
            return 0;
        }

        if (jogo.jogadaValida == 0) {
            mostrar_mensagem("Jogada impossível com o baralho atual.");
        }
    }

    mostrar_vencedor(jogo);
    return 0;
}
