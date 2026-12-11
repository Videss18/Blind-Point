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
    int soloAnime; // 1 = ver animacion y volver al menu; 0 = pasar a jugar al terminar
    int pausada;   // 1 = cinematica pausada con P
    int end;
} EstCine;

//Reinicia la cinematica desde el inicio (duracion extendida y sincronizada)
void iniciarCine(EstCine *cine, float limiteSala, int soloAnime);

//Avanza la cinematica segun dt; devuelve 1 cuando termina o se salta
int actCine(EstCine *cine, float dt, float limiteSala);

//Dibuja los subtitulos y controles de la cinematica sobre la vista 2D
void dibujarSubCine(const EstCine *cine, int ancho, int alto);

//Dibuja el menu principal con selector de dificultad, escenario, solo animacion y creditos
void dibujarMenuPrincipal(lvlDif dif, tEscena esc, int mostrarCreditos, float tmMenu, int ancho, int alto);

//Dibuja el HUD superior, barra de fase y mensaje central segun el estado actual
void dibujarInterfazJuego(estGame estado,
                          estVig vigilancia,
                          lvlDif dif,
                          tEscena esc,
                          int objRobados,
                          int totalObj,
                          float vidaSigilo,
                          const nodoCola *colaFrente,
                          int ancho,
                          int alto);

#endif