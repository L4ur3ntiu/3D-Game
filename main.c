#include "raylib.h"
#include "config.h"
#include "harta.h"
#include "jucator.h"

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(LATIME_INITIALA, INALTIME_INITIALA, "Joc");
    SetWindowMinSize(480, 360);
    SetTargetFPS(60);

    Harta harta = IncarcaHarta();
    Jucator jucator = IncarcaJucator();
    RenderTexture2D scena = LoadRenderTexture(LATIME_INITIALA, INALTIME_INITIALA);
    SetTextureFilter(scena.texture, TEXTURE_FILTER_POINT);

    while (!WindowShouldClose()) {
        float timp = GetFrameTime();
        float timpTotal = (float)GetTime();

        ActualizeazaHarta(&harta, timp);
        ActualizeazaJucator(&jucator, timp);

        BeginTextureMode(scena);
        ClearBackground(SKYBLUE);
        DeseneazaHarta(&harta, timpTotal);
        DeseneazaJucator(&jucator);
        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);

        float factorLatime = (float)GetScreenWidth() / LATIME_INITIALA;
        float factorInaltime = (float)GetScreenHeight() / INALTIME_INITIALA;
        float factorScalare = factorLatime < factorInaltime ? factorLatime : factorInaltime;
        float latimeScena = LATIME_INITIALA * factorScalare;
        float inaltimeScena = INALTIME_INITIALA * factorScalare;

        Rectangle sursaScena = { 0, 0, (float)scena.texture.width, -(float)scena.texture.height };
        Rectangle destinatieScena = {
            (GetScreenWidth() - latimeScena) / 2.0f,
            (GetScreenHeight() - inaltimeScena) / 2.0f,
            latimeScena,
            inaltimeScena
        };
        DrawTexturePro(scena.texture, sursaScena, destinatieScena, (Vector2){ 0, 0 }, 0, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(scena);
    DescarcaJucator(&jucator);
    DescarcaHarta(&harta);
    CloseWindow();
    return 0;
}