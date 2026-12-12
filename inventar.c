#include "inventar.h"
#include "config.h"
#include "harta.h"
#include <math.h>
#include <stdlib.h>

static int AdaugaInInventar(SistemInventar *inv, TipItem tip, int cantitate) {
    // 1. Cautam daca avem deja itemul ca sa il stivuim (stack)
    for (int i = 0; i < SLOTURI_INVENTAR; i++) {
        if (inv->sloturi[i].tip == tip) {
            inv->sloturi[i].cantitate += cantitate;
            return 1;
        }
    }
    // 2. Daca nu exista, cautam primul slot liber
    for (int i = 0; i < SLOTURI_INVENTAR; i++) {
        if (inv->sloturi[i].tip == ITEM_NIMIC) {
            inv->sloturi[i].tip = tip;
            inv->sloturi[i].cantitate = cantitate;
            return 1;
        }
    }
    return 0; // Inventar plin
}

SistemInventar InitializeazaInventar(void) {
    SistemInventar inv = { 0 };
    inv.slotSelectat = 0;

    // Generam 8 bete aleatoriu pe iarba insulei
    int beteGenerate = 0;
    while (beteGenerate < 8) {
        int col = rand() % COLOANE;
        int lin = rand() % LINII;
        int dx = col - COLOANE / 2;
        int dy = lin - LINII / 2;

        if (PeIarba(dx, dy)) {
            inv.peJos[beteGenerate].tip = ITEM_BAT;
            inv.peJos[beteGenerate].x = (float)(col * MARIME_CELULA + 8 + rand() % 16);
            inv.peJos[beteGenerate].y = (float)(lin * MARIME_CELULA + 8 + rand() % 16);
            inv.peJos[beteGenerate].activ = 1;
            beteGenerate++;
        }
    }

    return inv;
}

void ActualizeazaInventar(SistemInventar *inv, const Jucator *jucator) {
    // Selectare slot cu tastele 1 - 5
    for (int i = 0; i < SLOTURI_INVENTAR; i++) {
        if (IsKeyPressed(KEY_ONE + i)) {
            inv->slotSelectat = i;
        }
    }

    // Ridicare obiect de pe jos cu tasta E
    if (IsKeyPressed(KEY_E)) {
        float centruJucatorX = jucator->x + MARIME_CELULA / 2.0f;
        float centruJucatorY = jucator->y + MARIME_CELULA / 2.0f;

        for (int i = 0; i < MAX_OBIECTE_PE_JOS; i++) {
            if (inv->peJos[i].activ) {
                float distX = centruJucatorX - inv->peJos[i].x;
                float distY = centruJucatorY - inv->peJos[i].y;
                float distanta = sqrtf(distX * distX + distY * distY);

                if (distanta <= 45.0f) {
                    if (AdaugaInInventar(inv, inv->peJos[i].tip, 1)) {
                        inv->peJos[i].activ = 0;
                        break; // Ridicam cate un bat la o apasare
                    }
                }
            }
        }
    }
}

static void DeseneazaGraficaBat(float x, float y, float lungime) {
    // Umbra subtila
    DrawLineEx((Vector2){ x, y + 3 }, (Vector2){ x + lungime, y - lungime * 0.4f + 3 }, 4.0f, ColorAlpha(BLACK, 0.3f));
    // Corpul batului
    DrawLineEx((Vector2){ x, y }, (Vector2){ x + lungime, y - lungime * 0.4f }, 4.0f, (Color){ 115, 74, 38, 255 });
    // O mica crenguta
    DrawLineEx((Vector2){ x + lungime * 0.55f, y - lungime * 0.22f }, (Vector2){ x + lungime * 0.7f, y - lungime * 0.55f }, 2.5f, (Color){ 95, 60, 30, 255 });
}

void DeseneazaObiectePeJos(const SistemInventar *inv, const Jucator *jucator) {
    float centruJucatorX = jucator->x + MARIME_CELULA / 2.0f;
    float centruJucatorY = jucator->y + MARIME_CELULA / 2.0f;

    for (int i = 0; i < MAX_OBIECTE_PE_JOS; i++) {
        if (inv->peJos[i].activ) {
            if (inv->peJos[i].tip == ITEM_BAT) {
                DeseneazaGraficaBat(inv->peJos[i].x - 8, inv->peJos[i].y + 4, 18.0f);
            }

            // Daca jucatorul e aproape, aratam indiciul [E]
            float distX = centruJucatorX - inv->peJos[i].x;
            float distY = centruJucatorY - inv->peJos[i].y;
            if (sqrtf(distX * distX + distY * distY) <= 45.0f) {
                DrawRectangleRounded((Rectangle){ inv->peJos[i].x - 24, inv->peJos[i].y - 26, 48, 18 }, 0.4f, 4, ColorAlpha(BLACK, 0.75f));
                DrawText("[E] Bat", (int)inv->peJos[i].x - 20, (int)inv->peJos[i].y - 23, 12, WHITE);
            }
        }
    }
}

void DeseneazaUIInventar(const SistemInventar *inv) {
    int marimeSlot = 44;
    int spatiu = 6;
    int latimeTotala = SLOTURI_INVENTAR * marimeSlot + (SLOTURI_INVENTAR - 1) * spatiu;
    int startX = (LATIME_INITIALA - latimeTotala) / 2;
    int startY = INALTIME_INITIALA - marimeSlot - 14;

    for (int i = 0; i < SLOTURI_INVENTAR; i++) {
        int x = startX + i * (marimeSlot + spatiu);
        int y = startY;

        // Fundal slot
        DrawRectangleRounded((Rectangle){ (float)x, (float)y, (float)marimeSlot, (float)marimeSlot }, 0.2f, 4, ColorAlpha(BLACK, 0.65f));

        // Contur (galben daca e selectat, gri altfel)
        Color culoareContur = (i == inv->slotSelectat) ? GOLD : LIGHTGRAY;
        float grosimeContur = (i == inv->slotSelectat) ? 2.5f : 1.0f;
        DrawRectangleRoundedLinesEx((Rectangle){ (float)x, (float)y, (float)marimeSlot, (float)marimeSlot }, 0.2f, 4, grosimeContur, culoareContur);

        // Numarul tastei (1-5) in coltul stanga-sus
        DrawText(TextFormat("%d", i + 1), x + 4, y + 3, 10, LIGHTGRAY);

        // Continutul slotului
        if (inv->sloturi[i].tip == ITEM_BAT && inv->sloturi[i].cantitate > 0) {
            DeseneazaGraficaBat((float)(x + 11), (float)(y + 29), 22.0f);
            DrawText(TextFormat("%d", inv->sloturi[i].cantitate), x + marimeSlot - 13, y + marimeSlot - 14, 12, WHITE);
        }
    }
}