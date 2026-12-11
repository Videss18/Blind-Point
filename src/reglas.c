#include "reglas.h"
#include <math.h>
#include <stddef.h>

#ifndef M_PI
#define M_PI 3.1416
#endif

void initReglas(ContxtReglas *reglas, lvlDif dif, tEscena esc, int totalObjetos, float limiteSala) {
    if (!reglas) return;
    reglas->vigilancia = LUZ_VERDE;
    reglas->dif = dif;
    reglas->escena = esc;
    reglas->tempFase = 0.0f;

    if (dif == DIF_FACIL) {
        reglas->durVerde = 4.0f;
        reglas->durRoja  = 1.8f;
        reglas->velGiro  = 4.2f;
    } else if (dif == DIF_DIFICIL) {
        reglas->durVerde = 2.4f;
        reglas->durRoja  = 2.6f;
        reglas->velGiro  = 8.5f;
    } else {
        reglas->durVerde = 3.2f;
        reglas->durRoja  = 2.2f;
        reglas->velGiro  = 6.0f;
    }

    reglas->angVillano = 180.0f;
    reglas->angObjetivo = 180.0f;
    reglas->blendAlerta = 0.0f;
    reglas->objRobados = 0;
    reglas->totalObj = totalObjetos;
    reglas->botinListo = 0;
    reglas->puertaX = 0.0f;
    reglas->puertaZ = limiteSala - 0.35f;
    reglas->radioPuerta = 0.95f;
}

static float angLadron(float vx, float vz, float lx, float lz) {
    float dx = lx - vx;
    float dz = lz - vz;
    float rad = atan2f(dx, dz);
    float deg = rad * (180.0f / (float)M_PI);
    return deg;
}

void actSemaforoVigia(ContxtReglas *reglas, float dt, float ladronX, float ladronZ, float villanoX, float villanoZ) {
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

    if (reglas->vigilancia == LUZ_ROJA) {
        // En dificil y boveda doble, la cabeza gira hacia la direccion del ladron
        if (reglas->dif == DIF_DIFICIL || reglas->escena == ESC_BOVEDA_DOBLE) {
            reglas->angObjetivo = angLadron(villanoX, villanoZ, ladronX, ladronZ);
        } else {
            reglas->angObjetivo = 180.0f;
        }
    } else {
        // En luz verde mira hacia el fondo/otro lado (o barre suavemente en dificil)
        if (reglas->dif == DIF_DIFICIL) {
            reglas->angObjetivo = sinf(reglas->tempFase * 2.5f) * 35.0f;
        } else {
            reglas->angObjetivo = 0.0f;
        }
    }

    float objetivoAlerta = (reglas->vigilancia == LUZ_ROJA) ? 1.0f : 0.0f;
    float paso = reglas->velGiro * dt;
    if (paso > 1.0f) paso = 1.0f;

    reglas->angVillano  += (reglas->angObjetivo - reglas->angVillano) * paso;
    reglas->blendAlerta += (objetivoAlerta - reglas->blendAlerta) * paso;
}

int muroBloqueaLinea(float x1, float z1, float x2, float z2, const muroBloque *muros, int numMuros) {
    if (!muros || numMuros <= 0) return 0;

    //Muestreo de 24 puntos a lo largo del segmento entre el villano y el ladron
    const int pasos = 24;
    for (int i = 1; i < pasos; i++) {
        float t = (float)i / (float)pasos;
        float px = x1 + (x2 - x1) * t;
        float pz = z1 + (z2 - z1) * t;

        for (int m = 0; m < numMuros; m++) {
            float hx = muros[m].sx * 0.5f;
            float hz = muros[m].sz * 0.5f;
            if (fabsf(px - muros[m].cx) <= hx && fabsf(pz - muros[m].cz) <= hz) {
                return 1;
            }
        }
    }
    return 0;
}

static void rColisionMuros(float *x, float *z, float radioLadron, const muroBloque *muros, int numMuros) {
    if (!muros || numMuros <= 0) return;

    for (int m = 0; m < numMuros; m++) {
        float hx = muros[m].sx * 0.5f + radioLadron;
        float hz = muros[m].sz * 0.5f + radioLadron;
        float dx = *x - muros[m].cx;
        float dz = *z - muros[m].cz;

        if (fabsf(dx) < hx && fabsf(dz) < hz) {
            float penX = hx - fabsf(dx);
            float penZ = hz - fabsf(dz);
            if (penX < penZ) {
                *x += (dx >= 0.0f) ? penX : -penX;
            } else {
                *z += (dz >= 0.0f) ? penZ : -penZ;
            }
        }
    }
}

int evaluarFrameReglas(ContxtReglas *reglas,
                       objRobo *listaObj,
                       const muroBloque *muros,
                       int numMuros,
                       float limiteSala,
                       float *x, float *z,
                       float xAnt, float zAnt,
                       int enMov) {
    if (!reglas || !x || !z) return 0;

    //1. Limites exteriores de la sala
    float margen = 0.55f;
    float maxCoord = limiteSala - margen;
    if (*x < -maxCoord) *x = -maxCoord;
    if (*x >  maxCoord) *x =  maxCoord;
    if (*z < -maxCoord) *z = -maxCoord;
    if (*z >  maxCoord) *z =  maxCoord;

    //2. Colisiones contra muros interiores
    rColisionMuros(x, z, 0.35f, muros, numMuros);

    //3. Detectar movimiento durante LUZ_ROJA solo si no hay muro cubriendo al ladron
    float dx = *x - xAnt;
    float dz = *z - zAnt;
    float desplazo = sqrtf(dx * dx + dz * dz);
    float villanoX = 0.0f;
    float villanoZ = -limiteSala + 0.8f;

    if (reglas->vigilancia == LUZ_ROJA && (enMov || desplazo > 0.01f)) {
        int cubierto = muroBloqueaLinea(villanoX, villanoZ, *x, *z, muros, numMuros);
        if (!cubierto) {
            return -1;
        }
    }

    //4. Recoleccion de lingotes de oro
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

    //5. Victoria al recolectar todos los lingotes y regresar a la puerta
    if (reglas->totalObj > 0 && reglas->objRobados >= reglas->totalObj) {
        reglas->botinListo = 1;
    }

    if (reglas->botinListo) {
        float px = reglas->puertaX - (*x);
        float pz = reglas->puertaZ - (*z);
        if (sqrtf(px * px + pz * pz) <= reglas->radioPuerta) {
            return 1;
        }
    }

    return 0;

    return 0;
}