#include <stdio.h>
#include <string.h>

typedef struct {
    char nome_regiao[35];
    char cor_dominante[15];
    int qtd_soldados;
} Regiao;

int main() {
    Regiao mapa[5];
    int index;

    printf(">>>> SISTEMA DE MAPEAMENTO DE REGIOES <<<<\n\n");

    for(index = 0; index < 5; index++) {
        printf("[ Area %d ]\n", index + 1);

        printf("Informe a denominacao do territorio: ");
        scanf(" %[^\n]", mapa[index].nome_regiao);

        printf("Informe a tonalidade do exercito: ");
        scanf(" %[^\n]", mapa[index].cor_dominante);

        printf("Informe o contingente de tropas: ");
        scanf("%d", &mapa[index].qtd_soldados);

        printf("\n");
    }

    printf("========= RELATORIO DE AREAS =========\n\n");

    for(index = 0; index < 5; index++) {
        printf("ID: %d\n", index + 1);
        printf("Designacao: %s\n", mapa[index].nome_regiao);
        printf("Time/Cor: %s\n", mapa[index].cor_dominante);
        printf("Forca Militar: %d\n", mapa[index].qtd_soldados);
        
        printf("=====================================\n");
    }

    return 0;
}