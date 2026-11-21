#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// ===================================================
// Constantes do jogo (evitando numeros magicos)
// ===================================================

// Tipos elementais
#define TIPO_FOGO 1
#define TIPO_AGUA 2
#define TIPO_PLANTA 3
#define TIPO_NORMAL 4
#define TIPO_ELETRICO 5
#define TIPO_PEDRA 6

// Pokemons iniciais
#define INICIAL_CHARMANDER 1
#define INICIAL_SQUIRTLE 2
#define INICIAL_BULBASAUR 3
#define HP_BASE 100
#define HP_BULBASAUR 110
#define ATAQUE_CHARMANDER 22
#define ATAQUE_SQUIRTLE 20
#define ATAQUE_BULBASAUR 19

// Itens e mochila
#define CURA_POCAO 40
#define POCOES_INICIAIS 3
#define POKEBOLAS_INICIAIS 6

// Progressao
#define NIVEL_EVOLUCAO 3
#define NIVEL_GINASIO 3
#define XP_POR_VITORIA 25
#define XP_POR_NIVEL 50
#define BONUS_HP_NIVEL 15
#define BONUS_ATAQUE_NIVEL 4
#define BONUS_HP_EVOLUCAO 15
#define BONUS_ATAQUE_EVOLUCAO 4

// Dano (variacao sorteada somada ao ataque)
#define VARIACAO_INVESTIDA 6
#define VARIACAO_ELEMENTAL 7
#define VARIACAO_INIMIGO 5

// Limites de tentativas de captura por batalha conforme a dificuldade
#define TENTATIVAS_FACIL 5
#define TENTATIVAS_MEDIO 3
#define TENTATIVAS_DIFICIL 2

// Captura e fuga (percentuais)
#define CHANCE_CAPTURA_MINIMA 25
#define CHANCE_CAPTURA_EXTRA 65
#define CHANCE_FUGA 75
#define BALANCADAS_POKEBOLA 3

// Interface
#define BLOCOS_BARRA_HP 10

// Identificadores dos Pokemons inimigos
#define ID_PIDGEY 1
#define ID_RATTATA 2
#define ID_CATERPIE 3
#define ID_GEODUDE 4
#define ID_POLIWAG 5
#define ID_PIKACHU 6
#define ID_ONIX 99

// Sorteio do mato alto (faixas acumuladas de 0 a 99)
#define LIMITE_SORTEIO_PIDGEY 22
#define LIMITE_SORTEIO_RATTATA 42
#define LIMITE_SORTEIO_CATERPIE 60
#define LIMITE_SORTEIO_GEODUDE 76
#define LIMITE_SORTEIO_POLIWAG 90

// Status dos Pokemons inimigos
#define HP_PIDGEY 55
#define ATAQUE_PIDGEY 12
#define HP_RATTATA 50
#define ATAQUE_RATTATA 14
#define HP_CATERPIE 48
#define ATAQUE_CATERPIE 11
#define HP_GEODUDE 62
#define ATAQUE_GEODUDE 15
#define HP_POLIWAG 56
#define ATAQUE_POLIWAG 13
#define HP_PIKACHU 68
#define ATAQUE_PIKACHU 17
#define HP_ONIX 135
#define ATAQUE_ONIX 22

// Constantes do sistema de pontuacao
#define PONTOS_INICIAIS 1000.0
#define PONTOS_CAPTURA 150.0
#define PONTOS_CAPTURA_RARO 300.0
#define PONTOS_VITORIA 75.5
#define PONTOS_GINASIO 500.0
#define PENALIDADE_DESMAIO 100.0
#define DIVISOR_PENALIDADE_FALHA 2.0
#define PONTOS_RANK_CAMPEAO 1800.0
#define PONTOS_RANK_ELITE 1200.0

int main() {
    // Inicializa a semente de numeros aleatorios
    srand(time(0));

    // ASCII Art de abertura
    printf("===================================================\n");
    printf("   ____  ____  _  __ _____ __  __  ____  _   _     \n");
    printf("  |  _ \\/ __ \\| |/ /| ____|  \\/  |/ __ \\| \\ | |    \n");
    printf("  | |_) | |  | | ' / |  _| | |\\/| | |  | |  \\| |    \n");
    printf("  |  __/| |__| | . \\ | |___| |  | | |__| | |\\  |    \n");
    printf("  |_|    \\____/|_|\\_\\|_____|_|  |_|\\____/|_| \\_|    \n");
    printf("             FIRE RED - TERMINAL EDITION           \n");
    printf("===================================================\n\n");

    // Escolha da dificuldade (ou opcao de sair) com validacao contra letras e numeros invalidos
    int dificuldade = 0;
    int maxTentativasCaptura = TENTATIVAS_MEDIO;

    while (dificuldade < 1 || dificuldade > 4) {
        printf("Escolha o nivel de dificuldade do treinador:\n");
        printf("(1) Facil   - %d tentativas de captura por batalha\n", TENTATIVAS_FACIL);
        printf("(2) Medio   - %d tentativas de captura por batalha\n", TENTATIVAS_MEDIO);
        printf("(3) Dificil - %d tentativas de captura por batalha\n", TENTATIVAS_DIFICIL);
        printf("(4) Sair\n");
        printf("Escolha: ");

        if (scanf("%d", &dificuldade) != 1) {
            while (getchar() != '\n');
            printf("\nEntrada invalida! Digite apenas numeros de 1 a 4.\n\n");
            continue;
        }

        if (dificuldade < 1 || dificuldade > 4) {
            printf("\nOpcao invalida! Digite 1, 2, 3 ou 4.\n\n");
            continue;
        }

        switch (dificuldade) {
            case 1:
                maxTentativasCaptura = TENTATIVAS_FACIL;
                printf("\nModo FACIL selecionado! Limite: %d Pokebolas por batalha.\n\n", maxTentativasCaptura);
                break;
            case 2:
                maxTentativasCaptura = TENTATIVAS_MEDIO;
                printf("\nModo MEDIO selecionado! Limite: %d Pokebolas por batalha.\n\n", maxTentativasCaptura);
                break;
            case 3:
                maxTentativasCaptura = TENTATIVAS_DIFICIL;
                printf("\nModo DIFICIL selecionado! Limite: %d Pokebolas por batalha.\n\n", maxTentativasCaptura);
                break;
            case 4:
                printf("\nSaindo do jogo... Ate a proxima!\n");
                return 0;
        }
    }

    // Variaveis do treinador e do Pokemon inicial
    int inicial = 0;
    int tipoJogador = 0;
    int hpJogador = HP_BASE;
    int hpMaxJogador = HP_BASE;
    int ataqueJogador = ATAQUE_SQUIRTLE;
    int nivel = 1;
    int xp = 0;
    int evoluido = 0;
    int insigniaRocha = 0;

    // Pontuacao decimal (double) e estatisticas da jornada
    double pontos = PONTOS_INICIAIS;
    int pokebolasArremessadas = 0;
    int desmaios = 0;

    // Mochila e contadores de captura (Pokedex)
    int pocoes = POCOES_INICIAIS;
    int pokebolas = POKEBOLAS_INICIAIS;
    int vitorias = 0;
    int capPidgey = 0;
    int capRattata = 0;
    int capCaterpie = 0;
    int capGeodude = 0;
    int capPoliwag = 0;
    int capPikachu = 0;
    int totalCapturados = 0;

    // Escolha do Pokemon inicial com protecao contra letras
    while (inicial < 1 || inicial > 3) {
        printf("Prof. Carvalho: Escolha o seu Pokemon inicial!\n");
        printf("(1) Charmander [Fogo]   - Forte contra Planta\n");
        printf("(2) Squirtle   [Agua]   - Forte contra Pedra\n");
        printf("(3) Bulbasaur  [Planta] - Forte contra Agua e Pedra\n");
        printf("Escolha: ");

        if (scanf("%d", &inicial) != 1) {
            while (getchar() != '\n');
            printf("\nEntrada invalida! Digite apenas numeros (1, 2 ou 3).\n\n");
            continue;
        }

        if (inicial < 1 || inicial > 3) {
            printf("\nOpcao invalida! Escolha 1, 2 ou 3.\n\n");
            continue;
        }

        switch (inicial) {
            case INICIAL_CHARMANDER:
                tipoJogador = TIPO_FOGO;
                ataqueJogador = ATAQUE_CHARMANDER;
                printf("\nVoce escolheu Charmander!\n\n");
                break;
            case INICIAL_SQUIRTLE:
                tipoJogador = TIPO_AGUA;
                ataqueJogador = ATAQUE_SQUIRTLE;
                printf("\nVoce escolheu Squirtle!\n\n");
                break;
            case INICIAL_BULBASAUR:
                tipoJogador = TIPO_PLANTA;
                ataqueJogador = ATAQUE_BULBASAUR;
                hpMaxJogador = HP_BULBASAUR;
                hpJogador = HP_BULBASAUR;
                printf("\nVoce escolheu Bulbasaur!\n\n");
                break;
        }
    }

    // Ciclo principal da aventura
    int jogando = 1;
    while (jogando) {
        totalCapturados = capPidgey + capRattata + capCaterpie + capGeodude + capPoliwag + capPikachu;

        printf("===================================================\n");
        // Exibe o nome atual considerando a evolucao
        printf("Parceiro: ");
        switch (inicial) {
            case INICIAL_CHARMANDER:
                if (evoluido) printf("Charmeleon [Fogo] ");
                else printf("Charmander [Fogo] ");
                break;
            case INICIAL_SQUIRTLE:
                if (evoluido) printf("Wartortle [Agua] ");
                else printf("Squirtle [Agua] ");
                break;
            case INICIAL_BULBASAUR:
                if (evoluido) printf("Ivysaur [Planta] ");
                else printf("Bulbasaur [Planta] ");
                break;
        }

        printf("| Nv.%d | HP: %d/%d\n", nivel, hpJogador, hpMaxJogador);
        printf("Mochila: %d Pocoes | %d Pokebolas | Capturados: %d\n", pocoes, pokebolas, totalCapturados);
        printf("Pontuacao: %.2f pts | Insignia da Rocha: ", pontos);
        if (insigniaRocha) printf("[CONQUISTADA]\n");
        else printf("[Pendente]\n");
        printf("===================================================\n");
        printf("(1) Entrar no mato alto (Procurar Pokemon)\n");
        printf("(2) Ir ao Centro Pokemon (Enfermeira Joy)\n");
        printf("(3) Ver Pokedex (Pokemons capturados)\n");
        printf("(4) Ginasio de Pewter (Desafiar Brock - Nv.%d+)\n", NIVEL_GINASIO);
        printf("(5) Encerrar aventura e ver pontuacao final\n");
        printf("O que deseja fazer? ");

        int opcaoMenu;
        if (scanf("%d", &opcaoMenu) != 1) {
            while (getchar() != '\n');
            printf("\nEntrada invalida! Digite apenas numeros de 1 a 5.\n\n");
            continue;
        }
        printf("\n");

        int iniciarBatalha = 0;
        int batalhaGinasio = 0;

        switch (opcaoMenu) {
            case 1:
                iniciarBatalha = 1;
                batalhaGinasio = 0;
                break;

            case 2: {
                printf("      _______      \n");
                printf("     /       \\     \n");
                printf("    |---(O)---|    CENTRO POKEMON\n");
                printf("     \\_______/     \n\n");
                printf("Enfermeira Joy: Ola, treinador! Bem-vindo ao Centro Pokemon!\n");
                printf("Enfermeira Joy: Deseja que eu cure todos os seus Pokemons e reabasteca sua mochila?\n");

                int escolhaJoy = 0;
                while (escolhaJoy != 1 && escolhaJoy != 2) {
                    printf("(1) Sim, curar todos os Pokemons\n");
                    printf("(2) Desistir e voltar ao menu anterior\n");
                    printf("Escolha: ");

                    if (scanf("%d", &escolhaJoy) != 1) {
                        while (getchar() != '\n');
                        printf("\nEntrada invalida! Digite 1 para curar ou 2 para voltar.\n\n");
                        continue;
                    }

                    if (escolhaJoy == 1) {
                        printf("\nEnfermeira Joy: Aguarde um instante...\n");
                        printf("* Plim! Plim! Pli-plim! *\n");
                        hpJogador = hpMaxJogador;
                        pocoes = POCOES_INICIAIS;
                        pokebolas = POKEBOLAS_INICIAIS;
                        printf("Enfermeira Joy: Obrigada por esperar! Seus Pokemons estao 100%% recuperados!\n");
                        printf("Enfermeira Joy: Esperamos ve-lo novamente!\n\n");
                    } else if (escolhaJoy == 2) {
                        printf("\nEnfermeira Joy: Tudo bem! Volte sempre que precisar. Boa sorte!\n\n");
                    } else {
                        printf("\nOpcao invalida! Digite 1 para curar ou 2 para voltar.\n\n");
                    }
                }
                break;
            }

            case 3:
                printf("================ SUA POKEDEX ================\n");
                printf("Parceiro atual:      ");
                switch (inicial) {
                    case INICIAL_CHARMANDER:
                        if (evoluido) printf("Charmeleon");
                        else printf("Charmander");
                        break;
                    case INICIAL_SQUIRTLE:
                        if (evoluido) printf("Wartortle");
                        else printf("Squirtle");
                        break;
                    case INICIAL_BULBASAUR:
                        if (evoluido) printf("Ivysaur");
                        else printf("Bulbasaur");
                        break;
                }
                printf(" (Nv.%d)\n", nivel);
                printf("---------------------------------------------\n");
                printf("Pidgey capturados:   %d\n", capPidgey);
                printf("Rattata capturados:  %d\n", capRattata);
                printf("Caterpie capturados: %d\n", capCaterpie);
                printf("Geodude capturados:  %d\n", capGeodude);
                printf("Poliwag capturados:  %d\n", capPoliwag);
                printf("Pikachu capturados:  %d\n", capPikachu);
                printf("---------------------------------------------\n");
                printf("Total capturados:    %d\n", totalCapturados);
                printf("Batalhas vencidas:   %d\n", vitorias);
                printf("=============================================\n\n");
                break;

            case 4:
                if (insigniaRocha) {
                    printf("Voce ja derrotou o Lider Brock e conquistou a Insignia da Rocha!\n\n");
                    continue;
                }
                if (nivel < NIVEL_GINASIO) {
                    printf("Seguranca do Ginasio: Voce precisa estar no Nivel %d para desafiar o Brock!\n", NIVEL_GINASIO);
                    printf("Treine mais no mato alto (Nivel atual: %d).\n\n", nivel);
                    continue;
                }
                iniciarBatalha = 1;
                batalhaGinasio = 1;
                break;

            case 5:
                jogando = 0;
                break;

            default:
                printf("Opcao invalida! Escolha entre 1 e 5.\n\n");
                break;
        }

        // Bloco unificado de batalha (Mato Alto ou Lider de Ginasio)
        if (iniciarBatalha) {
            int idInimigo = 0;
            int tipoInimigo = 0;
            int hpInimigo = 0;
            int hpMaxInimigo = 0;
            int ataqueInimigo = 0;

            if (batalhaGinasio) {
                printf("===================================================\n");
                printf("  GINASIO DE PEWTER - LIDER BROCK DESAFIADO!       \n");
                printf("===================================================\n");
                printf("Brock: Minha defesa solida como rocha nao vai cair!\n");
                printf("Brock enviou ONIX [Tipo: Pedra]!\n");

                idInimigo = ID_ONIX;
                tipoInimigo = TIPO_PEDRA;
                hpMaxInimigo = HP_ONIX;
                ataqueInimigo = ATAQUE_ONIX;
            } else {
                // Sorteia entre 6 especies selvagens no mato alto
                int sorteio = rand() % 100;

                if (sorteio < LIMITE_SORTEIO_PIDGEY) {
                    idInimigo = ID_PIDGEY;
                    tipoInimigo = TIPO_NORMAL;
                    hpMaxInimigo = HP_PIDGEY;
                    ataqueInimigo = ATAQUE_PIDGEY;
                    printf("Um PIDGEY selvagem [Normal] apareceu!\n");
                } else if (sorteio < LIMITE_SORTEIO_RATTATA) {
                    idInimigo = ID_RATTATA;
                    tipoInimigo = TIPO_NORMAL;
                    hpMaxInimigo = HP_RATTATA;
                    ataqueInimigo = ATAQUE_RATTATA;
                    printf("Um RATTATA selvagem [Normal] apareceu!\n");
                } else if (sorteio < LIMITE_SORTEIO_CATERPIE) {
                    idInimigo = ID_CATERPIE;
                    tipoInimigo = TIPO_PLANTA;
                    hpMaxInimigo = HP_CATERPIE;
                    ataqueInimigo = ATAQUE_CATERPIE;
                    printf("Um CATERPIE selvagem [Planta] apareceu!\n");
                } else if (sorteio < LIMITE_SORTEIO_GEODUDE) {
                    idInimigo = ID_GEODUDE;
                    tipoInimigo = TIPO_PEDRA;
                    hpMaxInimigo = HP_GEODUDE;
                    ataqueInimigo = ATAQUE_GEODUDE;
                    printf("Um GEODUDE selvagem [Pedra] apareceu!\n");
                } else if (sorteio < LIMITE_SORTEIO_POLIWAG) {
                    idInimigo = ID_POLIWAG;
                    tipoInimigo = TIPO_AGUA;
                    hpMaxInimigo = HP_POLIWAG;
                    ataqueInimigo = ATAQUE_POLIWAG;
                    printf("Um POLIWAG selvagem [Agua] apareceu!\n");
                } else {
                    idInimigo = ID_PIKACHU; // Raro
                    tipoInimigo = TIPO_ELETRICO;
                    hpMaxInimigo = HP_PIKACHU;
                    ataqueInimigo = ATAQUE_PIKACHU;
                    printf("RARO! Um PIKACHU selvagem [Eletrico] apareceu!\n");
                }
            }

            hpInimigo = hpMaxInimigo;
            int tentativasCaptura = 0;
            int emBatalha = 1;

            // Ciclo de turnos da batalha
            while (emBatalha && hpJogador > 0 && hpInimigo > 0) {
                // Quanto menor o HP do inimigo, maior a chance de captura
                int chance = CHANCE_CAPTURA_MINIMA + ((hpMaxInimigo - hpInimigo) * CHANCE_CAPTURA_EXTRA) / hpMaxInimigo;

                // Desenha barra de HP do inimigo com laco for
                int blocosInimigo = (hpInimigo * BLOCOS_BARRA_HP) / hpMaxInimigo;
                if (hpInimigo > 0 && blocosInimigo == 0) blocosInimigo = 1;

                printf("\nInimigo HP: [");
                for (int b = 1; b <= BLOCOS_BARRA_HP; b++) {
                    if (b <= blocosInimigo) printf("#");
                    else printf("-");
                }
                printf("] %d/%d\n", hpInimigo, hpMaxInimigo);

                // Desenha barra de HP do jogador com laco for
                int blocosJogador = (hpJogador * BLOCOS_BARRA_HP) / hpMaxJogador;
                if (hpJogador > 0 && blocosJogador == 0) blocosJogador = 1;

                printf("Seu HP:     [");
                for (int b = 1; b <= BLOCOS_BARRA_HP; b++) {
                    if (b <= blocosJogador) printf("#");
                    else printf("-");
                }
                printf("] %d/%d\n", hpJogador, hpMaxJogador);

                if (!batalhaGinasio) {
                    int tentativasRestantes = maxTentativasCaptura - tentativasCaptura;
                    printf("Tentativas de captura restantes nesta batalha: %d/%d\n", tentativasRestantes, maxTentativasCaptura);
                    printf("Chance de captura agora: %d%%\n", chance);
                }

                printf("(1) Investida (Normal)   (2) Golpe Elemental\n");
                printf("(3) Usar Pocao           (4) Arremessar Pokebola\n");
                printf("(5) Fugir\n");
                printf("Sua acao: ");

                int acao;
                if (scanf("%d", &acao) != 1) {
                    while (getchar() != '\n');
                    printf("\nEntrada invalida! Digite apenas numeros de 1 a 5.\n");
                    continue;
                }

                switch (acao) {
                    case 1: {
                        int dano = ataqueJogador + (rand() % VARIACAO_INVESTIDA);
                        if (tipoInimigo == TIPO_PEDRA) {
                            dano = dano / 2;
                            printf("Ataque normal pouco efetivo contra Pedra! Causou %d de dano.\n", dano);
                        } else {
                            printf("Voce usou Investida e causou %d de dano!\n", dano);
                        }
                        hpInimigo = hpInimigo - dano;
                        break;
                    }

                    case 2: {
                        int dano = ataqueJogador + (rand() % VARIACAO_ELEMENTAL);

                        // Verifica vantagens e desvantagens elementais
                        int superEfetivo =
                            (tipoJogador == TIPO_FOGO && tipoInimigo == TIPO_PLANTA) ||
                            (tipoJogador == TIPO_AGUA && tipoInimigo == TIPO_PEDRA) ||
                            (tipoJogador == TIPO_PLANTA && (tipoInimigo == TIPO_AGUA || tipoInimigo == TIPO_PEDRA));

                        int poucoEfetivo =
                            (tipoJogador == TIPO_FOGO && (tipoInimigo == TIPO_AGUA || tipoInimigo == TIPO_PEDRA)) ||
                            (tipoJogador == TIPO_AGUA && (tipoInimigo == TIPO_PLANTA || tipoInimigo == TIPO_AGUA)) ||
                            (tipoJogador == TIPO_PLANTA && (tipoInimigo == TIPO_FOGO || tipoInimigo == TIPO_PLANTA));

                        if (superEfetivo) {
                            dano = dano * 2;
                            printf("Foi SUPER EFETIVO! Causou %d de dano!\n", dano);
                        } else if (poucoEfetivo) {
                            dano = dano / 2;
                            printf("Nao foi muito efetivo... Causou %d de dano.\n", dano);
                        } else {
                            printf("Golpe elemental causou %d de dano!\n", dano);
                        }
                        hpInimigo = hpInimigo - dano;
                        break;
                    }

                    case 3:
                        if (pocoes <= 0) {
                            printf("Voce nao tem mais Pocoes!\n");
                            continue;
                        }
                        if (hpJogador == hpMaxJogador) {
                            printf("Seu HP ja esta cheio! A Pocao nao foi usada.\n");
                            continue;
                        }

                        pocoes--;
                        hpJogador = hpJogador + CURA_POCAO;
                        if (hpJogador > hpMaxJogador) {
                            hpJogador = hpMaxJogador;
                        }
                        printf("Voce usou uma Pocao! HP atual: %d/%d\n", hpJogador, hpMaxJogador);
                        break;

                    case 4: {
                        if (batalhaGinasio) {
                            printf("Brock bloqueou a Pokebola! Voce nao pode capturar o Pokemon de um Lider!\n");
                            continue;
                        }
                        if (pokebolas <= 0) {
                            printf("Voce nao tem mais Pokebolas na mochila!\n");
                            continue;
                        }

                        // Contabiliza a tentativa de captura neste encontro
                        tentativasCaptura++;
                        pokebolasArremessadas++;
                        pokebolas--;

                        printf("\n-> Tentativa de captura %d de %d!\n", tentativasCaptura, maxTentativasCaptura);
                        printf("    .---.   \n");
                        printf("   /  _  \\  Voce arremessou uma Pokebola!\n");
                        printf("  |==(_)==| \n");
                        printf("   \\_____/  \n");

                        // Simula as balancadas da Pokebola com for
                        for (int i = 1; i <= BALANCADAS_POKEBOLA; i++) {
                            printf("... balancou (%d)\n", i);
                        }

                        int tentativa = rand() % 100;

                        if (tentativa < chance) {
                            printf("\n***************************************************\n");
                            printf("  VOCE CONSEGUIU! GOTCHA!                          \n");
                            printf("  Pokemon capturado na %da tentativa!              \n", tentativasCaptura);
                            printf("***************************************************\n");

                            double pontosCaptura = PONTOS_CAPTURA;

                            switch (idInimigo) {
                                case ID_PIDGEY:
                                    capPidgey++;
                                    break;
                                case ID_RATTATA:
                                    capRattata++;
                                    break;
                                case ID_CATERPIE:
                                    capCaterpie++;
                                    break;
                                case ID_GEODUDE:
                                    capGeodude++;
                                    break;
                                case ID_POLIWAG:
                                    capPoliwag++;
                                    break;
                                case ID_PIKACHU:
                                    capPikachu++;
                                    pontosCaptura = PONTOS_CAPTURA_RARO;
                                    break;
                            }

                            pontos = pontos + pontosCaptura;
                            if (idInimigo == ID_PIKACHU) {
                                printf("+%.2f pontos pela captura de um Pokemon RARO!\n\n", pontosCaptura);
                            } else {
                                printf("+%.2f pontos pela captura!\n\n", pontosCaptura);
                            }

                            emBatalha = 0;
                        } else {
                            // Calcula perda de pontos proporcional ao HP restante do inimigo
                            double pontosPerdidos = abs(hpInimigo) / DIVISOR_PENALIDADE_FALHA;
                            pontos = pontos - pontosPerdidos;

                            printf("Ah nao! O Pokemon escapou da Pokebola! (-%.2f pontos)\n", pontosPerdidos);

                            // Verifica se atingiu o limite de arremessos da batalha
                            if (tentativasCaptura >= maxTentativasCaptura) {
                                printf("Limite de %d tentativas atingido! O Pokemon selvagem se assustou e fugiu!\n\n", maxTentativasCaptura);
                                emBatalha = 0;
                            }
                        }
                        break;
                    }

                    case 5: {
                        if (batalhaGinasio) {
                            printf("Voce desistiu do desafio de ginasio e saiu de Pewter.\n\n");
                            emBatalha = 0;
                        } else {
                            int chanceFuga = rand() % 100;
                            if (chanceFuga < CHANCE_FUGA) {
                                printf("Voce escapou em seguranca!\n\n");
                                emBatalha = 0;
                            } else {
                                printf("Nao conseguiu fugir!\n");
                            }
                        }
                        break;
                    }

                    default:
                        printf("Comando invalido! Escolha entre 1 e 5.\n");
                        continue;
                }

                // Verifica se o inimigo foi derrotado
                if (emBatalha && hpInimigo <= 0) {
                    vitorias++;
                    xp = xp + XP_POR_VITORIA;

                    if (batalhaGinasio) {
                        insigniaRocha = 1;
                        pontos = pontos + PONTOS_GINASIO;
                        printf("\n***************************************************\n");
                        printf("  VOCE CONSEGUIU! LIDER BROCK DERROTADO!           \n");
                        printf("      /\\                                           \n");
                        printf("     /  \\   VOCE RECEBEU A INSIGNIA DA ROCHA!      \n");
                        printf("     \\  /   +%.2f pontos de honra!               \n", PONTOS_GINASIO);
                        printf("      \\/                                           \n");
                        printf("***************************************************\n");
                    } else {
                        pontos = pontos + PONTOS_VITORIA;
                        printf("\n***************************************************\n");
                        printf("  VOCE CONSEGUIU!                                  \n");
                        printf("  O Pokemon selvagem foi derrotado!                \n");
                        printf("***************************************************\n");
                        printf("+%.2f pontos pela vitoria!\n", PONTOS_VITORIA);
                    }

                    // Verifica subida de nivel e evolucao
                    if (xp >= nivel * XP_POR_NIVEL) {
                        nivel++;
                        hpMaxJogador = hpMaxJogador + BONUS_HP_NIVEL;
                        ataqueJogador = ataqueJogador + BONUS_ATAQUE_NIVEL;
                        hpJogador = hpMaxJogador;
                        printf("\nSUBIU DE NIVEL! Agora esta no Nivel %d (HP Max: %d | Ataque: %d)!\n", nivel, hpMaxJogador, ataqueJogador);

                        if (nivel == NIVEL_EVOLUCAO && !evoluido) {
                            evoluido = 1;
                            hpMaxJogador = hpMaxJogador + BONUS_HP_EVOLUCAO;
                            ataqueJogador = ataqueJogador + BONUS_ATAQUE_EVOLUCAO;
                            hpJogador = hpMaxJogador;

                            printf("\n* * * O QUE? SEU POKEMON ESTA EVOLUINDO! * * *\n");
                            switch (inicial) {
                                case INICIAL_CHARMANDER:
                                    printf("Parabens! Seu Charmander evoluiu para CHARMELEON!\n");
                                    break;
                                case INICIAL_SQUIRTLE:
                                    printf("Parabens! Seu Squirtle evoluiu para WARTORTLE!\n");
                                    break;
                                case INICIAL_BULBASAUR:
                                    printf("Parabens! Seu Bulbasaur evoluiu para IVYSAUR!\n");
                                    break;
                            }
                            printf("Status evoluido -> HP Max: %d | Ataque: %d!\n", hpMaxJogador, ataqueJogador);
                        }
                    }
                    printf("\n");

                    emBatalha = 0;
                }

                // Turno do Pokemon inimigo
                if (emBatalha && hpInimigo > 0) {
                    int danoInimigo = ataqueInimigo + (rand() % VARIACAO_INIMIGO);
                    int vantInimigo =
                        (tipoInimigo == TIPO_ELETRICO && tipoJogador == TIPO_AGUA) ||
                        (tipoInimigo == TIPO_AGUA && tipoJogador == TIPO_FOGO) ||
                        (tipoInimigo == TIPO_PLANTA && tipoJogador == TIPO_AGUA);

                    if (vantInimigo) {
                        danoInimigo = danoInimigo * 2;
                        printf("O ataque inimigo foi SUPER EFETIVO! Voce perdeu %d de HP!\n", danoInimigo);
                    } else {
                        printf("O Pokemon inimigo atacou e causou %d de dano!\n", danoInimigo);
                    }

                    hpJogador = hpJogador - danoInimigo;

                    if (hpJogador <= 0) {
                        hpJogador = 0;
                        desmaios++;
                        pontos = pontos - PENALIDADE_DESMAIO;

                        printf("\n    \\|/          \\|/    \n");
                        printf("   @~/,. \\~@   @~/,. \\~@  \n");
                        printf("  /_(\\_/ )_\\ /_(\\_/ )_\\ \n");
                        printf("    \\_U_/        \\_U_/    \n");
                        printf("\nSeu Pokemon desmaiou! (-%.2f pontos)\n", PENALIDADE_DESMAIO);
                        printf("Voce correu para o Centro Pokemon...\n\n");
                        hpJogador = hpMaxJogador / 2;
                        emBatalha = 0;
                    }
                }
            }
        }
    }

    // Atualiza o total de capturados antes do relatorio final
    totalCapturados = capPidgey + capRattata + capCaterpie + capGeodude + capPoliwag + capPikachu;

    if (pontos < 0.0) {
        pontos = 0.0;
    }

    // Uso de casting explicito (double) para calcular aproveitamento
    double aproveitamento = 0.0;
    if (pokebolasArremessadas > 0) {
        aproveitamento = ((double)totalCapturados / (double)pokebolasArremessadas) * 100.0;
    }

    printf("===================================================\n");
    printf("              FIM DE JOGO - RELATORIO              \n");
    printf("===================================================\n");
    printf("Nivel alcancado:        %d\n", nivel);
    printf("Insignia da Rocha:      ");
    if (insigniaRocha) printf("Sim\n");
    else printf("Nao\n");
    printf("Batalhas vencidas:      %d\n", vitorias);
    printf("Pokemons capturados:    %d\n", totalCapturados);
    printf("Pokebolas usadas:       %d\n", pokebolasArremessadas);
    printf("Desmaios sofridos:      %d\n", desmaios);
    printf("Taxa de captura:        %.2f%%\n", aproveitamento);
    printf("---------------------------------------------------\n");
    printf("Voce fez %.2f pontos. Ate a proxima!\n", pontos);

    if (pontos >= PONTOS_RANK_CAMPEAO && insigniaRocha) {
        printf("Classificacao: CAMPEAO DA LIGA POKEMON!\n");
    } else if (pontos >= PONTOS_RANK_ELITE) {
        printf("Classificacao: TREINADOR DE ELITE!\n");
    } else {
        printf("Classificacao: TREINADOR INICIANTE!\n");
    }
    printf("===================================================\n");

    return 0;
}