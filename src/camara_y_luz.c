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

void configLuces(float villanoX, float villanoY, float villanoZ, float intensidadExtra) {
    if (intensidadExtra < 0.0f) intensidadExtra = 0.0f;

    glEnable(GL_LIGHTING);

    //Luz ambiental para la escena general
    glEnable(GL_LIGHT0);
    GLfloat luzAmbiente0[]  = {0.25f * intensidadExtra, 0.25f * intensidadExtra, 0.32f * intensidadExtra, 1.0f};
    GLfloat luzDifusa0[]    = {0.75f * intensidadExtra, 0.75f * intensidadExtra, 0.82f * intensidadExtra, 1.0f};
    GLfloat luzPosicion0[]  = {0.0f, 8.0f, 4.0f, 0.0f}; // w = 0.0 indica luz direccional
    glLightfv(GL_LIGHT0, GL_AMBIENT,  luzAmbiente0);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  luzDifusa0);
    glLightfv(GL_LIGHT0, GL_POSITION, luzPosicion0);

    //Luz puntual para el villano (foco)
    glEnable(GL_LIGHT1);
    GLfloat luzAmbiente1[]  = {0.12f * intensidadExtra, 0.02f * intensidadExtra, 0.02f * intensidadExtra, 1.0f};
    GLfloat luzDifusa1[]    = {1.00f * intensidadExtra, 0.25f * intensidadExtra, 0.25f * intensidadExtra, 1.0f};
    GLfloat luzEspecular1[] = {1.00f * intensidadExtra, 0.80f * intensidadExtra, 0.80f * intensidadExtra, 1.0f};
    GLfloat luzPosicion1[]  = {villanoX, villanoY + 2.2f, villanoZ + 1.5f, 1.0f}; // w = 1.0 indica luz puntual
    glLightfv(GL_LIGHT1, GL_AMBIENT,  luzAmbiente1);
    glLightfv(GL_LIGHT1, GL_DIFFUSE,  luzDifusa1);
    glLightfv(GL_LIGHT1, GL_SPECULAR, luzEspecular1);
    glLightfv(GL_LIGHT1, GL_POSITION, luzPosicion1);
}

//Aplicacion de material a los objetos, con color y brillo
void aplicarMaterial(float r, float g, float b, float brillo) {
    if (brillo < 1.0f) brillo = 1.0f;
    if (brillo > 128.0f) brillo = 128.0f;

    GLfloat amb[]  = {r * 0.25f, g * 0.25f, b * 0.25f, 1.0f};
    GLfloat dif[]  = {r, g, b, 1.0f};
    GLfloat spec[] = {0.85f, 0.85f, 0.85f, 1.0f};

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT,  amb);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE,  dif);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, spec);
    glMaterialf(GL_FRONT_AND_BACK,  GL_SHININESS, brillo);
}