#include <stdio.h>
#include <stdlib.h>

//representando um ponto no labirinto
typedef struct {
    int x;
    int y;
} Ponto;

//executando o flood fill com Busca em Largura (BFS)
int floodFill(
    char **labirinto,
    int linhas,
    int colunas,
    Ponto inicio,
    Ponto saida,
    Ponto **caminho,
    int *tamanhoCaminho
) {
    int **visitados = malloc(linhas * sizeof(int *));
    Ponto **anterior = malloc(linhas * sizeof(Ponto *));

    for(int i = 0; i < linhas; i++){
        visitados[i] = calloc(colunas, sizeof(int));
        anterior[i] = malloc(colunas * sizeof(Ponto));
    }

    int capacidade = linhas * colunas;
    Ponto *fila = malloc(capacidade * sizeof(Ponto));

    if(!visitados || !anterior || !fila){
        return 0;
    }

    int inicioFila = 0;
    int fimFila = 0;
    int dx[] = {-1, 1, 0, 0};
    int dy[] = {0, 0, -1, 1};

    fila[fimFila++] = inicio;
    visitados[inicio.x][inicio.y] = 1;

    int encontrou = 0;

    while (inicioFila < fimFila) {
        Ponto atual = fila[inicioFila++];

        if(atual.x == saida.x && atual.y == saida.y){
            encontrou = 1;
            break;
        }

        for(int i = 0; i < 4; i++){
            int nx = atual.x + dx[i];
            int ny = atual.y + dy[i];
            if(nx < 0 || nx >= linhas ||
                ny < 0 || ny >= colunas)
                continue;

            if(labirinto[nx][ny] == '#')
                continue;

            if(visitados[nx][ny])
                continue;

            visitados[nx][ny] = 1;
            anterior[nx][ny] = atual;

            fila[fimFila++] = (Ponto){nx, ny};
        }
    }

    free(fila);

    if(!encontrou){
        *caminho = NULL;
        *tamanhoCaminho = 0;
    }else{
        *caminho = malloc(capacidade * sizeof(Ponto));

        Ponto atual = saida;
        int tamanho = 0;

        while(atual.x != inicio.x || atual.y != inicio.y){
            (*caminho)[tamanho++] = atual;
            atual = anterior[atual.x][atual.y];
        }

        (*caminho)[tamanho++] = inicio;

        for(int i = 0; i < tamanho / 2; i++){
            Ponto temp = (*caminho)[i];
            (*caminho)[i] = (*caminho)[tamanho - 1 - i];
            (*caminho)[tamanho - 1 - i] = temp;
        }

        *tamanhoCaminho = tamanho;
    }

    for(int i = 0; i < linhas; i++){
        free(visitados[i]);
        free(anterior[i]);
    }

    free(visitados);
    free(anterior);

    return encontrou;
}
