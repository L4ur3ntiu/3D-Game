#ifndef HARTA_H
#define HARTA_H

#include "raylib.h"

typedef struct {
    Texture2D texturaApa;
    Texture2D texturaIarba;
    Texture2D texturaNisip;
    float offsetApaX;
    float offsetApaY;
} Harta;

Harta IncarcaHarta(void);
void DescarcaHarta(Harta *harta);
void ActualizeazaHarta(Harta *harta, float timp);
void DeseneazaHarta(const Harta *harta, float timpTotal);

int PeInsula(int dx, int dy);
int PeIarba(int dx, int dy);

#endif