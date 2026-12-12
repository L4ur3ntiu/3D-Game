#include "raylib.h"
#include "config.h"
#include "harta.h"
#include "jucator.h"
#include "inventar.h"
#include <stdlib.h>
#include <time.h>

typedef enum {
    STARE_MENIU_PRINCIPAL,
    STARE_JOC,
    STARE_PAUZA
} StareJoc;

static void DeseneazaTextCentrat(const char *text, int y, int marime, Color culoare) {
    int latimeText = MeasureText(text, marime);
    DrawText(text, (LATIME_INITIALA - latimeText) / 2, y, marime, culoare);
}

static void DeseneazaMeniu(StareJoc stare) {
    DrawRectangle(0, 0, LATIME_INITIALA, INALTIME_INITIALA, ColorAlpha(BLACK, 0.58f));

    if (stare == STARE_MENIU_PRINCIPAL) {
        DeseneazaTextCentrat("ISLAND", 205, 48, WHITE);
        DeseneazaTextCentrat("Apasa ENTER pentru a incepe", 295, 20, WHITE);
        DeseneazaTextCentrat("WASD - Miscare", 345, 16, LIGHTGRAY);
        DeseneazaTextCentrat("ESC - Pauza", 370, 16, LIGHTGRAY);
    } else {
        DeseneazaTextCentrat("PAUZA", 220, 40, WHITE);
        DeseneazaTextCentrat("ENTER sau ESC - Continua", 290, 20, WHITE);
        DeseneazaTextCentrat("M - Meniu principal", 325, 20, WHITE);
    }
}

int main(void) {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(LATIME_INITIALA, INALTIME_INITIALA, "Joc");
    SetExitKey(KEY_NULL);
    SetWindowMinSize(480, 360);
    SetTargetFPS(60);

    Harta harta = IncarcaHarta();
    Jucator jucator = IncarcaJucator();
    srand((unsigned int)time(NULL));
    SistemInventar inventar = InitializeazaInventar();
    RenderTexture2D scena = LoadRenderTexture(LATIME_INITIALA, INALTIME_INITIALA);
    SetTextureFilter(scena.texture, TEXTURE_FILTER_POINT);
    StareJoc stare = STARE_MENIU_PRINCIPAL;
    float timpJoc = 0.0f;

    while (!WindowShouldClose()) {
        float timp = GetFrameTime();

        switch (stare) {
            case STARE_MENIU_PRINCIPAL:
                if (IsKeyPressed(KEY_ENTER)) {
                    stare = STARE_JOC;
                }
                break;
            case STARE_JOC:
                if (IsKeyPressed(KEY_ESCAPE)) {
                    stare = STARE_PAUZA;
                } else {
                    
                    timpJoc += timp;
                    ActualizeazaHarta(&harta, timp);
                    ActualizeazaJucator(&jucator, timp);

                    timpJoc += timp;
                    ActualizeazaHarta(&harta, timp);
                    ActualizeazaJucator(&jucator, timp);
                    ActualizeazaInventar(&inventar, &jucator);
                }
                break;
            case STARE_PAUZA:
                if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_ESCAPE)) {
                    stare = STARE_JOC;
                } else if (IsKeyPressed(KEY_M)) {
                    stare = STARE_MENIU_PRINCIPAL;
                }
                break;
        }

      BeginTextureMode(scena);
        ClearBackground(SKYBLUE);
        DeseneazaHarta(&harta, timpJoc);
        DeseneazaObiectePeJos(&inventar, &jucator);
        DeseneazaJucator(&jucator);
        if (stare == STARE_JOC) {
            DeseneazaUIInventar(&inventar);
        }
        if (stare != STARE_JOC) {
            DeseneazaMeniu(stare);
        }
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