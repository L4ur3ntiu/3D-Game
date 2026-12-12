#ifndef INVENTAR_H
#define INVENTAR_H

#include "raylib.h"
#include "jucator.h"

#define MAX_OBIECTE_PE_JOS 15
#define SLOTURI_INVENTAR 5

typedef enum {
    ITEM_NIMIC = 0,
    ITEM_BAT
} TipItem;

typedef struct {
    TipItem tip;
    int cantitate;
} SlotInventar;

typedef struct {
    TipItem tip;
    float x;
    float y;
    int activ;
} ObiectPeJos;

typedef struct {
    SlotInventar sloturi[SLOTURI_INVENTAR];
    int slotSelectat;
    ObiectPeJos peJos[MAX_OBIECTE_PE_JOS];
} SistemInventar;

SistemInventar InitializeazaInventar(void);
void ActualizeazaInventar(SistemInventar *inv, const Jucator *jucator);
void DeseneazaObiectePeJos(const SistemInventar *inv, const Jucator *jucator);
void DeseneazaUIInventar(const SistemInventar *inv);

#endif