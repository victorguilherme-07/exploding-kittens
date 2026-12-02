// main.c
// As cartas ficam na mesa. O programa so controla turnos, vidas, bombas
// e a chance de explodir.

#include <stdio.h>
#include "src/logica.h"
#include "src/interface.h"

int main() {
    int qtd;
    int cartas;
    int opcao;
    int deuCerto;

    preparar_terminal();

    qtd = ler_qtd_jogadores();
    ler_nomes(qtd);
    cartas = ler_cartas_iniciais(qtd - 1);
    iniciar_jogo(qtd, cartas);

    // repete os turnos ate sobrar um jogador vivo
    while (fim_de_jogo() == 0) {
        mostrar_placar();
        opcao = ler_opcao_turno();
        deuCerto = 1;

        if (opcao == 1) {
            deuCerto = compra_segura();
        } else if (opcao == 2) {
            deuCerto = bomba_desarmada();
        } else if (opcao == 3) {
            deuCerto = bomba_explodiu();
        } else if (opcao == 4) {
            deuCerto = pular();
        } else if (opcao == 5) {
            deuCerto = atacar();
        } else {
            return 0;
        }

        if (deuCerto == 0) {
            mostrar_mensagem("Jogada impossível com o baralho atual.");
        }
    }

    mostrar_vencedor();
    return 0;
}
