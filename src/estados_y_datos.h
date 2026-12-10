#ifndef ESTADOS_Y_DATOS_H
#define ESTADOS_Y_DATOS_H

#include <stdbool.h>

//Estados generales del game
typedef enum {
    EST_MENU = 0,
    EST_CINE,
    EST_JUG,
    EST_PAUSA,
    EST_VIC,
    EST_DERR
} estGame;

//Estados de vigilancia del Justiciero Diablo
typedef enum {
    LUZ_VERDE = 0, //No vigila de frente: el ladron puede avanzar y robar
    LUZ_ROJA       //Voltea a vigilar: si el ladron se mueve, es detectado
} estVig;

//Lista de objetos robables en la escena
typedef struct objRobo {
    int id;
    float x, y, z;
    float radio;
    bool robado;
    struct objRobo *sig;
} objRobo;

//Pila de estados del juego como salir a menus etc
typedef struct nodoPila {
    estGame estado;
    struct nodoPila *sig;
} nodoPila;

//Cola de eventos de texto para mostrar en pantalla
typedef struct nodoCola {
    char texto[160];
    struct nodoCola *sig;
} nodoCola;

//Arbol de nodos para la escena
typedef struct nodoArbol {
    char nombre[48];
    float x, y, z;
    struct nodoArbol *primHijo;
    struct nodoArbol *sigBro;
} nodoArbol;

//Grafo de nodos para la sala
typedef struct arisGrafo {
    int destino;
    struct arisGrafo *sig;
} arisGrafo;

typedef struct nodoGrafo {
    int id;
    float x, y, z;
    arisGrafo *vecinos;
} nodoGrafo;

//Prototipos de funciones de pila y cola
void pushEstado(nodoPila **tope, estGame estado);
estGame popEstado(nodoPila **tope);
void cleanPila(nodoPila **tope);

void insertEvento(nodoCola **frente, nodoCola **fondo, const char *msg);
void cleanCola(nodoCola **frente, nodoCola **fondo);

//Prototipos de lista, arbol y grafo
void addObjRobo(objRobo **lista, int id, float x, float y, float z, float radio);
void freeObj(objRobo **lista);

nodoArbol* crearNodoArbol(const char *nombre, float x, float y, float z);
void addHijoArbol(nodoArbol *padre, nodoArbol *hijo);
void freeArbol(nodoArbol *raiz);

void initGrafoSala(nodoGrafo nodos[], int totalNodos);
void addAristaSala(nodoGrafo nodos[], int origen, int destino);
void freeGrafoSala(nodoGrafo nodos[], int totalNodos);

//Niveles de dificultad
typedef enum {
    DIF_FACIL = 0,
    DIF_NORMAL,
    DIF_DIFICIL
} lvlDif;

//Escenarios disponibles
typedef enum {
    ESC_SALA_PRINCIPAL = 0,
    ESC_PASILLO_MUROS,
    ESC_BOVEDA_DOBLE
} tEscena;

//Muro interior q limita espacio y vision
typedef struct {
    float cx, cy, cz;   //Centro del muro
    float sx, sy, sz;   //Dimensiones
} muroBloque;

#endif