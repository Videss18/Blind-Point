#ifndef ESCENA_Y_LADRON_H
#define ESCENA_Y_LADRON_H

#include "estados_y_datos.h"

//Dibuja el escenario con el piso, paredes y techo, y los objetos de robo en sus posiciones
void dibujarEscenaObj(float limiteSala, objRobo *listaObj, float tiempoSeg);

//Dibuja el ladron articulado y con animaciones
void dibujarLadron(float x, float y, float z, float anguloCuerpo, float tiempoSeg, int enMovimiento);

#endif