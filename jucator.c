#include "jucator.h"
#include "config.h"
#include "harta.h"

static int JucatorPeInsula(float x, float y) {
    int coloana = (int)((x + MARIME_CELULA / 2.0f) / MARIME_CELULA);
    int linie = (int)((y + MARIME_CELULA / 2.0f) / MARIME_CELULA);
    int dx = coloana - COLOANE / 2;
    int dy = linie - LINII / 2;

    return PeInsula(dx, dy);
}

Jucator IncarcaJucator(void) {
    Jucator jucator = { 0 };
    jucator.foaieSprite = LoadTexture("assets/player_sheet.png");
    SetTextureFilter(jucator.foaieSprite, TEXTURE_FILTER_POINT);

    jucator.x = (LATIME_INITIALA - MARIME_CELULA) / 2.0f;
    jucator.y = (INALTIME_INITIALA - MARIME_CELULA) / 2.0f;
    jucator.viteza = 200.0f;

    return jucator;
}

void DescarcaJucator(Jucator *jucator) {
    UnloadTexture(jucator->foaieSprite);
}

void ActualizeazaJucator(Jucator *jucator, float timp) {
    float xNou = jucator->x;
    float yNou = jucator->y;
    int directieNoua = jucator->randDirectie;
    int seMisca = 0;

    if (IsKeyDown(KEY_D)) {
        xNou += jucator->viteza * timp;
        directieNoua = 2;
    }
    if (IsKeyDown(KEY_A)) {
        xNou -= jucator->viteza * timp;
        directieNoua = 1;
    }
    if (IsKeyDown(KEY_W)) {
        yNou -= jucator->viteza * timp;
        directieNoua = 3;
    }
    if (IsKeyDown(KEY_S)) {
        yNou += jucator->viteza * timp;
        directieNoua = 0;
    }

    if (JucatorPeInsula(xNou, yNou)) {
        seMisca = xNou != jucator->x || yNou != jucator->y;
        jucator->x = xNou;
        jucator->y = yNou;

        if (seMisca) {
            jucator->randDirectie = directieNoua;
        }
    }

    if (seMisca) {
        jucator->timpAnimatie += timp;
        if (jucator->timpAnimatie >= 0.12f) {
            jucator->cadruCurent = (jucator->cadruCurent + 1) % 4;
            jucator->timpAnimatie -= 0.12f;
        }
    } else {
        jucator->cadruCurent = 0;
        jucator->timpAnimatie = 0;
    }
}

void DeseneazaJucator(const Jucator *jucator) {
    Rectangle sursaJucator = {
        jucator->cadruCurent * MARIME_CADRU,
        jucator->randDirectie * MARIME_CADRU,
        MARIME_CADRU,
        MARIME_CADRU
    };
    Rectangle destinatieJucator = {
        jucator->x + (MARIME_CELULA - MARIME_AFISARE_JUCATOR) / 2.0f,
        jucator->y + MARIME_CELULA - MARIME_AFISARE_JUCATOR,
        MARIME_AFISARE_JUCATOR,
        MARIME_AFISARE_JUCATOR
    };
    DrawTexturePro(jucator->foaieSprite, sursaJucator, destinatieJucator, (Vector2){ 0, 0 }, 0, WHITE);
}