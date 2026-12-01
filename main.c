// main.c
// Programa principal: junta a interface (tela) com a logica (regras).

#include <stdio.h>
#include "src/logica.h"
#include "src/interface.h"

int main(void) {
    Jogo jogo;
    int qtd;
    int cartas;
    int opcao;
    int deuCerto;

    mostrar_logo();
    preparar_terminal();

    // 1) Cadastro inicial
    qtd = ler_qtd_jogadores();
    ler_nomes(&jogo, qtd);
    cartas = ler_cartas_iniciais(qtd - 1);
    iniciar_jogo(&jogo, qtd, cartas);

    // 2) Repete os turnos ate sobrar apenas um jogador vivo
    while (fim_de_jogo(&jogo) == 0) {
        mostrar_placar(&jogo);
        opcao = ler_opcao_turno();
        deuCerto = 1;

        // cada opcao do menu chama uma funcao da logica
        switch (opcao) {
            case 1:
                deuCerto = compra_segura(&jogo);
                break;
            case 2:
                deuCerto = bomba_desarmada(&jogo);
                break;
            case 3:
                deuCerto = bomba_explodiu(&jogo);
                break;
            case 4:
                deuCerto = pular(&jogo);
                break;
            case 5:
                deuCerto = atacar(&jogo);
                break;
            case 0:
                return 0;   // sai do programa
        }

        // se a jogada nao foi possivel, avisa o usuario
        if (deuCerto == 0) {
            mostrar_mensagem("Jogada impossível com o baralho atual. Confira as contagens.");
        }
    }

    // 3) Fim de jogo
    mostrar_vencedor(&jogo);
    return 0;
}
