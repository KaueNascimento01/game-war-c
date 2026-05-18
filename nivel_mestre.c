#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char rotulo[30];
    char bandeira[15];
    int contingente;
} Zona;

void inicializarZonas(Zona *grade, int total) {
    int pos;
    printf("\n--- REGISTRO DE INFRAESTRUTURA MATRIZ ---\n\n");
    for(pos = 0; pos < total; pos++) {
        printf("Setor ID %d\n", pos + 1);
        printf("Identificacao: ");
        scanf("%29s", grade[pos].rotulo);
        printf("Insignia do time: ");
        scanf("%14s", grade[pos].bandeira);
        printf("Forca operacional: ");
        scanf("%d", &grade[pos].contingente);

        if(grade[pos].contingente < 1) {
            grade[pos].contingente = 1;
        }
        printf("\n");
    }
}

void desenharGrade(Zona *grade, int total) {
    int pos;
    printf("\n========= MAPA TATICO DA REGIAO =========\n\n");
    for(pos = 0; pos < total; pos++) {
        printf("Localizacao: %d\n", pos + 1);
        printf("Regiao: %s\n", grade[pos].rotulo);
        printf("Dominio: %s\n", grade[pos].bandeira);
        printf("Unidades: %d\n", grade[pos].contingente);
        printf("........................................\n");
    }
}

void sortearDiretriz(char *alvo, char *lista[], int limite) {
    int cod = rand() % limite;
    strcpy(alvo, lista[cod]);
}

void revelarDiretriz(char *objetivo) {
    printf("\n>>>> DIRETRIZ INDIVIDUAL ASSIGNADA <<<<\n");
    printf("%s\n", objetivo);
    printf("----------------------------------------\n");
}

int checarObjetivos(char *diretriz, Zona *grade, int total) {
    int pos;
    int somatorio = 0;

    if(strstr(diretriz, "azuis") != NULL) {
        for(pos = 0; pos < total; pos++) {
            if(strcmp(grade[pos].bandeira, "azul") == 0) {
                somatorio++;
            }
        }
        if(somatorio >= 3) {
            return 1;
        }
    }

    if(strstr(diretriz, "vermelhos") != NULL) {
        somatorio = 0;
        for(pos = 0; pos < total; pos++) {
            if(strcmp(grade[pos].bandeira, "vermelho") == 0) {
                somatorio++;
            }
        }
        if(somatorio >= 3) {
            return 1;
        }
    }

    if(strstr(diretriz, "metade") != NULL) {
        somatorio = 0;
        for(pos = 0; pos < total; pos++) {
            if(grade[pos].contingente > 0) {
                somatorio++;
            }
        }
        if(somatorio >= total / 2) {
            return 1;
        }
    }

    return 0;
}

int analisarMonopolio(Zona *grade, int total) {
    int pos;
    char padrao[15];
    strcpy(padrao, grade[0].bandeira);
    for(pos = 1; pos < total; pos++) {
        if(strcmp(padrao, grade[pos].bandeira) != 0) {
            return 0;
        }
    }
    return 1;
}

void processarCombate(Zona *atacante, Zona *defensor) {
    int dado_atk = rand() % 6 + 1;
    int dado_def = rand() % 6 + 1;

    printf("\n>>>> SISTEMA DE COMBATE INTERNO <<<<\n");
    printf("A guarnicao %s moveu-se contra %s\n", atacante->rotulo, defensor->rotulo);
    printf("Dado de Ataque: %d | Dado de Defesa: %d\n", dado_atk, dado_def);

    if(dado_atk > dado_def) {
        printf("\nSucesso na incursa Ofensiva!\n");
        defensor->contingente--;
        printf("O defensor %s perdeu um batalhao.\n", defensor->rotulo);

        if(defensor->contingente <= 0) {
            printf("\nSetor anexado com exito!\n");
            strcpy(defensor->bandeira, atacante->bandeira);
            defensor->contingente = 1;
            atacante->contingente--;
            printf("%s agora faz parte da alianca %s\n", defensor->rotulo, defensor->bandeira);
        }
    } else {
        printf("\nA defesa repeliu o ataque com maestria!\n");
        atacante->contingente--;
        printf("O atacante %s sofreu uma baixa.\n", atacante->rotulo);

        if(atacante->contingente <= 0) {
            printf("\nContra-attack fulminante! Territorio tomado pelo defensor!\n");
            strcpy(atacante->bandeira, defensor->bandeira);
            atacante->contingente = 1;
            if(defensor->contingente > 1) {
                defensor->contingente--;
            }
            printf("%s agora faz parte da alianca %s\n", atacante->rotulo, atacante->bandeira);
        }
    }
}

void limparEstruturas(Zona *grade, char *texto) {
    free(grade);
    free(texto);
    printf("\nGerenciamento de memoria concluido e alocacoes limpas.\n");
}

int main() {
    int capacidade;
    int cod_origem;
    int cod_destino;
    Zona *matriz_areas;
    char *diretriz_ativa;
    int max_diretrizes = 5;

    char *diretrizes[] = {
        "Conquistar 3 territorios azuis",
        "Conquistar 3 territorios vermelhos",
        "Dominar metade do mapa",
        "Expandir o exercito pelo continente",
        "Eliminar territorios inimigos"
    };

    srand(time(NULL));

    printf("Digite o numero de zonas disponiveis: ");
    scanf("%d", &capacidade);

    if(capacidade <= 1) {
        printf("\nValor abaixo do limite minimo operacional!\n");
        return 1;
    }

    matriz_areas = (Zona*) calloc(capacidade, sizeof(Zona));
    if(matriz_areas == NULL) {
        printf("Erro estrutural na alocacao das zonas!\n");
        return 1;
    }

    diretriz_ativa = (char*) malloc(100 * sizeof(char));
    if(diretriz_ativa == NULL) {
        printf("Erro estrutural na alocacao da diretriz!\n");
        free(matriz_areas);
        return 1;
    }

    inicializarZonas(matriz_areas, capacidade);
    sortearDiretriz(diretriz_ativa, diretrizes, max_diretrizes);
    revelarDiretriz(diretriz_ativa);

    while(1) {
        desenharGrade(matriz_areas, capacidade);

        if(analisarMonopolio(matriz_areas, capacidade)) {
            printf("\n======= HEGEMONIA TOTAL CONQUISTADA =======\n");
            printf("Uma unica faccao unificou o controle de todo o cenario!\n");
            break;
        }

        printf("\n--- MENU DE ACOES MILITARES ---\n");
        printf("ID da zona de origem (0 para abortar): ");
        scanf("%d", &cod_origem);

        if(cod_origem == 0) {
            printf("\nOperacao cancelada de forma voluntaria!\n");
            break;
        }

        printf("ID da zona alvo da invasao: ");
        scanf("%d", &cod_destino);

        cod_origem--;
        cod_destino--;

        if(cod_origem < 0 || cod_origem >= capacidade || cod_destino < 0 || cod_destino >= capacidade) {
            printf("\nIdentificadores fornecidos sao invalidos!\n");
            continue;
        }

        if(cod_origem == cod_destino) {
            printf("\nFogo amigo invalido! Uma zona nao pode colidir consigo mesma.\n");
            continue;
        }

        if(strcmp(matriz_areas[cod_origem].bandeira, matriz_areas[cod_destino].bandeira) == 0) {
            printf("\nInvasao bloqueada. Ambas as regioes respondem a mesma insignia.\n");
            continue;
        }

        processarCombate(&matriz_areas[cod_origem], &matriz_areas[cod_destino]);

        if(checarObjetivos(diretriz_ativa, matriz_areas, capacidade)) {
            printf("\n======= VITORIA: DIRETRIZ ALCANCADA =======\n");
            printf("Objetivo: %s\n", diretriz_ativa);
            printf("As metas estrategicas foram cumpridas com sucesso!\n");
            break;
        }
    }

    limparEstruturas(matriz_areas, diretriz_ativa);
    return 0;
}