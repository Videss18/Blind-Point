#include "cinematica.h"
#include "camara_y_luz.h"
#include <stdio.h>
#include <string.h>
#include <GL/freeglut.h>

static float interpolar(float a, float b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return a + (b - a) * t;
}

void iniciarCine(EstCine *cine, float limiteSala) {
    if (!cine) return;
    cine->tmActual = 0.0f;
    cine->durTotal = 9.0f;

    cine->ladronX = 0.0f;
    cine->ladronZ = limiteSala + 1.2f; // Viene entrando desde la puerta
    cine->ladronAng = 180.0f;     // Mirando hacia el interior (-Z)
    cine->ladronMovi = 1;

    cine->villanoAng = 180.0f;    // De frente hacia la entrada al inicio
    cine->blendRostro = 0.25f;

    cine->camX = 2.8f;
    cine->camY = 3.2f;
    cine->camZ = limiteSala + 3.2f;
    cine->miraX = 0.0f;
    cine->miraY = 1.0f;
    cine->miraZ = 0.0f;

    snprintf(cine->sub, sizeof(cine->sub),
             "El ladron cruza la puerta en silencio buscando el botin...");
    cine->end = 0;
}

int actCine(EstCine *cine, float dt, float limiteSala) {
    if (!cine || cine->end) return 1;
    if (dt < 0.0f) dt = 0.0f;

    cine->tmActual += dt;
    float t = cine->tmActual;

    // Fase 1 (0.0s - 3.0s): Entra por la puerta hacia el centro de la sala
    if (t < 3.0f) {
        float p = t / 3.0f;
        cine->ladronX = interpolar(0.0f, -0.8f, p);
        cine->ladronZ = interpolar(limiteSala + 1.2f, 1.6f, p);
        cine->ladronAng = 180.0f;
        cine->ladronMovi = 1;

        cine->villanoAng = interpolar(180.0f, 145.0f, p);
        cine->blendRostro = interpolar(0.2f, 0.5f, p);

        cine->camX = interpolar(2.8f, 1.5f, p);
        cine->camY = interpolar(3.2f, 2.5f, p);
        cine->camZ = interpolar(limiteSala + 3.2f, 5.5f, p);
        cine->miraX = -0.4f;
        cine->miraY = 1.1f;
        cine->miraZ = -0.5f;

        snprintf(cine->sub, sizeof(cine->sub),
                 "Un paso en falso y Daredevil escuchara cada movimiento.");
    }
    // Fase 2 (3.0s - 6.2s): Daredevil gira y tensa el rostro al percibir presencia
    else if (t < 6.2f) {
        float p = (t - 3.0f) / 3.2f;
        cine->ladronX = interpolar(-0.8f, -1.2f, p);
        cine->ladronZ = interpolar(1.6f, 0.9f, p);
        cine->ladronAng = interpolar(180.0f, 155.0f, p);
        cine->ladronMovi = (p < 0.5f) ? 1 : 0;

        cine->villanoAng = interpolar(145.0f, 180.0f, p);
        cine->blendRostro = interpolar(0.5f, 1.0f, p);

        cine->camX = interpolar(1.5f, 0.0f, p);
        cine->camY = interpolar(2.5f, 2.2f, p);
        cine->camZ = interpolar(5.5f, 2.2f, p);
        cine->miraX = 0.0f;
        cine->miraY = 1.6f;
        cine->miraZ = -3.4f;

        snprintf(cine->sub, sizeof(cine->sub),
                 "Daredevil agudiza el oido... cuando gire, quedate congelado.");
    }
    // Fase 3 (6.2s - 9.0s): Encuadre tactico antes de tomar el control
    else if (t < cine->durTotal) {
        float p = (t - 6.2f) / (cine->durTotal - 6.2f);
        cine->ladronMovi = 0;
        cine->villanoAng = interpolar(180.0f, 0.0f, p);
        cine->blendRostro = interpolar(1.0f, 0.1f, p);

        cine->camX = interpolar(0.0f, 0.0f, p);
        cine->camY = interpolar(2.2f, 6.5f, p);
        cine->camZ = interpolar(2.2f, 9.5f, p);
        cine->miraX = 0.0f;
        cine->miraY = 0.5f;
        cine->miraZ = 0.0f;

        snprintf(cine->sub, sizeof(cine->sub),
                 "Es tu turno: roba todos los objetos y no te muevas en LUZ ROJA.");
    }
    else {
        cine->end = 1;
        return 1;
    }

    return 0;
}

void dibujarSubCine(const EstCine *cine, int ancho, int alto) {
    if (!cine) return;

    setOrtog2D(ancho, alto);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // Franja inferior para subtitulos
    glColor3f(0.05f, 0.05f, 0.08f);
    glBegin(GL_QUADS);
        glVertex2f(30.0f, 24.0f);
        glVertex2f(ancho - 30.0f, 24.0f);
        glVertex2f(ancho - 30.0f, 84.0f);
        glVertex2f(30.0f, 84.0f);
    glEnd();

    glColor3f(0.96f, 0.92f, 0.72f);
    dibujarTexto2D(48.0f, 52.0f, cine->sub, GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.75f, 0.78f, 0.85f);
    dibujarTexto2D(48.0f, 32.0f, "Cinematica inicial  |  Presiona ESPACIO o ENTER para saltar al juego", GLUT_BITMAP_9_BY_15);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void dibujarMenuPrincipal(int ancho, int alto) {
    setOrtog2D(ancho, alto);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    glColor3f(0.06f, 0.05f, 0.11f);
    glBegin(GL_QUADS);
        glVertex2f(0.0f, 0.0f);
        glVertex2f((float)ancho, 0.0f);
        glVertex2f((float)ancho, (float)alto);
        glVertex2f(0.0f, (float)alto);
    glEnd();

    glColor3f(0.88f, 0.22f, 0.35f);
    dibujarTexto2D(ancho * 0.5f - 130.0f, alto * 0.65f, "BLIND-POINT", GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.92f, 0.92f, 0.96f);
    dibujarTexto2D(ancho * 0.5f - 165.0f, alto * 0.52f, "ENTER o ESPACIO: Ver cinematica e iniciar", GLUT_BITMAP_9_BY_15);
    dibujarTexto2D(ancho * 0.5f - 165.0f, alto * 0.47f, "J: Ir directo a jugar (saltar cinematica)", GLUT_BITMAP_9_BY_15);
    dibujarTexto2D(ancho * 0.5f - 165.0f, alto * 0.42f, "Flechas: Mover ladron  |  WASD/QE: Camara", GLUT_BITMAP_9_BY_15);
    dibujarTexto2D(ancho * 0.5f - 165.0f, alto * 0.37f, "P: Pausa  |  R: Reiniciar  |  ESC: Salir", GLUT_BITMAP_9_BY_15);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void dibujarInterfazJuego(estGame estado,
                          estVig vigilancia,
                          int objRobados,
                          int totalObj,
                          const nodoCola *colaFrente,
                          int ancho,
                          int alto) {
    setOrtog2D(ancho, alto);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    if (vigilancia == LUZ_VERDE) {
        glColor3f(0.20f, 0.92f, 0.38f);
        dibujarTexto2D(24.0f, alto - 32.0f, "SEMAFORO: LUZ VERDE (Avanza y roba)", GLUT_BITMAP_HELVETICA_18);
    } else {
        glColor3f(0.98f, 0.24f, 0.24f);
        dibujarTexto2D(24.0f, alto - 32.0f, "SEMAFORO: LUZ ROJA (NO TE MUEVAS!)", GLUT_BITMAP_HELVETICA_18);
    }

    char lineaEst[160];
    snprintf(lineaEst, sizeof(lineaEst),
             "Botin: %d / %d   |   Flechas: Mover   |   WASD/QE: Camara   |   P: Pausa   |   R: Reiniciar",
             objRobados, totalObj);
    glColor3f(0.92f, 0.92f, 0.96f);
    dibujarTexto2D(24.0f, alto - 58.0f, lineaEst, GLUT_BITMAP_9_BY_15);

    if (colaFrente != NULL) {
        char lineaEvento[240];
        snprintf(lineaEvento, sizeof(lineaEvento), "Evento: %s", colaFrente->texto);
        glColor3f(0.76f, 0.72f, 0.96f);
        dibujarTexto2D(24.0f, 26.0f, lineaEvento, GLUT_BITMAP_9_BY_15);
    }

    if (estado == EST_PAUSA) {
        glColor3f(1.0f, 0.85f, 0.22f);
        dibujarTexto2D(ancho * 0.5f - 110.0f, alto * 0.5f, "PAUSA - Presiona P para continuar", GLUT_BITMAP_HELVETICA_18);
    } else if (estado == EST_VIC) {
        glColor3f(0.25f, 0.96f, 0.48f);
        dibujarTexto2D(ancho * 0.5f - 165.0f, alto * 0.5f, "VICTORIA! Robaste todo sin ser detectado (R para repetir)", GLUT_BITMAP_HELVETICA_18);
    } else if (estado == EST_DERR) {
        glColor3f(1.0f, 0.24f, 0.24f);
        dibujarTexto2D(ancho * 0.5f - 170.0f, alto * 0.5f, "DERROTA! Te detectaron en LUZ ROJA (R para repetir)", GLUT_BITMAP_HELVETICA_18);
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}