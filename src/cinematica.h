#ifndef CINEMATICA_Y_UI_H
#define CINEMATICA_Y_UI_H

#include "estados_y_datos.h"

typedef struct {
    float tmActual;
    float durTotal;
    float ladronX;
    float ladronZ;
    float ladronAng;
    int ladronMovi;
    float villanoAng;
    float blendRostro;
    float camX;
    float camY;
    float camZ;
    float miraX;
    float miraY;
    float miraZ;
    char sub[220];
    int end;
} EstCine;

//Reinicia la cinematica desde el inicio
void iniciarCine(EstCine *cine, float limiteSala);

//Avanza la cinematica segun dt; devuelve 1 cuando termina o se salta
int actCine(EstCine *cine, float dt, float limiteSala);

//Dibuja los subtitulos y controles de la cinematica sobre la vista 2D
void dibujarSubCine(const EstCine *cine, int ancho, int alto);

// Dibuja el menu principal antes de iniciar la cinematica o partida
void dibujarMenuPrincipal(int ancho, int alto);

// Dibuja el HUD superior y el mensaje central segun el estado actual
void dibujarInterfazJuego(estGame estado,
                          estVig vigilancia,
                          int objRobados,
                          int totalObj,
                          const nodoCola *colaFrente,
                          int ancho,
                          int alto);

#endif