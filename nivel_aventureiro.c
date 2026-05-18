#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char identificacao[30];
    char faccao[15];
    int efetivo;
} Setor;

void registrarSetores(Setor *zonas, int total) {
    int idx;
    printf("\n>>>> INICIALIZACAO DOS SETORES <<<<\n\n");
    for(idx = 0; idx < total; idx++) {
        printf("Setor Numero %d\n", idx + 1);
        printf("Nome da area: ");
        scanf("%29s", zonas[idx].identificacao);
        printf("Alianca/Faccao: ");
        scanf("%14s", zonas[idx].faccao);
        printf("Contingente militar: ");
        scanf("%d", &zonas[idx].efetivo);
        
        if(zonas[idx].efetivo < 1) {
            zonas[idx].efetivo = 1;
        }
        printf("\n");
    }
}

void mostrarMapeamento(Setor *zonas, int total) {
    int idx;
    printf("\n========= SITUACAO DO MAPA =========\n\n");
    for(idx = 0; idx < total; idx++) {
        printf("Posicao: %d\n", idx + 1);
        printf("Area: %s\n", zonas[idx].identificacao);
        printf("Dominio: %s\n", zonas[idx].faccao);
        printf("Garnicao: %d\n", zonas[idx].efetivo);
        printf("------------------------------------\n");
    }
}

int checarConclusao(Setor *zonas, int total) {
    int idx;
    char referencia[15];
    strcpy(referencia, zonas[0].faccao);
    for(idx = 1; idx < total; idx++) {
        if(strcmp(referencia, zonas[idx].faccao) != 0) {
            return 0;
        }
    }
    return 1;
}

void rodarCombate(Setor *origem, Setor *destino) {
    int rng_ataque = rand() % 6 + 1;
    int rng_defesa = rand() % 6 + 1;

    printf("\n--- CONFLITO DEFLAGRADO ---\n");
    printf("%s avancou contra %s\n", origem->identificacao, destino->identificacao);
    printf("Resultado Ofensivo: %d\n", rng_ataque);
    printf("Resultado Defensivo: %d\n", rng_defesa);

    if(rng_ataque > rng_defesa) {
        printf("\nA ofensiva quebrou as linhas de defesa!\n");
        destino->efetivo--;
        printf("%s perdeu uma unidade militar!\n", destino->identificacao);

        if(destino->efetivo <= 0) {
            printf("\nA area capitulou e foi anexada!\n");
            strcpy(destino->faccao, origem->faccao);
            destino->efetivo = 1;
            origem->efetivo--;
            printf("%s agora responde a faccao %s!\n", destino->identificacao, destino->faccao);
        }
    } else {
        printf("\nA resistencia conteve o avanco inimigo!\n");
        origem->efetivo--;
        if(origem->efetivo < 1) {
            origem->efetivo = 1;
        }
        printf("%s recuou sofrendo uma baixa!\n", origem->identificacao);
    }
}

void desalocarGrade(Setor *zonas) {
    free(zonas);
    printf("\nRecursos de memoria liberados.\n");
}

int main() {
    int total_areas;
    int alvo_ataque;
    int alvo_defesa;
    Setor *grid_jogo;

    srand(time(NULL));

    printf("Informe a quantidade total de setores: ");
    scanf("%d", &total_areas);

    if(total_areas <= 1) {
        printf("\nVolume de setores insuficiente para o jogo!\n");
        return 1;
    }

    grid_jogo = (Setor*) malloc(total_areas * sizeof(Setor));

    if(grid_jogo == NULL) {
        printf("Falha critica na reserva de memoria!\n");
        return 1;
    }

    registrarSetores(grid_jogo, total_areas);

    while(1) {
        mostrarMapeamento(grid_jogo, total_areas);

        if(checarConclusao(grid_jogo, total_areas)) {
            printf("\n++++ CONQUISTA TOTAL GLOBAL ++++\n");
            printf("Uma unica soberania assumiu o controle absoluto de todas as regioes!\n");
            break;
        }

        printf("\n--- SELECAO DE OPERACOES ---\n");
        printf("Indice do setor de origem (0 para abortar): ");
        scanf("%d", &alvo_ataque);

        if(alvo_ataque == 0) {
            printf("\nPartida finalizada por ordem do operador!\n");
            break;
        }

        printf("Indice do setor a ser invadido: ");
        scanf("%d", &alvo_defesa);

        alvo_ataque--;
        alvo_defesa--;

        if(alvo_ataque < 0 || alvo_ataque >= total_areas || alvo_defesa < 0 || alvo_defesa >= total_areas) {
            printf("\nCoordenadas fora dos limites do mapa!\n");
            continue;
        }

        if(alvo_ataque == alvo_defesa) {
            printf("\nUm setor nao pode atacar sua propria guarnicao!\n");
            continue;
        }

        if(strcmp(grid_jogo[alvo_ataque].faccao, grid_jogo[alvo_defesa].faccao) == 0) {
            printf("\nFogo aliado bloqueado! Ambos pertencem a mesma organizacao.\n");
            continue;
        }

        rodarCombate(&grid_jogo[alvo_ataque], &grid_jogo[alvo_defesa]);
    }

    desalocarGrade(grid_jogo);
    return 0;
}