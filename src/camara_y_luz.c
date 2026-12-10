#include "camara_y_luz.h"

void setPers(int ancho, int alto, float fovGrados) {
    if (alto <= 0) alto = 1;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(fovGrados, (double)ancho / (double)alto, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void setOrtog2D(int ancho, int alto) {
    if (alto <= 0) alto = 1;
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0.0, (double)ancho, 0.0, (double)alto);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void dibujarTexto2D(float x, float y, const char *texto, void *fuente) {
    if (!texto) return;
    glRasterPos2f(x, y);
    for (const char *p = texto; *p != '\0'; p++) {
        glutBitmapCharacter(fuente, *p);
    }
}