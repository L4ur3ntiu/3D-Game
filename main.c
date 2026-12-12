#include "raylib.h"
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define LINII 15
#define COLOANE 20
#define MARIME_CELULA 40
#define MARIME_CADRU 32
#define MARIME_AFISARE_JUCATOR 64
#define LATIME_INITIALA 800
#define INALTIME_INITIALA 600

int PeInsula(int dx, int dy) {
    return dx * dx + dy * dy <= 45;
}

int PeIarba(int dx, int dy) {
    return PeInsula(dx, dy) &&
           PeInsula(dx - 1, dy) &&
           PeInsula(dx + 1, dy) &&
           PeInsula(dx, dy - 1) &&
           PeInsula(dx, dy + 1);
}

int JucatorPeInsula(float x, float y) {
    int coloana = (int)((x + MARIME_CELULA / 2.0f) / MARIME_CELULA);
    int linie = (int)((y + MARIME_CELULA / 2.0f) / MARIME_CELULA);
    int dx = coloana - COLOANE / 2;
    int dy = linie - LINII / 2;

    return PeInsula(dx, dy);
}

int main() {
    SetConfigFlags(FLAG_WINDOW_RESIZABLE);
    InitWindow(LATIME_INITIALA, INALTIME_INITIALA, "Joc");
    SetWindowMinSize(480, 360);
    SetTargetFPS(60);

    Texture2D texturaApa = LoadTexture("assets/water.png");
    Texture2D texturaIarba = LoadTexture("assets/grass.png");
    Texture2D texturaNisip = LoadTexture("assets/sand.png");
    Texture2D foaieJucator = LoadTexture("assets/player_sheet.png");
    RenderTexture2D scena = LoadRenderTexture(LATIME_INITIALA, INALTIME_INITIALA);
    SetTextureFilter(texturaApa, TEXTURE_FILTER_POINT);
    SetTextureFilter(texturaIarba, TEXTURE_FILTER_POINT);
    SetTextureFilter(texturaNisip, TEXTURE_FILTER_POINT);
    SetTextureFilter(foaieJucator, TEXTURE_FILTER_POINT);
    SetTextureFilter(scena.texture, TEXTURE_FILTER_POINT);
    SetTextureWrap(texturaApa, TEXTURE_WRAP_REPEAT);

    float jucatorX = (LATIME_INITIALA - MARIME_CELULA) / 2.0f;
    float jucatorY = (INALTIME_INITIALA - MARIME_CELULA) / 2.0f;
    float viteza = 200;
    float offsetApaX = 0;
    float offsetApaY = 0;
    float timpAnimatie = 0;
    int cadruCurent = 0;
    int randDirectie = 0;

    while (!WindowShouldClose()) {
        float timp = GetFrameTime();
        float timpTotal = (float)GetTime();

        offsetApaX += 8.0f * timp;
        offsetApaY += 4.0f * timp;
        if (offsetApaX >= texturaApa.width) offsetApaX -= texturaApa.width;
        if (offsetApaY >= texturaApa.height) offsetApaY -= texturaApa.height;

        float xNou = jucatorX;
        float yNou = jucatorY;
        int directieNoua = randDirectie;
        int seMisca = 0;

        if (IsKeyDown(KEY_D)) {
            xNou += viteza * timp;
            directieNoua = 2;
        }
        if (IsKeyDown(KEY_A)) {
            xNou -= viteza * timp;
            directieNoua = 1;
        }
        if (IsKeyDown(KEY_W)) {
            yNou -= viteza * timp;
            directieNoua = 3;
        }
        if (IsKeyDown(KEY_S)) {
            yNou += viteza * timp;
            directieNoua = 0;
        }

        if (JucatorPeInsula(xNou, yNou)) {
            seMisca = xNou != jucatorX || yNou != jucatorY;
            jucatorX = xNou;
            jucatorY = yNou;

            if (seMisca) {
                randDirectie = directieNoua;
            }
        }

        if (seMisca) {
            timpAnimatie += timp;
            if (timpAnimatie >= 0.12f) {
                cadruCurent = (cadruCurent + 1) % 4;
                timpAnimatie -= 0.12f;
            }
        } else {
            cadruCurent = 0;
            timpAnimatie = 0;
        }

        BeginTextureMode(scena);
        ClearBackground(SKYBLUE);

        // 1. Fundalul de apa
        Rectangle sursaApa = {
            offsetApaX,
            offsetApaY,
            texturaApa.width * COLOANE,
            texturaApa.height * LINII
        };
        Rectangle destinatieApa = {
            0, 0, LATIME_INITIALA, INALTIME_INITIALA
        };
        DrawTexturePro(texturaApa, sursaApa, destinatieApa,
                       (Vector2){ 0, 0 }, 0, WHITE);

        Rectangle sursaIarba = {
            0, 0, (float)texturaIarba.width, (float)texturaIarba.height
        };
        Rectangle sursaNisip = {
            0, 0, (float)texturaNisip.width, (float)texturaNisip.height
        };

        // 2. Apa mica (turcoaz) + valuri animate pe marginile insulei
        for (int linie = 0; linie < LINII; linie++) {
            for (int coloana = 0; coloana < COLOANE; coloana++) {
                int dx = coloana - COLOANE / 2;
                int dy = linie - LINII / 2;

                if (PeInsula(dx, dy)) {
                    float px = (float)(coloana * MARIME_CELULA);
                    float py = (float)(linie * MARIME_CELULA);
                    float faza = (coloana + linie) * 0.6f;
                    float val = sinf(timpTotal * 2.6f + faza) * 4.0f;

                    // Aura de apa putin adanca in jurul tarmului
                    if (!PeInsula(dx, dy + 1)) {
                        DrawRectangleRounded((Rectangle){ px - 4, py + MARIME_CELULA - 6, MARIME_CELULA + 8, 16 + val }, 0.6f, 6, ColorAlpha((Color){ 105, 210, 225, 255 }, 0.45f));
                        DrawRectangleRounded((Rectangle){ px + 2, py + MARIME_CELULA - 2 + val * 0.6f, MARIME_CELULA - 4, 5 }, 0.8f, 4, ColorAlpha(WHITE, 0.55f));
                    }
                    if (!PeInsula(dx, dy - 1)) {
                        DrawRectangleRounded((Rectangle){ px - 4, py - 10 - val, MARIME_CELULA + 8, 16 + val }, 0.6f, 6, ColorAlpha((Color){ 105, 210, 225, 255 }, 0.45f));
                        DrawRectangleRounded((Rectangle){ px + 2, py - 4 - val * 0.6f, MARIME_CELULA - 4, 4 }, 0.8f, 4, ColorAlpha(WHITE, 0.50f));
                    }
                    if (!PeInsula(dx - 1, dy)) {
                        DrawRectangleRounded((Rectangle){ px - 10 - val, py - 4, 16 + val, MARIME_CELULA + 8 }, 0.6f, 6, ColorAlpha((Color){ 105, 210, 225, 255 }, 0.45f));
                        DrawRectangleRounded((Rectangle){ px - 4 - val * 0.6f, py + 2, 4, MARIME_CELULA - 4 }, 0.8f, 4, ColorAlpha(WHITE, 0.50f));
                    }
                    if (!PeInsula(dx + 1, dy)) {
                        DrawRectangleRounded((Rectangle){ px + MARIME_CELULA - 6, py - 4, 16 + val, MARIME_CELULA + 8 }, 0.6f, 6, ColorAlpha((Color){ 105, 210, 225, 255 }, 0.45f));
                        DrawRectangleRounded((Rectangle){ px + MARIME_CELULA - 2 + val * 0.6f, py + 2, 5, MARIME_CELULA - 4 }, 0.8f, 4, ColorAlpha(WHITE, 0.50f));
                    }
                }
            }
        }

        // 3. Stratul de nisip (desenat pe toata insula + bordura rotunjita)
        for (int linie = 0; linie < LINII; linie++) {
            for (int coloana = 0; coloana < COLOANE; coloana++) {
                int dx = coloana - COLOANE / 2;
                int dy = linie - LINII / 2;

                if (PeInsula(dx, dy)) {
                    float px = (float)(coloana * MARIME_CELULA);
                    float py = (float)(linie * MARIME_CELULA);

                    // Faleza/umbra calda de nisip umed in jos (stil Forager)
                    if (!PeInsula(dx, dy + 1)) {
                        DrawRectangleRounded((Rectangle){ px, py + 4, MARIME_CELULA, MARIME_CELULA }, 0.35f, 6, (Color){ 198, 162, 108, 255 });
                    }

                    Rectangle destinatieCelula = { px, py, MARIME_CELULA, MARIME_CELULA };
                    DrawTexturePro(texturaNisip, sursaNisip, destinatieCelula, (Vector2){ 0, 0 }, 0, WHITE);

                    // Spuma fina care urca pe nisip la tarm
                    float faza = (coloana * 0.8f + linie * 0.5f);
                    float flux = (sinf(timpTotal * 2.6f + faza) + 1.0f) * 0.5f; // 0..1
                    if (!PeInsula(dx, dy + 1)) {
                        DrawRectangle((int)px + 4, (int)(py + MARIME_CELULA - 3 - flux * 5.0f), MARIME_CELULA - 8, 2, ColorAlpha(WHITE, 0.45f));
                    }
                    if (!PeInsula(dx, dy - 1)) {
                        DrawRectangle((int)px + 4, (int)(py + 1 + flux * 4.0f), MARIME_CELULA - 8, 2, ColorAlpha(WHITE, 0.40f));
                    }
                    if (!PeInsula(dx - 1, dy)) {
                        DrawRectangle((int)(px + 1 + flux * 4.0f), (int)py + 4, 2, MARIME_CELULA - 8, ColorAlpha(WHITE, 0.40f));
                    }
                    if (!PeInsula(dx + 1, dy)) {
                        DrawRectangle((int)(px + MARIME_CELULA - 3 - flux * 4.0f), (int)py + 4, 2, MARIME_CELULA - 8, ColorAlpha(WHITE, 0.40f));
                    }
                }
            }
        }

        // 4. Stratul de iarba (deasupra nisipului, cu imbinare moale pe margini)
        Color verdeMargine = (Color){ 95, 148, 62, 255 };
        Color verdeDeschis = (Color){ 116, 172, 74, 255 };

        for (int linie = 0; linie < LINII; linie++) {
            for (int coloana = 0; coloana < COLOANE; coloana++) {
                int dx = coloana - COLOANE / 2;
                int dy = linie - LINII / 2;

                if (PeIarba(dx, dy)) {
                    float px = (float)(coloana * MARIME_CELULA);
                    float py = (float)(linie * MARIME_CELULA);

                    int vecinSus = PeIarba(dx, dy - 1);
                    int vecinJos = PeIarba(dx, dy + 1);
                    int vecinStanga = PeIarba(dx - 1, dy);
                    int vecinDreapta = PeIarba(dx + 1, dy);

                    // Retragem usor iarba unde atinge nisipul ca sa se vada tranzitia
                    float margineStanga = vecinStanga ? 0.0f : 5.0f;
                    float margineDreapta = vecinDreapta ? 0.0f : 5.0f;
                    float margineSus = vecinSus ? 0.0f : 5.0f;
                    float margineJos = vecinJos ? 0.0f : 5.0f;

                    Rectangle destIarba = {
                        px + margineStanga,
                        py + margineSus,
                        MARIME_CELULA - margineStanga - margineDreapta,
                        MARIME_CELULA - margineSus - margineJos
                    };
                    Rectangle sursaIarbaDecupata = {
                        margineStanga,
                        margineSus,
                        (float)texturaIarba.width * (destIarba.width / MARIME_CELULA),
                        (float)texturaIarba.height * (destIarba.height / MARIME_CELULA)
                    };

                    // Bordura rotunjita sub iarba pentru a sparge colturile drepte
                    if (!vecinSus || !vecinJos || !vecinStanga || !vecinDreapta) {
                        DrawRectangleRounded((Rectangle){ destIarba.x - 2, destIarba.y - 2, destIarba.width + 4, destIarba.height + 4 }, 0.35f, 6, verdeMargine);
                    }

                    DrawTexturePro(texturaIarba, sursaIarbaDecupata, destIarba, (Vector2){ 0, 0 }, 0, WHITE);

                    // Smocuri pixelate de iarba care ies peste nisip la imbinare
                    if (!vecinJos) {
                        DrawRectangle((int)px + 6, (int)(py + MARIME_CELULA - 6), 6, 4, verdeMargine);
                        DrawRectangle((int)px + 18, (int)(py + MARIME_CELULA - 5), 8, 5, verdeDeschis);
                        DrawRectangle((int)px + 30, (int)(py + MARIME_CELULA - 6), 5, 4, verdeMargine);
                    }
                    if (!vecinSus) {
                        DrawRectangle((int)px + 8, (int)py + 2, 7, 4, verdeMargine);
                        DrawRectangle((int)px + 22, (int)py + 1, 6, 5, verdeDeschis);
                    }
                    if (!vecinStanga) {
                        DrawRectangle((int)px + 2, (int)py + 10, 4, 7, verdeMargine);
                        DrawRectangle((int)px + 1, (int)py + 24, 5, 6, verdeDeschis);
                    }
                    if (!vecinDreapta) {
                        DrawRectangle((int)(px + MARIME_CELULA - 6), (int)py + 12, 4, 7, verdeMargine);
                        DrawRectangle((int)(px + MARIME_CELULA - 6), (int)py + 25, 5, 6, verdeDeschis);
                    }
                }
            }
        }

        // 5. Jucatorul
        Rectangle sursaJucator = {
            cadruCurent * MARIME_CADRU,
            randDirectie * MARIME_CADRU,
            MARIME_CADRU,
            MARIME_CADRU
        };
        Rectangle destinatieJucator = {
            jucatorX + (MARIME_CELULA - MARIME_AFISARE_JUCATOR) / 2.0f,
            jucatorY + MARIME_CELULA - MARIME_AFISARE_JUCATOR,
            MARIME_AFISARE_JUCATOR,
            MARIME_AFISARE_JUCATOR
        };
        DrawTexturePro(foaieJucator, sursaJucator, destinatieJucator,
                       (Vector2){ 0, 0 }, 0, WHITE);

        EndTextureMode();

        BeginDrawing();
        ClearBackground(BLACK);

        float factorLatime = (float)GetScreenWidth() / LATIME_INITIALA;
        float factorInaltime = (float)GetScreenHeight() / INALTIME_INITIALA;
        float factorScalare = factorLatime < factorInaltime ? factorLatime : factorInaltime;
        float latimeScena = LATIME_INITIALA * factorScalare;
        float inaltimeScena = INALTIME_INITIALA * factorScalare;

        Rectangle sursaScena = {
            0, 0, (float)scena.texture.width, -(float)scena.texture.height
        };
        Rectangle destinatieScena = {
            (GetScreenWidth() - latimeScena) / 2.0f,
            (GetScreenHeight() - inaltimeScena) / 2.0f,
            latimeScena,
            inaltimeScena
        };
        DrawTexturePro(scena.texture, sursaScena, destinatieScena,
                       (Vector2){ 0, 0 }, 0, WHITE);
        EndDrawing();
    }

    UnloadRenderTexture(scena);
    UnloadTexture(foaieJucator);
    UnloadTexture(texturaNisip);
    UnloadTexture(texturaIarba);
    UnloadTexture(texturaApa);
    CloseWindow();
    return 0;
}