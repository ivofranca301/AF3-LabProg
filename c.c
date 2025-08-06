#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <locale.h>
#include <windows.h> // Para Sleep

#define LARGURA_PLANO 80
#define ALTURA_PLANO 25

// Códigos ANSI para cores
const char *coresANSI[] = {
    "\033[0m",    // Cor padrão
    "\033[31m",   // Vermelho
    "\033[32m",   // Verde
    "\033[33m",   // Amarelo
    "\033[34m",   // Azul
    "\033[35m",   // Magenta
    "\033[36m"    // Ciano
};

const char *nomeCores[] = {
    "Nenhuma", "Vermelho", "Verde", "Amarelo", "Azul", "Magenta", "Ciano"
};

typedef struct {
    int x;
    int y;
    int largura;
    int altura;
    int cor;
} Retangulo;

bool retangulosInterceptam(Retangulo *r1, Retangulo *r2) {
    if (r1->x + r1->largura <= r2->x || r2->x + r2->largura <= r1->x) return false;
    if (r1->y + r1->altura <= r2->y || r2->y + r2->altura <= r1->y) return false;
    return true;
}

bool dentroDosLimites(Retangulo *r) {
    return !(r->x < 0 || r->y < 0 || r->x + r->largura > LARGURA_PLANO || r->y + r->altura > ALTURA_PLANO);
}

void imprimirGrelha(Retangulo retangulos[], int n, bool mostrarLimites) {
    int plano[ALTURA_PLANO][LARGURA_PLANO] = {0};

    for (int k = 0; k < n; ++k) {
        Retangulo *r = &retangulos[k];
        for (int yi = r->y; yi < r->y + r->altura; ++yi) {
            for (int xj = r->x; xj < r->x + r->largura; ++xj) {
                if (yi >= 0 && yi < ALTURA_PLANO && xj >= 0 && xj < LARGURA_PLANO)
                    plano[yi][xj] = r->cor;
            }
        }
    }

    if (mostrarLimites) {
        printf("    ");
        for (int j = 0; j < LARGURA_PLANO; j += 10) printf("%-10d", j);
        printf("\n");
    }

    for (int i = 0; i < ALTURA_PLANO; ++i) {
        if (mostrarLimites) printf("%2d |", i);
        for (int j = 0; j < LARGURA_PLANO; ++j) {
            if (plano[i][j] == 0)
                printf(".");
            else
                printf("%sX\033[0m", coresANSI[plano[i][j]]);
        }
        putchar('\n');
    }

    if (mostrarLimites) {
        printf("X máximo: %d\n", LARGURA_PLANO);
        printf("Y máximo: %d\n", ALTURA_PLANO);
    }
}

void esperarEnter() {
    int ch;
    // Limpar qualquer lixo que tenha ficado no buffer
    while ((ch = getchar()) != '\n' && ch != EOF);

    printf("\nPrima ENTER para continuar...");
    fflush(stdout); // força o printf a ser mostrado imediatamente

    // Agora, esperar um ENTER válido
    while ((ch = getchar()) != '\n' && ch != EOF);
}

void aplicarGravidadeAnimada(Retangulo retangulos[], int n) {
    bool algumCaiu;
    do {
        algumCaiu = false;
        for (int i = 0; i < n; ++i) {
            Retangulo *r = &retangulos[i];
            if (r->y + r->altura >= ALTURA_PLANO) continue; // já no chão
            bool colisao = false;
            for (int j = 0; j < n; ++j) {
                if (i == j) continue;
                Retangulo teste = *r;
                teste.y += 1; // tenta descer 1
                if (retangulosInterceptam(&teste, &retangulos[j])) {
                    colisao = true;
                    break;
                }
            }
            if (!colisao && r->y + r->altura < ALTURA_PLANO) {
                r->y += 1; // desce 1 linha
                algumCaiu = true;
            }
        }
        if (algumCaiu) {
            system("cls");
            imprimirGrelha(retangulos, n, true);
            Sleep(300); // pausa para ver movimento
        }
    } while (algumCaiu);
}

void mostrarCoresDisponiveis(bool disponiveis[]) {
    printf("Cores disponíveis: ");
    for (int i = 1; i <= 6; ++i) {
        if (disponiveis[i])
            printf("%d-%s  ", i, nomeCores[i]);
    }
    printf("\n");
}

bool verificaColisaoComExistentes(Retangulo retangulos[], int n, Retangulo *novo) {
    for (int i = 0; i < n; ++i) {
        if (retangulosInterceptam(&retangulos[i], novo)) return true;
    }
    return false;
}

void testeAutomaticoE1() {
    int n_total = 3;
    Retangulo lista_retangulos[3] = {
        {1, 3, 12, 5, 1},    // Vermelho
        {9, 6, 11, 3, 2},    // Verde
        {18, 10, 6, 3, 3}    // Amarelo
    };

    int n_atual = 0;
    Retangulo *retangulos = NULL;

    system("cls");
    printf("\nPlano de trabalho vazio:\n");
    imprimirGrelha(NULL, 0, true);
    esperarEnter();

    for (int i = 0; i < n_total; ++i) {
        n_atual++;
        retangulos = realloc(retangulos, n_atual * sizeof(Retangulo));
        if (!retangulos) {
            printf("Erro: Memória insuficiente.\n");
            return;
        }
        retangulos[n_atual - 1] = lista_retangulos[i];

        system("cls");
        printf("\nNovo retângulo %d criado. Estado atual:\n", i + 1);
        imprimirGrelha(retangulos, n_atual, true);
        esperarEnter();

        printf("\nAplicando gravidade ao retângulo %d:\n", i + 1);
        aplicarGravidadeAnimada(retangulos, n_atual);

        Sleep(300); // Pequena pausa depois de cair
    }

    printf("\nEstado final após todos os retângulos caírem:\n");
    imprimirGrelha(retangulos, n_atual, true);

    free(retangulos);
    esperarEnter();
}

int main() {
    setlocale(LC_ALL, "");
    int opcao;

    do {
        system("cls");
        printf("\nMenu:\n\n");
        printf("1. Criar 3 retângulos manualmente\n\n");
        printf("2. Executar teste automático (Exemplo E1)\n\n");
        printf("0. Sair\n\n");
        printf("Opção: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
            int n = 3;
            Retangulo *retangulos = malloc(n * sizeof(Retangulo));
            if (!retangulos) {
                printf("Erro: Memória insuficiente.\n");
                return 1;
            }

            bool coresDisponiveis[7] = {false, true, true, true, true, true, true};
            printf("\nPlano de trabalho:\n");
            imprimirGrelha(NULL, 0, true);

            for (int i = 0; i < n; ++i) {
                Retangulo temp;
                bool valido;
                do {
                    printf("\nIntroduza os dados para o Retângulo %d:\n", i + 1);
                    printf("X,Y: ");
                    scanf("%d,%d", &temp.x, &temp.y);
                    printf("Largura: ");
                    scanf("%d", &temp.largura);
                    printf("Altura: ");
                    scanf("%d", &temp.altura);

                    if (!dentroDosLimites(&temp)) {
                        printf("Erro: Retângulo fora dos limites. Tente novamente.\n");
                        valido = false;
                        continue;
                    }

                    if (verificaColisaoComExistentes(retangulos, i, &temp)) {
                        printf("Erro: Retângulo colide com outro. Tente novamente.\n");
                        valido = false;
                        continue;
                    }

                    valido = true;
                } while (!valido);

                mostrarCoresDisponiveis(coresDisponiveis);
                int escolhaCor;
                scanf("%d", &escolhaCor);
                if (escolhaCor >= 1 && escolhaCor <= 6 && coresDisponiveis[escolhaCor]) {
                    temp.cor = escolhaCor;
                    coresDisponiveis[escolhaCor] = false;
                } else {
                    printf("Cor inválida. Atribuída cor padrão.\n");
                    temp.cor = 0;
                }
                retangulos[i] = temp;
                system("cls");
                printf("\nPlano atualizado:\n");
                imprimirGrelha(retangulos, i + 1, true);
            }

            system("cls");
            printf("\nEstado inicial (antes da gravidade):\n");
            imprimirGrelha(retangulos, n, true);
            esperarEnter();

            printf("\nAplicando gravidade (animação):\n");
            aplicarGravidadeAnimada(retangulos, n);

            printf("\nEstado final (após a gravidade):\n");
            imprimirGrelha(retangulos, n, true);

            free(retangulos);
            esperarEnter();

        } else if (opcao == 2) {
            testeAutomaticoE1();
        }

    } while (opcao != 0);

    return 0;
}