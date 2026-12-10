#include <GL/freeglut.h>
#include <stdio.h>
#include <stdbool.h>
#include "estados_y_datos.h"
#include "camara_y_luz.h"
#include "rostro_diablo.h"
#include "escena_y_ladron.h"
#include "reglas.h"
#include "cinematica.h"

#define ANCHO_VENTANA 1024
#define ALTO_VENTANA  768
#define LIMITE_SALA   4.5f

static estGame estActual = EST_MENU;
static nodoPila *pilaEstados = NULL;
static nodoCola *colaEventosFrente = NULL;
static nodoCola *colaEventosFondo = NULL;
static objRobo *listaObj = NULL;
static ContextoReglas reglas;
static EstCine cinematica;

static float tmSeg = 0.0f;

// Camara 3D en partida
static float camX = 0.0f;
static float camY = 6.5f;
static float camZ = 9.5f;
static float miraX = 0.0f;
static float miraY = 0.5f;
static float miraZ = 0.0f;

// Ladron
static float ladronX = 0.0f;
static float ladronY = 0.1f;
static float ladronZ = 2.8f;
static float ladronAng = 180.0f;
static int ladronMovi = 0;
static int ticksSinMover = 0;

static void cargarObjetosIniciales(void) {
    freeObj(&listaObj);
    addObjRobo(&listaObj, 1, -2.2f, 0.45f,  1.2f, 0.65f);
    addObjRobo(&listaObj, 2,  2.2f, 0.45f,  0.4f, 0.65f);
    addObjRobo(&listaObj, 3,  0.0f, 0.45f, -1.6f, 0.65f);
    initReglas(&reglas, 3);
}

static void prepararPartida(void) {
    ladronX = 0.0f;
    ladronY = 0.1f;
    ladronZ = 2.8f;
    ladronAng = 180.0f;
    ladronMovi = 0;
    ticksSinMover = 0;
    cargarObjetosIniciales();
    cleanCola(&colaEventosFrente, &colaEventosFondo);
    insertEvento(&colaEventosFrente, &colaEventosFondo, "LUZ VERDE: avanza y roba los 3 objetos.");
}

static void iniciarFlujoCinematica(void) {
    prepararPartida();
    iniciarCine(&cinematica, LIMITE_SALA);
    pushEstado(&pilaEstados, estActual);
    estActual = EST_CINE;
}

static void iniciarFlujoJuegoDirecto(void) {
    prepararPartida();
    estActual = EST_JUG;
}

void reshape(int w, int h) {
    if (h <= 0) h = 1;
    glViewport(0, 0, w, h);
    setPers(w, h, 60.0f);
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (estActual == EST_MENU) {
        dibujarMenuPrincipal(ANCHO_VENTANA, ALTO_VENTANA);
        glutSwapBuffers();
        return;
    }

    setPers(ANCHO_VENTANA, ALTO_VENTANA, 60.0f);
    glLoadIdentity();

    if (estActual == EST_CINE) {
        gluLookAt(cinematica.camX, cinematica.camY, cinematica.camZ,
                  cinematica.miraX, cinematica.miraY, cinematica.miraZ,
                  0.0, 1.0, 0.0);
        configLuces(0.0f, 1.8f, -3.4f, 1.1f);

        dibujarEscenaObj(LIMITE_SALA, listaObj, tmSeg);

        glPushMatrix();
        glTranslatef(0.0f, 1.85f, -3.4f);
        glRotatef(cinematica.villanoAng, 0.0f, 1.0f, 0.0f);
        glScalef(1.1f, 1.1f, 1.1f);
        dibujarRostroDiablo(cinematica.blendRostro, 0);
        glPopMatrix();

        dibujarLadron(cinematica.ladronX, ladronY, cinematica.ladronZ,
                               cinematica.ladronAng, tmSeg, cinematica.ladronMovi);

        dibujarSubCine(&cinematica, ANCHO_VENTANA, ALTO_VENTANA);
    } else {
        gluLookAt(camX, camY, camZ,
                  miraX, miraY, miraZ,
                  0.0, 1.0, 0.0);
        configLuces(0.0f, 1.6f, -3.5f, 1.0f);

        dibujarEscenaObj(LIMITE_SALA, listaObj, tmSeg);

        glPushMatrix();
        glTranslatef(0.0f, 1.85f, -3.4f);
        glRotatef(reglas.angVillano, 0.0f, 1.0f, 0.0f);
        glScalef(1.1f, 1.1f, 1.1f);
        dibujarRostroDiablo(reglas.blendAlerta, 0);
        glPopMatrix();

        dibujarLadron(ladronX, ladronY, ladronZ, ladronAng, tmSeg, ladronMovi);

        dibujarInterfazJuego(estActual,
                             reglas.vigilancia,
                             reglas.objRobados,
                             reglas.totalObj,
                             colaEventosFrente,
                             ANCHO_VENTANA,
                             ALTO_VENTANA);
    }

    glutSwapBuffers();
}

void timer(int valor) {
    (void)valor;
    float dt = 0.016f;
    tmSeg += dt;

    if (estActual == EST_CINE) {
        if (actCine(&cinematica, dt, LIMITE_SALA)) {
            estActual = EST_JUG;
        }
    } else if (estActual == EST_JUG) {
        float xPrev = ladronX;
        float zPrev = ladronZ;
        estVig luzPrevia = reglas.vigilancia;
        int robadosPrevios = reglas.objRobados;

        actSemaforoVigia(&reglas, dt);
        if (reglas.vigilancia != luzPrevia) {
            if (reglas.vigilancia == LUZ_ROJA) {
                insertEvento(&colaEventosFrente, &colaEventosFondo, "LUZ ROJA: Daredevil vigila, congelate!");
            } else {
                insertEvento(&colaEventosFrente, &colaEventosFondo, "LUZ VERDE: puedes moverte y robar.");
            }
        }

        int resultado = evaluarFrameReglas(&reglas,
                                           listaObj,
                                           LIMITE_SALA,
                                           &ladronX, &ladronZ,
                                           xPrev, zPrev,
                                           ladronMovi);

        if (reglas.objRobados > robadosPrevios) {
            char msg[120];
            snprintf(msg, sizeof(msg), "Objeto robado (%d/%d).", reglas.objRobados, reglas.totalObj);
            insertEvento(&colaEventosFrente, &colaEventosFondo, msg);
        }

        if (resultado == -1) {
            insertEvento(&colaEventosFrente, &colaEventosFondo, "Te detectaron moviendote en LUZ ROJA.");
            pushEstado(&pilaEstados, estActual);
            estActual = EST_DERR;
        } else if (resultado == 1) {
            insertEvento(&colaEventosFrente, &colaEventosFondo, "Robaste todos los objetos sin ser detectado.");
            pushEstado(&pilaEstados, estActual);
            estActual = EST_VIC;
        }

        if (ladronMovi) {
            ticksSinMover++;
            if (ticksSinMover > 6) {
                ladronMovi = 0;
                ticksSinMover = 0;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, timer, 0);
}

void teclado(unsigned char key, int x, int y) {
    (void)x;
    (void)y;
    switch (key) {
        case 13:
        case ' ':
            if (estActual == EST_MENU) {
                iniciarFlujoCinematica();
            } else if (estActual == EST_CINE) {
                estActual = EST_JUG;
            }
            break;
        case 'j': case 'J':
            if (estActual == EST_MENU) {
                iniciarFlujoJuegoDirecto();
            }
            break;
        case 'w': case 'W': camZ -= 0.4f; break;
        case 's': case 'S': camZ += 0.4f; break;
        case 'a': case 'A': camX -= 0.4f; break;
        case 'd': case 'D': camX += 0.4f; break;
        case 'q': case 'Q': camY += 0.4f; break;
        case 'e': case 'E': if (camY > 1.2f) camY -= 0.4f; break;
        case 'p': case 'P':
            if (estActual == EST_JUG) {
                pushEstado(&pilaEstados, estActual);
                estActual = EST_PAUSA;
            } else if (estActual == EST_PAUSA) {
                estActual = popEstado(&pilaEstados);
            }
            break;
        case 'r': case 'R':
            iniciarFlujoJuegoDirecto();
            break;
        case 27:
            freeObj(&listaObj);
            cleanPila(&pilaEstados);
            cleanCola(&colaEventosFrente, &colaEventosFondo);
            glutLeaveMainLoop();
            break;
    }
    glutPostRedisplay();
}

void teclasEspeciales(int key, int x, int y) {
    (void)x;
    (void)y;
    if (estActual != EST_JUG) return;

    float paso = 0.22f;
    ladronMovi = 1;
    ticksSinMover = 0;

    switch (key) {
        case GLUT_KEY_UP:
            ladronZ -= paso;
            ladronAng = 180.0f;
            break;
        case GLUT_KEY_DOWN:
            ladronZ += paso;
            ladronAng = 0.0f;
            break;
        case GLUT_KEY_LEFT:
            ladronX -= paso;
            ladronAng = -90.0f;
            break;
        case GLUT_KEY_RIGHT:
            ladronX += paso;
            ladronAng = 90.0f;
            break;
        default:
            ladronMovi = 0;
            break;
    }
    glutPostRedisplay();
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(ANCHO_VENTANA, ALTO_VENTANA);
    glutCreateWindow("Blind-Point - Daredevil vs Thief");

    glEnable(GL_DEPTH_TEST);
    glShadeModel(GL_SMOOTH);
    glClearColor(0.08f, 0.08f, 0.12f, 1.0f);

    initRostroDiablo();
    cargarObjetosIniciales();

    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclasEspeciales);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}