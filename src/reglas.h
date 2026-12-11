#ifndef REGLAS_JUEGO_H
#define REGLAS_JUEGO_H

#include "estados_y_datos.h"

typedef struct {
    estVig vigilancia;
    lvlDif dif;
    tEscena escena;
    float tempFase;
    float durVerde;
    float durRoja;
    float velGiro;
    float angVillano;     // Angulo actual de vigilancia del rostro
    float angObjetivo;    // Angulo hacia donde apunta o gira Daredevil
    float blendAlerta;    // 0.0 a 1.0 para deformidad/alerta del rostro
    int objRobados;
    int totalObj;
    int botinListo;     // 1 = ya tomo todos los lingotes y toca volver a la puerta
    float puertaX;
    float puertaZ;
    float radioPuerta;
} ContxtReglas;

// Inicializa tiempos, velocidad de giro y parametros segun dificultad
void initReglas(ContxtReglas *reglas, lvlDif dif, tEscena esc, int totalObjetos, float limiteSala);

// Avanza el temporizador del semaforo y orienta a Daredevil (puede seguir o girar)
void actSemaforoVigia(ContxtReglas *reglas, float dt, float ladronX, float ladronZ, float villanoX, float villanoZ);

// Indica si un muro bloquea la linea directa entre el villano y el ladron
int muroBloqueaLinea(float x1, float z1, float x2, float z2, const muroBloque *muros, int numMuros);

// Evalua limites de sala, muros, deteccion en luz roja y recoleccion de lingotes
// Retorna: 0 = sigue jugando, 1 = victoria, -1 = detectado en luz roja (derrota)
int evaluarFrameReglas(ContxtReglas *reglas,
                       objRobo *listaObj,
                       const muroBloque *muros,
                       int numMuros,
                       float limiteSala,
                       float *x, float *z,
                       float xAnt, float zAnt,
                       int enMov);
#endif