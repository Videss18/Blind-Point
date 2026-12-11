#ifndef ESCENA_Y_LADRON_H
#define ESCENA_Y_LADRON_H

#include "estados_y_datos.h"

//Devuelve muros en el escenario segun el tipo de sala
int murosEscenario(tEscena escenario, float limiteSala, muroBloque *outMuros, int maxMuros);

//Dibuja el escenario, muros interiores y los lingotes de oro robables en sus posiciones
void dibujarEscenaObj(float limiteSala, tEscena escenario, objRobo *listaObj, float tiempoSeg, int salidaLista);

//Dibuja el ladron articulado y con animaciones
void dibujarLadron(float x, float y, float z, float anguloCuerpo, float tiempoSeg, int enMovimiento);

#endif