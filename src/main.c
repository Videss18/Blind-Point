#include <GL/freeglut.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>
#include "estados_y_datos.h"
#include "camara_y_luz.h"
#include "rostro_diablo.h"
#include "escena_y_ladron.h"
#include "reglas.h"
#include "cinematica.h"

#define ANCHO_VENTANA 1024
#define ALTO_VENTANA  768
#define LIMITE_SALA   4.5f
#define MAX_MUROS     6

#ifndef M_PI
#define M_PI 3.1416
#endif

static estGame estActual = EST_MENU;
static nodoPila *pilaEstados = NULL;
static nodoArbol *arbolTactica = NULL;
static nodoGrafo grafoSala[4];
static int grafoListo = 0;
static nodoCola *colaEventosFrente = NULL;
static nodoCola *colaEventosFondo = NULL;
static objRobo *listaObj = NULL;
static ContxtReglas reglas;
static EstCine cinematica;

static lvlDif difSelec = DIF_NORMAL;
static tEscena escSelec= ESC_SALA_PRINCIPAL;
static int mostrarCreditosMenu = 0;
static int camaraRostro = 0; // 0 = camara libre/tactica, 1 = camara enfocada en el rostro de Daredevil

static float tmSeg = 0.0f;

//Camara 3D en partida
static float camX = 0.0f;
static float camY = 10.5f;
static float camZ = 5.5f;
static float miraX = 0.0f;
static float miraY = 0.0f;
static float miraZ = 0.0f;

//Posicion del rostro de Daredevil en la sala
static float villanoX = 0.0f;
static float villanoY = 1.85f;
static float villanoZ = -3.7f;

// Ladron
static float ladronX = 0.0f;
static float ladronY = 0.1f;
static float ladronZ = 2.8f;
static float ladronAng = 180.0f;
static int ladronMovi = 0;
static int ticksSinMover = 0;

static void cargarLingotesReglas(void) {
    freeObj(&listaObj);
    int total = 3;

    if (escSelec == ESC_PASILLO_MUROS) {
        addObjRobo(&listaObj, 1, -2.5f, 0.22f,  1.6f, 0.45f);
        addObjRobo(&listaObj, 2,  2.4f, 0.22f,  0.3f, 0.45f);
        addObjRobo(&listaObj, 3,  1.8f, 0.22f, -1.7f, 0.45f);
    } else if (escSelec == ESC_BOVEDA_DOBLE) {
        addObjRobo(&listaObj, 1, -2.4f, 0.22f,  1.4f, 0.45f);
        addObjRobo(&listaObj, 2,  2.4f, 0.22f,  1.4f, 0.45f);
        addObjRobo(&listaObj, 3,  0.0f, 0.22f, -2.1f, 0.45f);
    } else {
        addObjRobo(&listaObj, 1, -2.2f, 0.22f,  1.2f, 0.45f);
        addObjRobo(&listaObj, 2,  2.2f, 0.22f,  0.4f, 0.45f);
        addObjRobo(&listaObj, 3,  0.0f, 0.22f, -1.6f, 0.45f);
    }

    initReglas(&reglas, difSelec, escSelec, total, LIMITE_SALA);
}

static void initEstructurasEscena(void) {
    if (arbolTactica) {
        freeArbol(arbolTactica);
        arbolTactica = NULL;
    }
    arbolTactica = crearNodoArbol("Decision en LUZ ROJA", 0.0f, 1.0f, 0.0f);
    addHijoArbol(arbolTactica, crearNodoArbol("Cubrirse tras muro", 0.0f, 0.85f, 0.4f));
    addHijoArbol(arbolTactica, crearNodoArbol("Quedarse inmovil", 0.0f, 0.1f, 2.8f));

    if (grafoListo) {
        freeGrafoSala(grafoSala, 4);
    }
    initGrafoSala(grafoSala, 4); // 0: Puerta, 1: Cobertura/Muro, 2: Lingotes, 3: Vigia
    addAristaSala(grafoSala, 0, 1);
    addAristaSala(grafoSala, 1, 2);
    addAristaSala(grafoSala, 2, 3);
    addAristaSala(grafoSala, 2, 0);
    grafoListo = 1;
}

static void prepPartida(void) {
    ladronX = 0.0f;
    ladronY = 0.1f;
    ladronZ = 2.8f;
    ladronAng = 180.0f;
    ladronMovi = 0;
    ticksSinMover = 0;
    mostrarCreditosMenu = 0;

    initEstructurasEscena();
    cargarLingotesReglas();
    cleanCola(&colaEventosFrente, &colaEventosFondo);
    insertEvento(&colaEventosFrente, &colaEventosFondo, "LUZ VERDE: avanza y toma los 3 lingotes de oro.");
}

static void iniciarFlujoCinematica(int soloAnim) {
    prepPartida();
    iniciarCine(&cinematica, LIMITE_SALA, soloAnim);
    pushEstado(&pilaEstados, estActual);
    estActual = EST_CINE;
}

static void iniciarJuegoDirecto(void) {
    prepPartida();
    estActual = EST_JUG;
}

static void calcCamaraPartida(float *outCamX, float *outCamY, float *outCamZ,
                                   float *outMiraX, float *outMiraY, float *outMiraZ) {
    if (!camaraRostro) {
        *outCamX = camX;
        *outCamY = camY;
        *outCamZ = camZ;
        *outMiraX = miraX;
        *outMiraY = miraY;
        *outMiraZ = miraZ;
        return;
    }

    // Camara de seguimiento orientada hacia el rostro de Daredevil mientras gira
    float rad = reglas.angVillano * ((float)M_PI / 180.0f);
    float dirX = sinf(rad);
    float dirZ = -cosf(rad);

    *outCamX = villanoX + dirX * 2.4f + (camX * 0.25f);
    *outCamY = villanoY + 0.55f + ((camY - 6.5f) * 0.2f);
    *outCamZ = villanoZ + dirZ * 2.4f + ((camZ - 9.5f) * 0.25f);
    *outMiraX = villanoX + dirX * 1.2f;
    *outMiraY = villanoY;
    *outMiraZ = villanoZ + dirZ * 1.2f;
}

void reshape(int w, int h) {
    if (h <= 0) h = 1;
    glViewport(0, 0, w, h);
    setPers(w, h, 60.0f);
}

void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    if (estActual == EST_MENU) {
        dibujarMenuPrincipal(difSelec,
                             escSelec,
                             mostrarCreditosMenu,
                             tmSeg,
                             ANCHO_VENTANA,
                             ALTO_VENTANA);
        glutSwapBuffers();
        return;
    }

    setPers(ANCHO_VENTANA, ALTO_VENTANA, 60.0f);
    glLoadIdentity();

    if (estActual == EST_CINE) {
        gluLookAt(cinematica.camX, cinematica.camY, cinematica.camZ,
                  cinematica.miraX, cinematica.miraY, cinematica.miraZ,
                  0.0, 1.0, 0.0);
        configLuces(0.0f, 2.2f, -3.5f, 1.0f);

        dibujarEscenaObj(LIMITE_SALA, escSelec, listaObj, tmSeg, reglas.botinListo);

        glPushMatrix();
        glTranslatef(villanoX, villanoY, villanoZ);
        glRotatef(cinematica.villanoAng, 0.0f, 1.0f, 0.0f);
        glScalef(1.05f, 1.05f, 1.05f);
        dibujarRostroDiablo(cinematica.blendRostro, 0);
        glPopMatrix();

        dibujarLadron(cinematica.ladronX, ladronY, cinematica.ladronZ,
                     cinematica.ladronAng, tmSeg, cinematica.ladronMovi);

        dibujarSubCine(&cinematica, ANCHO_VENTANA, ALTO_VENTANA);
    } else {
        float cX, cY, cZ, mX, mY, mZ;
        calcCamaraPartida(&cX, &cY, &cZ, &mX, &mY, &mZ);

        gluLookAt(cX, cY, cZ,
                  mX, mY, mZ,
                  0.0, 1.0, 0.0);
        configLuces(0.0f, 2.0f, -3.5f, 0.92f);

        dibujarEscenaObj(LIMITE_SALA, escSelec, listaObj, tmSeg, reglas.botinListo);

        glPushMatrix();
        glTranslatef(villanoX, villanoY, villanoZ);
        glRotatef(reglas.angVillano, 0.0f, 1.0f, 0.0f);
        glScalef(1.05f, 1.05f, 1.05f);
        dibujarRostroDiablo(reglas.blendAlerta, 0);
        glPopMatrix();

        dibujarLadron(ladronX, ladronY, ladronZ, ladronAng, tmSeg, ladronMovi);

        dibujarInterfazJuego(estActual,
                             reglas.vigilancia,
                             difSelec,
                             escSelec,
                             reglas.objRobados,
                             reglas.totalObj,
                             (estActual == EST_DERR) ? 0.0f : (reglas.vigilancia == LUZ_ROJA ? 45.0f : 100.0f),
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
            if (cinematica.soloAnime) {
                estActual = EST_MENU;
            } else {
                estActual = EST_JUG;
            }
        }
    } else if (estActual == EST_JUG) {
        float xPrev = ladronX;
        float zPrev = ladronZ;
        estVig luzPrevia = reglas.vigilancia;
        int robadosPrevios = reglas.objRobados;

        actSemaforoVigia(&reglas, dt, ladronX, ladronZ, villanoX, villanoZ);
        if (reglas.vigilancia != luzPrevia) {
            if (reglas.vigilancia == LUZ_ROJA) {
                insertEvento(&colaEventosFrente, &colaEventosFondo, "LUZ ROJA: Daredevil vigila, cubrete o quedate quieto!");
            } else {
                insertEvento(&colaEventosFrente, &colaEventosFondo, "LUZ VERDE: avanza y toma los lingotes.");
            }
        }

        muroBloque muros[MAX_MUROS];
        int numMuros = murosEscenario(escSelec, LIMITE_SALA, muros, MAX_MUROS);

        int resultado = evaluarFrameReglas(&reglas,
                                           listaObj,
                                           muros,
                                           numMuros,
                                           LIMITE_SALA,
                                           &ladronX, &ladronZ,
                                           xPrev, zPrev,
                                           ladronMovi);

        if (reglas.objRobados > robadosPrevios) {
            char msg[120];
            snprintf(msg, sizeof(msg), "Lingote robado (%d/%d).", reglas.objRobados, reglas.totalObj);
            insertEvento(&colaEventosFrente, &colaEventosFondo, msg);
            if (reglas.botinListo) {
            insertEvento(&colaEventosFrente, &colaEventosFondo, "Botin listo! Regresa a la puerta verde para escapar.");
            }
        }

        if (resultado == -1) {
            insertEvento(&colaEventosFrente, &colaEventosFondo, "Te detectaron moviendote sin cobertura en LUZ ROJA.");
            pushEstado(&pilaEstados, estActual);
            estActual = EST_DERR;
        } else if (resultado == 1) {
            insertEvento(&colaEventosFrente, &colaEventosFondo, "Conseguiste todos los lingotes de oro.");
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

    if (estActual == EST_MENU) {
        switch (key) {
            case '1':
                difSelec = (lvlDif)((difSelec + 1) % 3);
                break;
            case '2':
                escSelec = (tEscena)((escSelec  + 1) % 3);
                break;
            case 'c': case 'C':
                mostrarCreditosMenu = !mostrarCreditosMenu;
                break;
            case 'v': case 'V':
                iniciarFlujoCinematica(1);
                break;
            case 'j': case 'J':
                iniciarJuegoDirecto();
                break;
            case 13:
            case ' ':
                if (mostrarCreditosMenu) {
                    mostrarCreditosMenu = 0;
                } else {
                    iniciarFlujoCinematica(0);
                }
                break;
            case 27:
                if (mostrarCreditosMenu) {
                    mostrarCreditosMenu = 0;
                } else {
                    freeObj(&listaObj);
                    cleanPila(&pilaEstados);
                    cleanCola(&colaEventosFrente, &colaEventosFondo);
                    glutLeaveMainLoop();
                }
                break;
        }
        glutPostRedisplay();
        return;
    }

    if (estActual == EST_CINE) {
        if (key == 'p' || key == 'P') {
            cinematica.pausada = !cinematica.pausada;
        } else if (key == 'r' || key == 'R') {
            iniciarCine(&cinematica, LIMITE_SALA, cinematica.soloAnime);
        } else if (key == 13 || key == ' ') {
            estActual = cinematica.soloAnime ? EST_MENU : EST_JUG;
        } else if (key == 27) {
            estActual = EST_MENU;
        }
        glutPostRedisplay();
        return;
    }

    switch (key) {
        case 'f': case 'F':
            camaraRostro = !camaraRostro;
            insertEvento(&colaEventosFrente, &colaEventosFondo,
                         camaraRostro ? "Camara en seguimiento del rostro activada."
                                      : "Camara tactica de sala activada.");
            break;
        case 'm': case 'M':
            estActual = EST_MENU;
            mostrarCreditosMenu = 0;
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
            iniciarJuegoDirecto();
            break;
        case 27:
            if (arbolTactica) {
                freeArbol(arbolTactica);
                arbolTactica = NULL;
            }
            if (grafoListo) {
                freeGrafoSala(grafoSala, 4);
                grafoListo = 0;
            }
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
    cargarLingotesReglas();

    glutReshapeFunc(reshape);
    glutDisplayFunc(display);
    glutKeyboardFunc(teclado);
    glutSpecialFunc(teclasEspeciales);
    glutTimerFunc(16, timer, 0);

    glutMainLoop();
    return 0;
}