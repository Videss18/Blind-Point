#ifndef REGLAS_JUEGO_H
#define REGLAS_JUEGO_H

#include "estados_y_datos.h"

typedef struct {
    estVig vigilancia;
    float tempFase;
    float durVerde;
    float durRoja;
    float angVillano;     // 0.0 = de espaldas/vigilando otro lado, 180.0 = de frente al cuarto
    float blendAlerta;    // 0.0 a 1.0 para la deformidad del rostro de Daredevil
    int objRobados;
    int totalObj;
} ContextoReglas;

//Inicializa los tiempos y valores de la vigilancia del villano y el blend de alerta
void initReglas(ContextoReglas *reglas, int totalObjetos);

//Avanza el temporizador del semaforo y actualiza angulo y nivel de alerta del villano
void actSemaforoVigia(ContextoReglas *reglas, float dt);

// Evalua limites de sala, deteccion en luz roja y recoleccion de objetos
// Retorna: 0 = sigue jugando, 1 = victoria, -1 = detectado en luz roja (derrota)
int evaluarFrameReglas(ContextoReglas *reglas,
                       objRobo *listaObj,
                       float limiteSala,
                       float *x, float *z,
                       float xAnt, float zAnt,
                       int enMov);
#endif