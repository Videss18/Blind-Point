#include "estados_y_datos.h"
#include <stdio.h>
#include <stdlib.h>

void pushEstado(nodoPila **tope, estGame estado) {
    nodoPila *nuevo = (nodoPila *)malloc(sizeof(nodoPila));
    if (!nuevo) return;
    nuevo->estado = estado;
    nuevo->sig = *tope;
    *tope = nuevo;
}

estGame popEstado(nodoPila **tope) {
    if (!tope || !(*tope)) return EST_MENU;
    nodoPila *actual = *tope;
    estGame e = actual->estado;
    *tope = actual->sig;
    free(actual);
    return e;
}

void cleanPila(nodoPila **tope) {
    while (tope && *tope) {
        popEstado(tope);
    }
}

void insertEvento(nodoCola **frente, nodoCola **fondo, const char *msg) {
    nodoCola *nuevo = (nodoCola *)malloc(sizeof(nodoCola));
    if (!nuevo) return;
    snprintf(nuevo->texto, sizeof(nuevo->texto), "%s", msg);
    nuevo->sig = NULL;

    if (!(*fondo)) {
        *frente = *fondo = nuevo;
    } else {
        (*fondo)->sig = nuevo;
        *fondo = nuevo;
    }
}

void cleanCola(nodoCola **frente, nodoCola **fondo) {
    while (frente && *frente) {
        nodoCola *temp = *frente;
        *frente = (*frente)->sig;
        free(temp);
    }
    if (fondo) *fondo = NULL;
}