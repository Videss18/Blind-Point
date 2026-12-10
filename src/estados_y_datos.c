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

void addObjRobo(objRobo **lista, int id, float x, float y, float z, float radio) {
    objRobo *obj = (objRobo *)malloc(sizeof(objRobo));
    if (!obj) return;
    obj->id = id;
    obj->x = x;
    obj->y = y;
    obj->z = z;
    obj->radio = radio;
    obj->robado = false;
    obj->sig = *lista;
    *lista = obj;
}

void freeObj(objRobo **lista) {
    while (lista && *lista) {
        objRobo *temp = *lista;
        *lista = (*lista)->sig;
        free(temp);
    }
}

nodoArbol* crearNodoArbol(const char *nombre, float x, float y, float z) {
    nodoArbol *nodo = (nodoArbol *)malloc(sizeof(nodoArbol));
    if (!nodo) return NULL;
    snprintf(nodo->nombre, sizeof(nodo->nombre), "%s", nombre);
    nodo->x = x;
    nodo->y = y;
    nodo->z = z;
    nodo->primHijo = NULL;
    nodo->sigBro = NULL;
    return nodo;
}

void addHijoArbol(nodoArbol *padre, nodoArbol *hijo) {
    if (!padre || !hijo) return;
    if (!padre->primHijo) {
        padre->primHijo = hijo;
    } else {
        nodoArbol *actual = padre->primHijo;
        while (actual->sigBro) {
            actual = actual->sigBro;
        }
        actual->sigBro = hijo;
    }
}

void freeArbol(nodoArbol *raiz) {
    if (!raiz) return;
    freeArbol(raiz->primHijo);
    freeArbol(raiz->sigBro);
    free(raiz);
}

void initGrafoSala(nodoGrafo nodos[], int totalNodos) {
    for (int i = 0; i < totalNodos; i++) {
        nodos[i].id = i;
        nodos[i].x = 0.0f;
        nodos[i].y = 0.0f;
        nodos[i].z = 0.0f;
        nodos[i].vecinos = NULL;
    }
}

void addAristaSala(nodoGrafo nodos[], int origen, int destino) {
    arisGrafo *nueva = (arisGrafo *)malloc(sizeof(arisGrafo));
    if (!nueva) return;
    nueva->destino = destino;
    nueva->sig = nodos[origen].vecinos;
    nodos[origen].vecinos = nueva;
}

void freeGrafoSala(nodoGrafo nodos[], int totalNodos) {
    for (int i = 0; i < totalNodos; i++) {
        arisGrafo *actual = nodos[i].vecinos;
        while (actual) {
            arisGrafo *temp = actual;
            actual = actual->sig;
            free(temp);
        }
        nodos[i].vecinos = NULL;
    }
}

