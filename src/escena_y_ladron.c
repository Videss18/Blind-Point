#include "escena_y_ladron.h"
#include "camara_y_luz.h"
#include <GL/freeglut.h>
#include <math.h>

int murosEscenario(tEscena escenario, float limiteSala, muroBloque *outMuros, int maxMuros) {
    if (!outMuros || maxMuros <= 0) return 0;
    int count = 0;

    if (escenario == ESC_SALA_PRINCIPAL) {
        if (count < maxMuros) {
            outMuros[count++] = (muroBloque){0.0f, 0.85f, 0.4f, 1.8f, 1.7f, 0.28f};
        }
    } else if (escenario == ESC_PASILLO_MUROS) {
        if (count < maxMuros) {
            outMuros[count++] = (muroBloque){-1.7f, 0.85f, 0.8f, 1.9f, 1.7f, 0.28f};
        }
        if (count < maxMuros) {
            outMuros[count++] = (muroBloque){ 1.7f, 0.85f, -0.7f, 1.9f, 1.7f, 0.28f};
        }
    } else if (escenario == ESC_BOVEDA_DOBLE) {
        if (count < maxMuros) {
            outMuros[count++] = (muroBloque){-1.6f, 0.85f, 0.5f, 1.6f, 1.7f, 0.28f};
        }
        if (count < maxMuros) {
            outMuros[count++] = (muroBloque){ 1.6f, 0.85f, 0.5f, 1.6f, 1.7f, 0.28f};
        }
        if (count < maxMuros) {
            outMuros[count++] = (muroBloque){ 0.0f, 0.85f, -1.2f, 2.0f, 1.7f, 0.28f};
        }
    }

    (void)limiteSala;
    return count;
}

static void dibujarLingoteOro(float x, float y, float z, float tiempoSeg) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(tiempoSeg * 35.0f, 0.0f, 1.0f, 0.0f);

    //Base del lingote
    glPushMatrix();
    aplicarMaterial(0.96f, 0.78f, 0.14f, 100.0f);
    glScalef(0.36f, 0.14f, 0.18f);
    glutSolidCube(1.0);
    glPopMatrix();

    //Parte superior del lingote
    glPushMatrix();
    aplicarMaterial(1.0f, 0.86f, 0.28f, 110.0f);
    glTranslatef(0.0f, 0.09f, 0.0f);
    glScalef(0.28f, 0.06f, 0.12f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPopMatrix();
}

void dibujarEscenaObj(float limiteSala, tEscena escenario, objRobo *listaObj, float tiempoSeg, int salidaLista) {
    //1. Piso delimitado de la habitacion
    glPushMatrix();
    aplicarMaterial(0.24f, 0.25f, 0.32f, 20.0f);
    glTranslatef(0.0f, 0.0f, 0.0f);
    glScalef(limiteSala * 2.0f, 0.2f, limiteSala * 2.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    //2. Muro trasero de referencia para delimitar el espacio
    glPushMatrix();
    aplicarMaterial(0.18f, 0.19f, 0.26f, 15.0f);
    glTranslatef(0.0f, 1.5f, -limiteSala);
    glScalef(limiteSala * 2.0f, 3.0f, 0.3f);
    glutSolidCube(1.0);
    glPopMatrix();

    //3. Muros laterales exteriores
    glPushMatrix();
    aplicarMaterial(0.16f, 0.17f, 0.24f, 12.0f);
    glTranslatef(-limiteSala, 1.2f, 0.0f);
    glScalef(0.25f, 2.4f, limiteSala * 2.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    aplicarMaterial(0.16f, 0.17f, 0.24f, 12.0f);
    glTranslatef(limiteSala, 1.2f, 0.0f);
    glScalef(0.25f, 2.4f, limiteSala * 2.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 4. Muros interiores segun el escenario (dan cobertura y delimitan rutas)
    muroBloque muros[6];
    int numMuros = murosEscenario(escenario, limiteSala, muros, 6);
    for (int i = 0; i < numMuros; i++) {
        glPushMatrix();
        aplicarMaterial(0.28f, 0.24f, 0.36f, 25.0f);
        glTranslatef(muros[i].cx, muros[i].cy, muros[i].cz);
        glScalef(muros[i].sx, muros[i].sy, muros[i].sz);
        glutSolidCube(1.0);
        glPopMatrix();
    }

    // Puerta de entrada / salida al frente de la sala
    glPushMatrix();
    if (salidaLista) aplicarMaterial(0.20f, 0.90f, 0.42f, 60.0f);
    else             aplicarMaterial(0.45f, 0.30f, 0.18f, 30.0f);
    glTranslatef(0.0f, 0.95f, limiteSala - 0.10f);
    glScalef(1.35f, 1.90f, 0.22f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPushMatrix();
    if (salidaLista) aplicarMaterial(0.25f, 0.95f, 0.45f, 45.0f);
    else             aplicarMaterial(0.55f, 0.45f, 0.20f, 25.0f);
    glTranslatef(0.0f, 0.12f, limiteSala - 0.65f);
    glScalef(1.50f, 0.04f, 0.70f);
    glutSolidCube(1.0);
    glPopMatrix();

    //5. Lingotes de oro pendientes de robar
    objRobo *actual = listaObj;
    while (actual != NULL) {
        if (!actual->robado) {
            dibujarLingoteOro(actual->x, actual->y, actual->z, tiempoSeg);
        }
        actual = actual->sig;
    }
}

void dibujarLadron(float x, float y, float z, float anguloCuerpo, float tiempoSeg, int enMovimiento) {
    float balanceo = enMovimiento ? sinf(tiempoSeg * 10.0f) * 28.0f : 0.0f;
    float pasoY    = enMovimiento ? fabsf(sinf(tiempoSeg * 10.0f)) * 0.06f : 0.0f;

    glPushMatrix();
    glTranslatef(x, y + pasoY, z);
    glRotatef(anguloCuerpo, 0.0f, 1.0f, 0.0f);

    //Torso
    glPushMatrix();
    aplicarMaterial(0.18f, 0.14f, 0.28f, 40.0f);
    glTranslatef(0.0f, 0.85f, 0.0f);
    glScalef(0.45f, 0.65f, 0.25f);
    glutSolidCube(1.0);
    glPopMatrix();

    //Cabeza
    glPushMatrix();
    aplicarMaterial(0.12f, 0.10f, 0.20f, 50.0f);
    glTranslatef(0.0f, 1.38f, 0.0f);
    glutSolidSphere(0.22, 16, 16);
    glPopMatrix();

    //Brazo izquierdo
    glPushMatrix();
    aplicarMaterial(0.24f, 0.18f, 0.36f, 35.0f);
    glTranslatef(-0.32f, 1.10f, 0.0f);
    glRotatef(balanceo, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.22f, 0.0f);
    glScalef(0.14f, 0.45f, 0.14f);
    glutSolidCube(1.0);
    glPopMatrix();

    //Brazo derecho
    glPushMatrix();
    aplicarMaterial(0.24f, 0.18f, 0.36f, 35.0f);
    glTranslatef(0.32f, 1.10f, 0.0f);
    glRotatef(-balanceo, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.22f, 0.0f);
    glScalef(0.14f, 0.45f, 0.14f);
    glutSolidCube(1.0);
    glPopMatrix();

    //Pierna izquierda
    glPushMatrix();
    aplicarMaterial(0.14f, 0.14f, 0.22f, 30.0f);
    glTranslatef(-0.13f, 0.52f, 0.0f);
    glRotatef(-balanceo, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.25f, 0.0f);
    glScalef(0.16f, 0.50f, 0.16f);
    glutSolidCube(1.0);
    glPopMatrix();

    //Pierna derecha
    glPushMatrix();
    aplicarMaterial(0.14f, 0.14f, 0.22f, 30.0f);
    glTranslatef(0.13f, 0.52f, 0.0f);
    glRotatef(balanceo, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.25f, 0.0f);
    glScalef(0.16f, 0.50f, 0.16f);
    glutSolidCube(1.0);
    glPopMatrix();

    glPopMatrix();
}