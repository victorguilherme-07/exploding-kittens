#include <stdio.h>
#include "src/logica.h"
#include "src/interface.h"

int main(void) {
    Jogo jogo;

    preparar_terminal();

    int qtd = ler_qtd_jogadores();
    ler_nomes(&jogo, qtd);
    int cartas = ler_cartas_iniciais(qtd - 1);
    iniciar_jogo(&jogo, qtd, cartas);

    while (!fim_de_jogo(&jogo)) {
        mostrar_placar(&jogo);
        int op = ler_opcao_turno();
        int ok = 1;

        switch (op) {
            case 1: ok = compra_segura(&jogo);    break;
            case 2: ok = bomba_desarmada(&jogo);  break;
            case 3: ok = bomba_explodiu(&jogo);   break;
            case 4: ok = pular(&jogo);            break;
            case 5: ok = atacar(&jogo);           break;
            case 0: return 0;
        }

        if (!ok)
            mostrar_mensagem("Jogada impossível com o estado atual do baralho. "
                             "Confira as contagens e tente de novo.");
    }

    mostrar_vencedor(&jogo);
    return 0;
}
