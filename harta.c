#include "harta.h"
#include "config.h"
#include <math.h>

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

Harta IncarcaHarta(void) {
    Harta harta = { 0 };
    harta.texturaApa = LoadTexture("assets/water.png");
    harta.texturaIarba = LoadTexture("assets/grass.png");
    harta.texturaNisip = LoadTexture("assets/sand.png");

    SetTextureFilter(harta.texturaApa, TEXTURE_FILTER_POINT);
    SetTextureFilter(harta.texturaIarba, TEXTURE_FILTER_POINT);
    SetTextureFilter(harta.texturaNisip, TEXTURE_FILTER_POINT);
    SetTextureWrap(harta.texturaApa, TEXTURE_WRAP_REPEAT);

    return harta;
}

void DescarcaHarta(Harta *harta) {
    UnloadTexture(harta->texturaNisip);
    UnloadTexture(harta->texturaIarba);
    UnloadTexture(harta->texturaApa);
}

void ActualizeazaHarta(Harta *harta, float timp) {
    harta->offsetApaX += 8.0f * timp;
    harta->offsetApaY += 4.0f * timp;
    if (harta->offsetApaX >= harta->texturaApa.width) harta->offsetApaX -= harta->texturaApa.width;
    if (harta->offsetApaY >= harta->texturaApa.height) harta->offsetApaY -= harta->texturaApa.height;
}

void DeseneazaHarta(const Harta *harta, float timpTotal) {
    // 1. Fundalul de apa
    Rectangle sursaApa = {
        harta->offsetApaX,
        harta->offsetApaY,
        harta->texturaApa.width * COLOANE,
        harta->texturaApa.height * LINII
    };
    Rectangle destinatieApa = { 0, 0, LATIME_INITIALA, INALTIME_INITIALA };
    DrawTexturePro(harta->texturaApa, sursaApa, destinatieApa, (Vector2){ 0, 0 }, 0, WHITE);

    Rectangle sursaIarba = { 0, 0, (float)harta->texturaIarba.width, (float)harta->texturaIarba.height };
    Rectangle sursaNisip = { 0, 0, (float)harta->texturaNisip.width, (float)harta->texturaNisip.height };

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

    // 3. Stratul de nisip
    for (int linie = 0; linie < LINII; linie++) {
        for (int coloana = 0; coloana < COLOANE; coloana++) {
            int dx = coloana - COLOANE / 2;
            int dy = linie - LINII / 2;

            if (PeInsula(dx, dy)) {
                float px = (float)(coloana * MARIME_CELULA);
                float py = (float)(linie * MARIME_CELULA);

                if (!PeInsula(dx, dy + 1)) {
                    DrawRectangleRounded((Rectangle){ px, py + 4, MARIME_CELULA, MARIME_CELULA }, 0.35f, 6, (Color){ 198, 162, 108, 255 });
                }

                Rectangle destinatieCelula = { px, py, MARIME_CELULA, MARIME_CELULA };
                DrawTexturePro(harta->texturaNisip, sursaNisip, destinatieCelula, (Vector2){ 0, 0 }, 0, WHITE);

                float faza = (coloana * 0.8f + linie * 0.5f);
                float flux = (sinf(timpTotal * 2.6f + faza) + 1.0f) * 0.5f;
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

    // 4. Stratul de iarba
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
                    (float)harta->texturaIarba.width * (destIarba.width / MARIME_CELULA),
                    (float)harta->texturaIarba.height * (destIarba.height / MARIME_CELULA)
                };

                if (!vecinSus || !vecinJos || !vecinStanga || !vecinDreapta) {
                    DrawRectangleRounded((Rectangle){ destIarba.x - 2, destIarba.y - 2, destIarba.width + 4, destIarba.height + 4 }, 0.35f, 6, verdeMargine);
                }

                DrawTexturePro(harta->texturaIarba, sursaIarbaDecupata, destIarba, (Vector2){ 0, 0 }, 0, WHITE);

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
}