# exploding-kittens

# 💣 Exploding Kittens | CaTI's - Sistema de Controle em C

Projeto desenvolvido para o curso de **Análise e Desenvolvimento de Sistemas (IFPR)**.

Este programa é uma adaptação **híbrida** do jogo de cartas *Exploding Kittens*: as cartas continuam **físicas**, na mesa, e o programa funciona como o **mestre do jogo**, controlando vidas, bombas, turnos e a chance de explodir. Roda totalmente no terminal, sem interface gráfica.

---

## 🎯 Objetivo

Facilitar o jogo com cartas físicas, deixando para o sistema o que é mais fácil de errar ou esquecer:

- quem ainda está vivo e de quem é a vez;
- quantas cartas e quantas bombas restam no baralho;
- quantos turnos o jogador atual ainda precisa jogar (efeito do **Atacar**);
- a probabilidade de explodir na próxima compra.

---

## ⚙️ Funcionalidades

- Cadastro de **3 a 5 jogadores** (jogando no mesmo computador, em turnos)
- Cálculo automático do número de bombas (`jogadores - 1`)
- Controle de turnos, pulando jogadores eliminados
- Registro dos eventos do turno:
  - compra de carta segura
  - bomba comprada e desarmada
  - bomba comprada e explosão (jogador eliminado)
  - carta **Pular**
  - carta **Atacar** (próximo jogador joga 2 turnos)
- Exibição da **chance de explodir** a cada turno
- Anúncio do **vencedor** quando resta apenas um jogador vivo

> Cartas como *Ver o futuro* e *Embaralhar* não alteram nenhum valor controlado pelo sistema, então não precisam ser registradas.

---

## 🃏 Regras adotadas

| Carta | Efeito |
|---|---|
| **Gatinho Explosivo** | Quem compra é eliminado, a menos que tenha um Desarmar |
| **Desarmar** | Salva da explosão; a bomba volta ao baralho |
| **Pular** | Termina o turno sem comprar carta |
| **Atacar** | Termina o turno sem comprar; o próximo jogador joga 2 turnos |
| **Embaralhar** | Embaralha o baralho (apenas na mesa) |
| **Ver o futuro** | Mostra as 3 primeiras cartas (apenas na mesa) |

**Turno básico:** o jogador joga quantas cartas quiser (ou nenhuma) e depois compra uma carta, o que encerra o turno. O último jogador vivo vence.

---

## 📁 Estrutura do projeto

```
exploding-kittens/
├── main.c            # programa principal (junta a interface com a lógica)
├── Makefile          # facilita a compilação
└── src/
    ├── logica.h / logica.c       # regras: turnos, bombas, Atacar e chance de explodir
    └── interface.h / interface.c # tela e leitura do que o usuário digita
```

O código foi desenvolvido por partes, em branches:

| Branch | Conteúdo |
|---|---|
| `feat/logica` | regras do jogo (`logica.h` e `logica.c`) |
| `feat/interface` | tela e entrada de dados (`interface.h` e `interface.c`) |
| `feat/main-loop` | programa principal e `Makefile` |
| `docs/comentarios-logica` | Padronização dos comentários da lógica no estilo Doxygen |
| `docs/comentarios-interface` | Padronização dos comentários da interface no estilo Doxygen |
| `docs/comentarios-main` | Padronização dos comentários do programa principal no estilo Doxygen |
| `fix/logo-duplicada` | Remoção de uma chamada duplicada da função `mostrar_logo()` |
| `chore/ignora-executaveis` | Criação do `.gitignore` e remoção do executável do controle de versão |


As alterações foram integradas à branch principal (`main`) por meio de Pull Requests.
---

## 🔧 Como compilar e rodar

É preciso ter um compilador C (por exemplo, o **gcc**) instalado.

```
gcc -Wall -Wextra -std=c99 -o kittens main.c src/logica.c src/interface.c
```

Ou, se o `make` estiver instalado:

```
make
```

Para executar:

- Windows: `kittens.exe`
- Linux/macOS: `./kittens`

---

## 🕹️ Como usar

1. Informe a quantidade de jogadores, os nomes (sem espaços) e quantas cartas há no baralho no início.
2. Jogue normalmente com as cartas físicas.
3. No fim de cada turno, informe ao programa como ele terminou:

```
Vez de: Nome  (turnos restantes: 1)
Cartas: 12 | Bombas: 2 | Chance de explodir: 16,7%

Como terminou o turno?
1 - Comprei carta (segura)
2 - Comprei bomba e desarmei
3 - Comprei bomba e explodi
4 - Pulei
5 - Ataquei
```

4. O programa atualiza o placar e passa a vez automaticamente.
5. Quando só restar um jogador, o vencedor é anunciado.

---

## ⚠️ Limitações

- O sistema **confia nas informações digitadas** pelos jogadores; se alguém registrar um evento errado, o placar fica desatualizado.
- As cartas **não são representadas digitalmente**, então o programa não verifica se o jogador realmente possuía a carta que usou.
- Não há bots, pois o jogo depende das cartas físicas.

---

## 🚀 Possíveis melhorias

- Opção de **desfazer a última jogada**
- Suporte às cartas *Favor* e *Não!*
- Versão totalmente digital, com baralho no código e bots

---

## 📚 Informações acadêmicas

- **Instituição:** Instituto Federal do Paraná (IFPR)
- **Curso:** Análise e Desenvolvimento de Sistemas
- **Professor(a):** [Guilherme Akira Demenech Mori]
- **Ano/Semestre:** [1 ano/2 semestre]


