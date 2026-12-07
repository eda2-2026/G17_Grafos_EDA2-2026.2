// Frontend simples em raylib para o solver de labirinto (BFS / flood fill).
// Usa o floodFill() do main.c sem modificá-lo.
//
// Compilar (Linux):   gcc frontend.c -o labirinto -lraylib -lm -lpthread -ldl -lrt -lX11
// Compilar (macOS):   gcc frontend.c -o labirinto $(pkg-config --cflags --libs raylib)
// Compilar (Windows): gcc frontend.c -o labirinto.exe -lraylib -lopengl32 -lgdi32 -lwinmm

#include "raylib.h"
#include "main.c"

#define LINHAS   20
#define COLUNAS  30
#define CELULA   30
#define TOPO     70
#define LARGURA  (COLUNAS * CELULA)
#define ALTURA   (LINHAS * CELULA + TOPO)

// Convenção do main.c: Ponto.x = linha, Ponto.y = coluna.

static int ehIgual(Ponto a, Ponto b) { return a.x == b.x && a.y == b.y; }

int main(void) {
    InitWindow(LARGURA, ALTURA, "G17 - Labirinto BFS");
    SetTargetFPS(60);

    // labirinto: '#' = parede, '.' = livre
    char **lab = malloc(LINHAS * sizeof(char *));
    for (int i = 0; i < LINHAS; i++) {
        lab[i] = malloc(COLUNAS);
        for (int j = 0; j < COLUNAS; j++) lab[i][j] = '.';
    }

    Ponto inicio = {1, 1};
    Ponto saida  = {LINHAS - 2, COLUNAS - 2};
    Ponto *caminho = NULL;
    int tamanho = 0;
    float mostrados = 0;          // quantas células do caminho já foram reveladas
    const char *msg = "Desenhe paredes e aperte ESPACO para resolver";

    while (!WindowShouldClose()) {
        float dt = GetFrameTime();

        // ---------- entrada ----------
        Vector2 m = GetMousePosition();
        int col = (int)(m.x / CELULA);
        int lin = (int)((m.y - TOPO) / CELULA);
        int dentro = m.y >= TOPO && col >= 0 && col < COLUNAS && lin >= 0 && lin < LINHAS;

        int editou = 0;
        if (dentro) {
            Ponto cel = {lin, col};
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT)) {
                if (IsKeyDown(KEY_S) && !ehIgual(cel, saida)) {
                    inicio = cel; lab[lin][col] = '.'; editou = 1;
                } else if (IsKeyDown(KEY_E) && !ehIgual(cel, inicio)) {
                    saida = cel; lab[lin][col] = '.'; editou = 1;
                } else if (!IsKeyDown(KEY_S) && !IsKeyDown(KEY_E) &&
                           !ehIgual(cel, inicio) && !ehIgual(cel, saida)) {
                    lab[lin][col] = '#'; editou = 1;
                }
            }
            if (IsMouseButtonDown(MOUSE_BUTTON_RIGHT)) {
                lab[lin][col] = '.'; editou = 1;
            }
        }

        if (IsKeyPressed(KEY_C)) {            // limpar tudo
            for (int i = 0; i < LINHAS; i++)
                for (int j = 0; j < COLUNAS; j++) lab[i][j] = '.';
            editou = 1;
            msg = "Labirinto limpo";
        }
        if (IsKeyPressed(KEY_G)) {            // paredes aleatórias
            for (int i = 0; i < LINHAS; i++)
                for (int j = 0; j < COLUNAS; j++) {
                    Ponto p = {i, j};
                    lab[i][j] = (GetRandomValue(0, 99) < 28 &&
                                 !ehIgual(p, inicio) && !ehIgual(p, saida)) ? '#' : '.';
                }
            editou = 1;
            msg = "Labirinto aleatorio gerado";
        }
        if (IsKeyPressed(KEY_R)) {            // só apagar o caminho
            editou = 1;
            msg = "Caminho removido";
        }

        if (editou && caminho) {              // qualquer edição invalida o caminho
            free(caminho);
            caminho = NULL;
            tamanho = 0;
            mostrados = 0;
        }

        if (IsKeyPressed(KEY_SPACE)) {        // resolver
            if (caminho) { free(caminho); caminho = NULL; }
            tamanho = 0;
            mostrados = 0;
            if (floodFill(lab, LINHAS, COLUNAS, inicio, saida, &caminho, &tamanho))
                msg = TextFormat("Caminho encontrado: %d celulas", tamanho);
            else
                msg = "Sem caminho entre inicio e saida!";
        }

        if (caminho && mostrados < tamanho) mostrados += 40.0f * dt;  // animação

        // ---------- desenho ----------
        BeginDrawing();
        ClearBackground(RAYWHITE);

        DrawRectangle(0, 0, LARGURA, TOPO, (Color){30, 30, 40, 255});
        DrawText(msg, 10, 8, 20, WHITE);
        DrawText("Esq: parede | Dir: apagar | S+clique: inicio | E+clique: saida",
                 10, 34, 14, LIGHTGRAY);
        DrawText("ESPACO: resolver | R: limpar caminho | C: limpar | G: aleatorio",
                 10, 50, 14, LIGHTGRAY);

        for (int i = 0; i < LINHAS; i++) {
            for (int j = 0; j < COLUNAS; j++) {
                Rectangle r = {(float)(j * CELULA), (float)(TOPO + i * CELULA), CELULA, CELULA};
                DrawRectangleRec(r, lab[i][j] == '#' ? (Color){40, 40, 50, 255} : RAYWHITE);
                DrawRectangleLinesEx(r, 1, (Color){210, 210, 215, 255});
            }
        }

        int ate = (int)mostrados; if (ate > tamanho) ate = tamanho;
        for (int k = 0; k < ate; k++) {
            Rectangle r = {(float)(caminho[k].y * CELULA + 3),
                           (float)(TOPO + caminho[k].x * CELULA + 3), CELULA - 6, CELULA - 6};
            DrawRectangleRec(r, (Color){80, 160, 255, 255});
        }

        DrawRectangle(inicio.y * CELULA + 2, TOPO + inicio.x * CELULA + 2, CELULA - 4, CELULA - 4, GREEN);
        DrawRectangle(saida.y  * CELULA + 2, TOPO + saida.x  * CELULA + 2, CELULA - 4, CELULA - 4, RED);

        EndDrawing();
    }

    if (caminho) free(caminho);
    for (int i = 0; i < LINHAS; i++) free(lab[i]);
    free(lab);
    CloseWindow();
    return 0;
}

