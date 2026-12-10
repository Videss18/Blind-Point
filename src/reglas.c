#include "reglas.h"
#include <math.h>
#include <stddef.h>

void initReglas(ContextoReglas *reglas, int totalObjetos) {
    if (!reglas) return;
    reglas->vigilancia = LUZ_VERDE;
    reglas->tempFase = 0.0f;
    reglas->durVerde = 3.2f;
    reglas->durRoja = 2.2f;
    reglas->angVillano = 0.0f;
    reglas->blendAlerta = 0.0f;
    reglas->objRobados = 0;
    reglas->totalObj = totalObjetos;
}

void actSemaforoVigia(ContextoReglas *reglas, float dt) {
    if (!reglas || dt <= 0.0f) return;

    reglas->tempFase += dt;

    if (reglas->vigilancia == LUZ_VERDE) {
        if (reglas->tempFase >= reglas->durVerde) {
            reglas->vigilancia = LUZ_ROJA;
            reglas->tempFase = 0.0f;
        }
    } else {
        if (reglas->tempFase >= reglas->durRoja) {
            reglas->vigilancia = LUZ_VERDE;
            reglas->tempFase = 0.0f;
        }
    }

    //Giro y alerta
    float objetivoAngulo = (reglas->vigilancia == LUZ_ROJA) ? 180.0f : 0.0f;
    float objetivoAlerta = (reglas->vigilancia == LUZ_ROJA) ? 1.0f : 0.0f;
    float velocidad = 6.0f * dt;
    if (velocidad > 1.0f) velocidad = 1.0f;

    reglas->angVillano += (objetivoAngulo - reglas->angVillano) * velocidad;
    reglas->blendAlerta  += (objetivoAlerta - reglas->blendAlerta) * velocidad;
}


int evaluarFrameReglas(ContextoReglas *reglas,
                       objRobo *listaObj,
                       float limiteSala,
                       float *x, float *z,
                       float xAnt, float zAnt,
                       int enMov) {
    if (!reglas || !x || !z) return 0;

    //1. Mantener al ladron dentro de los limites de la habitacion
    float margen = 0.55f;
    float maxCoord = limiteSala - margen;
    if (*x < -maxCoord) *x = -maxCoord;
    if (*x >  maxCoord) *x =  maxCoord;
    if (*z < -maxCoord) *z = -maxCoord;
    if (*z >  maxCoord) *z =  maxCoord;

    //2. Detectar movimiento real durante LUZ_ROJA
    float dx = *x - xAnt;
    float dz = *z - zAnt;
    float desplazo = sqrtf(dx * dx + dz * dz);
    if (reglas->vigilancia == LUZ_ROJA && (enMov || desplazo > 0.01f)) {
        return -1;
    }

    // 3. Revisar si el ladron alcanza algun objeto no robado
    objRobo *actual = listaObj;
    while (actual != NULL) {
        if (!actual->robado) {
            float ox = actual->x - (*x);
            float oz = actual->z - (*z);
            float dist = sqrtf(ox * ox + oz * oz);
            if (dist <= actual->radio + 0.55f) {
                actual->robado = true;
                reglas->objRobados++;
            }
        }
        actual = actual->sig;
    }

    // 4. Comprobar condicion de victoria
    if (reglas->totalObj > 0 && reglas->objRobados >= reglas->totalObj) {
        return 1;
    }

    return 0;
}