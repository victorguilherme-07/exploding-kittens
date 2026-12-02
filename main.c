/**
 * @file main.c
 * @brief Programa principal: junta a interface (tela) com a lógica (regras).
 *
 * Como o jogo funciona: as cartas ficam na mesa (físicas). O programa
 * não sorteia nem guarda cartas. A cada turno, o jogador informa o que
 * aconteceu e o programa atualiza o placar: cartas e bombas restantes,
 * jogadores vivos, de quem é a vez e a chance de explodir.
 */

#include <stdio.h>
#include "src/logica.h"
#include "src/interface.h"

/**
 * @brief Ponto de entrada do programa.
 *
 * Executa o cadastro inicial, repete os turnos até sobrar apenas um
 * jogador vivo e anuncia o vencedor.
 *
 * @return 0 ao terminar a partida ou ao sair pelo menu.
 */
int main(void) {
    Jogo jogo;
    int qtd;
    int cartas;
    OpcaoTurno opcao;
    int deuCerto;

    preparar_terminal();

    /* 1) Cadastro inicial. */
    qtd = ler_qtd_jogadores();
    ler_nomes(&jogo, qtd);
    cartas = ler_cartas_iniciais(qtd - 1);
    iniciar_jogo(&jogo, qtd, cartas);

    /* 2) Repete os turnos até sobrar apenas um jogador vivo. */
    while (fim_de_jogo(&jogo) == 0) {
        mostrar_placar(&jogo);
        opcao = ler_opcao_turno();
        deuCerto = 1;

        /* Cada opção do menu chama uma função da lógica. */
        switch (opcao) {
            case OPCAO_COMPRA_SEGURA:
                deuCerto = compra_segura(&jogo);
                break;
            case OPCAO_BOMBA_DESARMADA:
                deuCerto = bomba_desarmada(&jogo);
                break;
            case OPCAO_BOMBA_EXPLODIU:
                deuCerto = bomba_explodiu(&jogo);
                break;
            case OPCAO_PULAR:
                deuCerto = pular(&jogo);
                break;
            case OPCAO_ATACAR:
                deuCerto = atacar(&jogo);
                break;
            case OPCAO_SAIR:
                return 0;  /* Sai do programa. */
        }

        /* Se a jogada não foi possível, avisa o usuário. */
        if (deuCerto == 0) {
            mostrar_mensagem("Jogada impossível com o baralho atual. Confira as contagens.");
        }
    }

    /* 3) Fim de jogo. */
    mostrar_vencedor(&jogo);
    return 0;
}
