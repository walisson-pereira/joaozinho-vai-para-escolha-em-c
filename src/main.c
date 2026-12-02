#include "raylib.h"
#include "game.h"
#include <time.h>
#include <stdlib.h>

int main(void) {
    srand((unsigned int)time(NULL));

    // Inicialização da Janela e Áudio com Raylib
    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Joãozinho vai para a escola");
    InitAudioDevice();
    SetTargetFPS(TARGET_FPS);

    // Ícone da Janela
    Image icon = LoadImage("assets/heroi.png");
    if (icon.data != NULL) {
        ImageCrop(&icon, (Rectangle){ 0, 0, 32, 32 });
        SetWindowIcon(icon);
        UnloadImage(icon);
    }

    Game game;
    Game_Init(&game);

    // Loop Principal do Jogo
    while (!WindowShouldClose()) {
        Game_Update(&game);
        Game_Draw(&game);
    }

    // Liberação de recursos
    Game_Unload(&game);
    CloseAudioDevice();
    CloseWindow();

    return 0;
}
