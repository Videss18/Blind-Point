#include "escena_y_ladron.h"
#include "camara_y_luz.h"
#include <GL/freeglut.h>
#include <math.h>

void dibujarEscenaObj(float limiteSala, objRobo *listaObj, float tiempoSeg) {
    // 1. Piso delimitado de la habitacion
    glPushMatrix();
    aplicarMaterial(0.26f, 0.27f, 0.34f, 20.0f);
    glTranslatef(0.0f, 0.0f, 0.0f);
    glScalef(limiteSala * 2.0f, 0.2f, limiteSala * 2.0f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 2. Muro trasero de referencia para delimitar el espacio
    glPushMatrix();
    aplicarMaterial(0.18f, 0.19f, 0.26f, 15.0f);
    glTranslatef(0.0f, 1.5f, -limiteSala);
    glScalef(limiteSala * 2.0f, 3.0f, 0.3f);
    glutSolidCube(1.0);
    glPopMatrix();

    // 3. Muros laterales sencillos para cerrar visualmente el escenario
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

    // 4. Objetos a robar (solo se dibujan si aun no han sido robados)
    objRobo *actual = listaObj;
    while (actual != NULL) {
        if (!actual->robado) {
            glPushMatrix();
            aplicarMaterial(0.92f, 0.74f, 0.16f, 85.0f);
            glTranslatef(actual->x, actual->y, actual->z);
            glRotatef(tiempoSeg * 40.0f, 0.0f, 1.0f, 0.0f);
            glutSolidOctahedron();
            glPopMatrix();
        }
        actual = actual->sig;
    }
}

void dibujarLadronArticulado(float x, float y, float z, float anguloCuerpo, float tiempoSeg, int enMovimiento) {
    float balanceo = enMovimiento ? sinf(tiempoSeg * 10.0f) * 28.0f : 0.0f;
    float pasoY    = enMovimiento ? fabsf(sinf(tiempoSeg * 10.0f)) * 0.06f : 0.0f;

    glPushMatrix();
    glTranslatef(x, y + pasoY, z);
    glRotatef(anguloCuerpo, 0.0f, 1.0f, 0.0f);

    // Torso (referencia principal del cuerpo)
    glPushMatrix();
    aplicarMaterial(0.18f, 0.14f, 0.28f, 40.0f);
    glTranslatef(0.0f, 0.85f, 0.0f);
    glScalef(0.45f, 0.65f, 0.25f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Cabeza / capucha
    glPushMatrix();
    aplicarMaterial(0.12f, 0.10f, 0.20f, 50.0f);
    glTranslatef(0.0f, 1.38f, 0.0f);
    glutSolidSphere(0.22, 16, 16);
    glPopMatrix();

    // Brazo izquierdo (articulado en el hombro)
    glPushMatrix();
    aplicarMaterial(0.24f, 0.18f, 0.36f, 35.0f);
    glTranslatef(-0.32f, 1.10f, 0.0f);
    glRotatef(balanceo, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.22f, 0.0f);
    glScalef(0.14f, 0.45f, 0.14f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Brazo derecho (articulado en sentido opuesto)
    glPushMatrix();
    aplicarMaterial(0.24f, 0.18f, 0.36f, 35.0f);
    glTranslatef(0.32f, 1.10f, 0.0f);
    glRotatef(-balanceo, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.22f, 0.0f);
    glScalef(0.14f, 0.45f, 0.14f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Pierna izquierda (articulada en la cadera)
    glPushMatrix();
    aplicarMaterial(0.14f, 0.14f, 0.22f, 30.0f);
    glTranslatef(-0.13f, 0.52f, 0.0f);
    glRotatef(-balanceo, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.25f, 0.0f);
    glScalef(0.16f, 0.50f, 0.16f);
    glutSolidCube(1.0);
    glPopMatrix();

    // Pierna derecha (articulada en la cadera)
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