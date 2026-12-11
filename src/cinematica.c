#include "cinematica.h"
#include "camara_y_luz.h"
#include "rostro_diablo.h"
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <GL/freeglut.h>

#ifndef M_PI
#define M_PI 3.1416
#endif

static float interpolar(float a, float b, float t) {
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return a + (b - a) * t;
}

static float angPunto(float vx, float vz, float lx, float lz) {
    float dx = lx - vx;
    float dz = lz - vz;
    return atan2f(dx, dz) * (180.0f / (float)M_PI);
}

static void dibujarRect2D(float x1, float y1, float x2, float y2) {
    glBegin(GL_QUADS);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

static void dibujarBorde2D(float x1, float y1, float x2, float y2) {
    glBegin(GL_LINE_LOOP);
        glVertex2f(x1, y1);
        glVertex2f(x2, y1);
        glVertex2f(x2, y2);
        glVertex2f(x1, y2);
    glEnd();
}

void iniciarCine(EstCine *cine, float limiteSala, int soloAnime) {
    if (!cine) return;
    cine->tmActual = 0.0f;
    cine->durTotal = 95.0f; //1 minuto 35 segundos
    cine->soloAnime = soloAnime ? 1 : 0;
    cine->pausada = 0;

    cine->ladronX = 0.0f;
    cine->ladronZ = limiteSala + 1.1f;
    cine->ladronAng = 180.0f;
    cine->ladronMovi = 1;

    cine->villanoAng = 180.0f;
    cine->blendRostro = 0.20f;

    cine->camX = 3.2f;
    cine->camY = 3.6f;
    cine->camZ = limiteSala + 3.4f;
    cine->miraX = 0.0f;
    cine->miraY = 1.0f;
    cine->miraZ = 0.5f;

    snprintf(cine->sub, sizeof(cine->sub),
             "El ladron cruza la puerta y busca los lingotes de oro en silencio.");
    cine->end = 0;
}

int actCine(EstCine *cine, float dt, float limiteSala) {
    if (!cine || cine->end) return 1;
    if (dt < 0.0f) dt = 0.0f;
    if (cine->pausada) return 0;
    cine->tmActual += dt;
    float t = cine->tmActual;
    float vx = 0.0f;
    float vz = -limiteSala + 0.8f;

    //Escena 1 (0 - 16s): Infiltracion en Hell's Kitchen
    if (t < 16.0f) {
        float p = t / 16.0f;
        cine->ladronX = interpolar(0.0f, -1.6f, p);
        cine->ladronZ = interpolar(limiteSala + 1.1f, 2.1f, p);
        cine->ladronAng = 180.0f;
        cine->ladronMovi = 1;
        cine->villanoAng = interpolar(0.0f, 45.0f, p);
        cine->blendRostro = interpolar(0.0f, 0.25f, p);
        cine->camX = interpolar(3.6f, 2.2f, p);
        cine->camY = interpolar(3.8f, 2.6f, p);
        cine->camZ = interpolar(limiteSala + 3.5f, 6.2f, p);
        cine->miraX = -0.4f; cine->miraY = 1.0f; cine->miraZ = 0.5f;
        snprintf(cine->sub, sizeof(cine->sub),
                 "[1/6] Ladron: 'La boveda parece vacia... solo debo tomar los lingotes y salir.'");
    }
    //Escena 2 (16 - 32s): Primer eco en la sala
    else if (t < 32.0f) {
        float p = (t - 16.0f) / 16.0f;
        cine->ladronX = interpolar(-1.6f, -1.2f, p);
        cine->ladronZ = interpolar(2.1f, 1.1f, p);
        cine->ladronAng = 165.0f;
        cine->ladronMovi = (p < 0.7f) ? 1 : 0;
        cine->villanoAng = interpolar(45.0f, 135.0f, p);
        cine->blendRostro = interpolar(0.25f, 0.55f, p);
        cine->camX = interpolar(2.2f, -1.8f, p);
        cine->camY = interpolar(2.6f, 2.2f, p);
        cine->camZ = interpolar(6.2f, 4.0f, p);
        cine->miraX = 0.0f; cine->miraY = 1.4f; cine->miraZ = -1.5f;
        snprintf(cine->sub, sizeof(cine->sub),
                 "[2/6] Daredevil: 'Escucho pasos contenidos... alguien entro sin permiso.'");
    }
    //Escena 3 (32 - 50s): Primer plano al rostro y giro de rastreo
    else if (t < 50.0f) {
        float p = (t - 32.0f) / 18.0f;
        cine->ladronMovi = 0;
        float angSeguir = angPunto(vx, vz, cine->ladronX, cine->ladronZ);
        cine->villanoAng = interpolar(135.0f, angSeguir, p);
        cine->blendRostro = interpolar(0.55f, 0.90f, p);
        cine->camX = interpolar(-1.8f, 0.5f, p);
        cine->camY = interpolar(2.2f, 1.95f, p);
        cine->camZ = interpolar(4.0f, 1.5f, p);
        cine->miraX = 0.0f; cine->miraY = 1.75f; cine->miraZ = vz;
        snprintf(cine->sub, sizeof(cine->sub),
                 "[3/6] Daredevil: 'No veo con los ojos, pero tu pulso delata cada movimiento.'");
    }
    //Escena 4 (50 - 68s): Cobertura tras los muros
    else if (t < 68.0f) {
        float p = (t - 50.0f) / 18.0f;
        cine->ladronX = interpolar(-1.2f, 0.2f, p);
        cine->ladronZ = interpolar(1.1f, 0.9f, p);
        cine->ladronAng = 90.0f;
        cine->ladronMovi = 1;
        cine->villanoAng = interpolar(cine->villanoAng, 20.0f, p);
        cine->blendRostro = interpolar(0.90f, 0.35f, p);
        cine->camX = interpolar(0.5f, 2.8f, p);
        cine->camY = interpolar(1.95f, 3.4f, p);
        cine->camZ = interpolar(1.5f, 4.8f, p);
        cine->miraX = 0.0f; cine->miraY = 0.9f; cine->miraZ = 0.2f;
        snprintf(cine->sub, sizeof(cine->sub),
                 "[4/6] Ladron: 'Cuando mire al frente debo congelarme o cubrirme tras un muro.'");
    }
    //Escena 5 (68 - 84s): Alerta roja maxima
    else if (t < 84.0f) {
        float p = (t - 68.0f) / 16.0f;
        cine->ladronMovi = 0;
        float angSeguir = angPunto(vx, vz, cine->ladronX, cine->ladronZ);
        cine->villanoAng = angSeguir + sinf(t * 4.0f) * 8.0f;
        cine->blendRostro = interpolar(0.35f, 1.0f, p);
        cine->camX = interpolar(2.8f, -1.2f, p);
        cine->camY = interpolar(3.4f, 4.5f, p);
        cine->camZ = interpolar(4.8f, 6.8f, p);
        cine->miraX = 0.0f; cine->miraY = 1.0f; cine->miraZ = -0.5f;
        snprintf(cine->sub, sizeof(cine->sub),
                 "[5/6] Daredevil: 'En cuanto te muevas bajo mi guardia, sera tu fin.'");
    }
    //Escena 6 (84 - 95s): Transicion a vista tactica superior
    else if (t < cine->durTotal) {
        float p = (t - 84.0f) / (cine->durTotal - 84.0f);
        cine->ladronMovi = 0;
        cine->villanoAng = interpolar(cine->villanoAng, 0.0f, p);
        cine->blendRostro = interpolar(1.0f, 0.1f, p);
        cine->camX = interpolar(-1.2f, 0.0f, p);
        cine->camY = interpolar(4.5f, 11.5f, p);
        cine->camZ = interpolar(6.8f, 10.5f, p);
        cine->miraX = 0.0f; cine->miraY = 0.0f; cine->miraZ = 0.0f;
        snprintf(cine->sub, sizeof(cine->sub),
                 "[6/6] Mision: Toma los 3 lingotes y regresa a la puerta de entrada.");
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

    float w = (float)ancho;

    // Barra superior de progreso de cinematica
    float prog = (cine->durTotal > 0.0f) ? (cine->tmActual / cine->durTotal) : 1.0f;
    if (prog < 0.0f) prog = 0.0f;
    if (prog > 1.0f) prog = 1.0f;

    glColor3f(0.12f, 0.10f, 0.20f);
    dibujarRect2D(30.0f, (float)alto - 44.0f, w - 30.0f, (float)alto - 24.0f);

    glColor3f(0.75f, 0.20f, 0.35f);
    dibujarRect2D(30.0f, (float)alto - 44.0f, 30.0f + (w - 60.0f) * prog, (float)alto - 24.0f);

    glColor3f(0.85f, 0.82f, 0.96f);
    dibujarTexto2D(38.0f, (float)alto - 39.0f,
                   cine->soloAnime ? "MODO ANIMACION (DEMO)" : "CINEMATICA DE INFILTRACION",
                   GLUT_BITMAP_9_BY_15);

    // Panel inferior de subtitulos
    glColor3f(0.06f, 0.05f, 0.10f);
    dibujarRect2D(30.0f, 22.0f, w - 30.0f, 88.0f);

    glColor3f(0.55f, 0.35f, 0.78f);
    dibujarBorde2D(30.0f, 22.0f, w - 30.0f, 88.0f);

    glColor3f(0.98f, 0.92f, 0.68f);
    dibujarTexto2D(46.0f, 58.0f, cine->sub, GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.75f, 0.78f, 0.88f);
    dibujarTexto2D(46.0f, 32.0f,
                   cine->pausada
                       ? "[PAUSA] P: Reanudar | R: Reiniciar animacion | ESPACIO: Saltar | ESC: Menu"
                       : "P: Pausar | R: Reiniciar animacion | ESPACIO: Saltar | ESC: Menu",
                   GLUT_BITMAP_9_BY_15);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

static const char* nombreDif(lvlDif dif) {
    if (dif == DIF_FACIL) return "FACIL";
    if (dif == DIF_DIFICIL) return "DIFICIL";
    return "NORMAL (equilibrado)";
}

static const char* nombreEscena(tEscena esc) {
    if (esc == ESC_PASILLO_MUROS) return "PASILLO CON MUROS";
    if (esc == ESC_BOVEDA_DOBLE) return "BOVEDA DOBLE";
    return "SALA PRINCIPAL";
}

void dibujarMenuPrincipal(lvlDif dif,
                          tEscena esc,
                          int mostrarCreditos,
                          float tmMenu,
                          int ancho,
                          int alto) {
    setOrtog2D(ancho, alto);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    float w = (float)ancho;
    float h = (float)alto;

    //Fondo principal oscuro con marco tematico
    glColor3f(0.05f, 0.04f, 0.09f);
    dibujarRect2D(0.0f, 0.0f, w, h);

    glColor3f(0.28f, 0.16f, 0.45f);
    dibujarBorde2D(28.0f, 28.0f, w - 28.0f, h - 28.0f);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(50.0, (double)ancho / (double)(alto > 0 ? alto : 1), 0.1, 50.0);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    gluLookAt(0.0, 0.2, 3.2, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    configLuces(0.0f, 1.2f, 1.5f, 0.85f);
    glPushMatrix();
    glTranslatef(0.85f, -0.10f, 0.0f);
    glRotatef(tmMenu * 35.0f, 0.0f, 1.0f, 0.0f);
    glScalef(0.85f, 0.85f, 0.85f);
    dibujarRostroDiablo(0.5f + 0.5f * sinf(tmMenu * 2.2f), 0);
    glPopMatrix();
    setOrtog2D(ancho, alto);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // Encabezado del juego
    glColor3f(0.11f, 0.07f, 0.18f);
    dibujarRect2D(52.0f, h - 135.0f, w - 52.0f, h - 52.0f);

    glColor3f(0.92f, 0.22f, 0.34f);
    dibujarTexto2D(76.0f, h - 88.0f, "BLIND-POINT", GLUT_BITMAP_HELVETICA_18);

    glColor3f(0.78f, 0.74f, 0.92f);
    dibujarTexto2D(76.0f, h - 114.0f,
                   "Sigilo 3D en C / OpenGL / FreeGLUT: roba los lingotes de oro sin que te detecten.",
                   GLUT_BITMAP_9_BY_15);

    if (mostrarCreditos) {
        //Tarjeta de creditos
        glColor3f(0.09f, 0.08f, 0.15f);
        dibujarRect2D(52.0f, 110.0f, w - 52.0f, h - 160.0f);

        glColor3f(0.62f, 0.38f, 0.88f);
        dibujarBorde2D(52.0f, 110.0f, w - 52.0f, h - 160.0f);

        glColor3f(0.95f, 0.82f, 0.35f);
        dibujarTexto2D(80.0f, h - 205.0f, "CREDITOS DEL PROYECTO", GLUT_BITMAP_HELVETICA_18);

        glColor3f(0.92f, 0.92f, 0.96f);
        dibujarTexto2D(80.0f, h - 245.0f, "Proyecto: Blind-Point (Graficacion por Computadora)", GLUT_BITMAP_9_BY_15);
        dibujarTexto2D(80.0f, h - 275.0f, "Desarrollo y Modulos: Equipo del proyecto (C, OpenGL, FreeGLUT, stb_image)", GLUT_BITMAP_9_BY_15);
        dibujarTexto2D(80.0f, h - 305.0f, "Estructuras y Logica: Estados, Pila, Cola, Lista de Lingotes, Muros y Morfismo Facial", GLUT_BITMAP_9_BY_15);
        dibujarTexto2D(80.0f, h - 335.0f, "Inspiracion visual y mecanica: Daredevil y sigilo tipo Luz Verde / Luz Roja", GLUT_BITMAP_9_BY_15);
        dibujarTexto2D(80.0f, h - 365.0f, "Creador: Jesus Antonio Martinez Benavides", GLUT_BITMAP_9_BY_15);

        glColor3f(0.55f, 0.90f, 0.70f);
        dibujarTexto2D(80.0f, 140.0f, "Presiona C o ESC para volver al menu principal", GLUT_BITMAP_HELVETICA_18);
    } else {
        //Panel izquierdo: Configuracion de partida (Dificultad y Escenario)
        glColor3f(0.09f, 0.08f, 0.15f);
        dibujarRect2D(52.0f, 155.0f, w * 0.52f, h - 160.0f);

        glColor3f(0.45f, 0.28f, 0.72f);
        dibujarBorde2D(52.0f, 155.0f, w * 0.52f, h - 160.0f);

        glColor3f(0.95f, 0.82f, 0.35f);
        dibujarTexto2D(74.0f, h - 195.0f, "CONFIGURACION DE PARTIDA", GLUT_BITMAP_HELVETICA_18);

        char bufDif[128];
        snprintf(bufDif, sizeof(bufDif), "Dificultad [1]: %s", nombreDif(dif));
        glColor3f(0.92f, 0.94f, 0.98f);
        dibujarTexto2D(74.0f, h - 238.0f, bufDif, GLUT_BITMAP_9_BY_15);

        char bufEsc[128];
        snprintf(bufEsc, sizeof(bufEsc), "Escenario  [2]: %s", nombreEscena(esc));
        dibujarTexto2D(74.0f, h - 272.0f, bufEsc, GLUT_BITMAP_9_BY_15);

        glColor3f(0.74f, 0.78f, 0.88f);
        dibujarTexto2D(74.0f, h - 320.0f, "Controles en juego:", GLUT_BITMAP_9_BY_15);
        dibujarTexto2D(74.0f, h - 346.0f, "- Flechas: mover al ladron", GLUT_BITMAP_9_BY_15);
        dibujarTexto2D(74.0f, h - 372.0f, "- WASD / QE: mover camara 3D", GLUT_BITMAP_9_BY_15);
        dibujarTexto2D(74.0f, h - 398.0f, "- F: alternar camara de seguimiento del rostro", GLUT_BITMAP_9_BY_15);
        dibujarTexto2D(74.0f, h - 424.0f, "- P: pausa  |  R: reiniciar  |  ESC: salir", GLUT_BITMAP_9_BY_15);

        // Panel derecho: Modos de inicio y extras
        glColor3f(0.09f, 0.08f, 0.15f);
        dibujarRect2D(w * 0.54f, 155.0f, w - 52.0f, h - 160.0f);

        glColor3f(0.82f, 0.25f, 0.38f);
        dibujarBorde2D(w * 0.54f, 155.0f, w - 52.0f, h - 160.0f);

        glColor3f(0.95f, 0.82f, 0.35f);
        dibujarTexto2D(w * 0.54f + 22.0f, h - 195.0f, "MODOS Y OPCIONES", GLUT_BITMAP_HELVETICA_18);

        glColor3f(0.32f, 0.95f, 0.55f);
        dibujarTexto2D(w * 0.54f + 22.0f, h - 242.0f, "[ENTER / ESPACIO]  Cinematica + Jugar", GLUT_BITMAP_9_BY_15);

        glColor3f(0.92f, 0.92f, 0.96f);
        dibujarTexto2D(w * 0.54f + 22.0f, h - 278.0f, "[J]                Jugar directo", GLUT_BITMAP_9_BY_15);

        glColor3f(0.75f, 0.85f, 1.0f);
        dibujarTexto2D(w * 0.54f + 22.0f, h - 314.0f, "[V]                Ver solo la animacion", GLUT_BITMAP_9_BY_15);

        glColor3f(0.95f, 0.78f, 0.45f);
        dibujarTexto2D(w * 0.54f + 22.0f, h - 350.0f, "[C]                Ver creditos", GLUT_BITMAP_9_BY_15);

        glColor3f(0.95f, 0.45f, 0.45f);
        dibujarTexto2D(w * 0.54f + 22.0f, h - 386.0f, "[ESC]              Salir", GLUT_BITMAP_9_BY_15);
    }

    // Barra inferior de estado
    glColor3f(0.11f, 0.09f, 0.18f);
    dibujarRect2D(52.0f, 52.0f, w - 52.0f, 115.0f);

    glColor3f(0.84f, 0.80f, 0.96f);
    dibujarTexto2D(74.0f, 76.0f,
                   "Tip: colocarte detras de los muros bloquea la deteccion directa de Daredevil en LUZ ROJA.",
                   GLUT_BITMAP_9_BY_15);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}

void dibujarInterfazJuego(estGame estado,
                          estVig vigilancia,
                          lvlDif dif,
                          tEscena esc,
                          int objRobados,
                          int totalObj,
                            float vidaSigilo,
                          const nodoCola *colaFrente,
                          int ancho,
                          int alto) {
    setOrtog2D(ancho, alto);
    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    float w = (float)ancho;
    float h = (float)alto;

    // Panel superior del HUD
    glColor3f(0.06f, 0.05f, 0.11f);
    dibujarRect2D(16.0f, h - 76.0f, w - 16.0f, h - 14.0f);

    if (vigilancia == LUZ_VERDE) {
        glColor3f(0.22f, 0.94f, 0.40f);
        dibujarTexto2D(28.0f, h - 38.0f, "SEMAFORO: LUZ VERDE (Avanza y toma los lingotes)", GLUT_BITMAP_HELVETICA_18);
    } else {
        glColor3f(0.98f, 0.25f, 0.25f);
        dibujarTexto2D(28.0f, h - 38.0f, "SEMAFORO: LUZ ROJA (NO TE MUEVAS salvo detras de un muro)", GLUT_BITMAP_HELVETICA_18);
    }

    const char *txtDif = (dif == DIF_FACIL) ? "FACIL" : ((dif == DIF_DIFICIL) ? "DIFICIL" : "NORMAL");
    const char *txtEsc = (esc == ESC_PASILLO_MUROS) ? "PASILLO" : ((esc == ESC_BOVEDA_DOBLE) ? "BOVEDA" : "SALA");

    char lineaEstado[200];
    snprintf(lineaEstado, sizeof(lineaEstado),
             "Lingotes: %d/%d  |  Dif: %s  |  Esc: %s  |  F: Seguir rostro  |  P: Pausa  |  R: Reiniciar  |  M: Menu",
             objRobados, totalObj, txtDif, txtEsc);
    glColor3f(0.90f, 0.92f, 0.98f);
    dibujarTexto2D(28.0f, h - 62.0f, lineaEstado, GLUT_BITMAP_9_BY_15);

    // Barra de sigilo / integridad del ladron (arriba a la derecha)
    float pct = vidaSigilo / 100.0f;
    if (pct < 0.0f) pct = 0.0f;
    if (pct > 1.0f) pct = 1.0f;
    glColor3f(0.18f, 0.16f, 0.26f);
    dibujarRect2D(w - 240.0f, h - 42.0f, w - 30.0f, h - 22.0f);
    glColor3f(pct > 0.35f ? 0.25f : 0.95f, pct > 0.35f ? 0.88f : 0.25f, 0.35f);
    dibujarRect2D(w - 240.0f, h - 42.0f, w - 240.0f + 210.0f * pct, h - 22.0f);
    glColor3f(0.95f, 0.95f, 0.98f);
    dibujarTexto2D(w - 235.0f, h - 37.0f, "SIGILO / VIDA", GLUT_BITMAP_8_BY_13);

    // Barra inferior de evento reciente
    glColor3f(0.06f, 0.05f, 0.11f);
    dibujarRect2D(16.0f, 14.0f, w - 16.0f, 44.0f);

    if (colaFrente != NULL) {
        char lineaEvento[220];
        snprintf(lineaEvento, sizeof(lineaEvento), "Evento: %s", colaFrente->texto);
        glColor3f(0.78f, 0.72f, 0.98f);
        dibujarTexto2D(28.0f, 24.0f, lineaEvento, GLUT_BITMAP_9_BY_15);
    }

    // Ventana central para pausa, victoria o derrota
    if (estado == EST_PAUSA || estado == EST_VIC || estado == EST_DERR) {
        glColor3f(0.07f, 0.06f, 0.13f);
        dibujarRect2D(w * 0.20f, h * 0.38f, w * 0.80f, h * 0.62f);

        glColor3f(0.82f, 0.32f, 0.55f);
        dibujarBorde2D(w * 0.20f, h * 0.38f, w * 0.80f, h * 0.62f);

        if (estado == EST_PAUSA) {
            glColor3f(1.0f, 0.85f, 0.24f);
            dibujarTexto2D(w * 0.5f - 135.0f, h * 0.53f, "JUEGO EN PAUSA", GLUT_BITMAP_HELVETICA_18);
            glColor3f(0.92f, 0.92f, 0.96f);
            dibujarTexto2D(w * 0.5f - 175.0f, h * 0.46f, "Presiona P para continuar  |  M para volver al menu", GLUT_BITMAP_9_BY_15);
        } else if (estado == EST_VIC) {
            glColor3f(0.26f, 0.96f, 0.48f);
            dibujarTexto2D(w * 0.5f - 155.0f, h * 0.53f, "VICTORIA! Robaste todos los lingotes", GLUT_BITMAP_HELVETICA_18);
            glColor3f(0.92f, 0.92f, 0.96f);
            dibujarTexto2D(w * 0.5f - 165.0f, h * 0.46f, "Presiona R para jugar de nuevo  |  M para el menu", GLUT_BITMAP_9_BY_15);
        } else if (estado == EST_DERR) {
            glColor3f(1.0f, 0.25f, 0.25f);
            dibujarTexto2D(w * 0.5f - 175.0f, h * 0.53f, "DERROTA! Daredevil te detecto en LUZ ROJA", GLUT_BITMAP_HELVETICA_18);
            glColor3f(0.92f, 0.92f, 0.96f);
            dibujarTexto2D(w * 0.5f - 165.0f, h * 0.46f, "Presiona R para reintentar  |  M para el menu", GLUT_BITMAP_9_BY_15);
        }
    }

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}