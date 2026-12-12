#ifndef JUCATOR_H
#define JUCATOR_H

#include "raylib.h"

typedef struct {
    Texture2D foaieSprite;
    float x;
    float y;
    float viteza;
    float timpAnimatie;
    int cadruCurent;
    int randDirectie;
} Jucator;

Jucator IncarcaJucator(void);
void DescarcaJucator(Jucator *jucator);
void ActualizeazaJucator(Jucator *jucator, float timp);
void DeseneazaJucator(const Jucator *jucator);

#endif