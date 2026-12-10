#ifndef ROSTRO_DIABLO_H
#define ROSTRO_DIABLO_H

#include <GL/glut.h>

#define TOTAL_PUNTOS 83

//Inicializa textura, coordenadas. lista del grafo y expresion neutra
void initRostroDiablo(void);

//Aplica las expresiones discreta (1=Neutro, 2=Feliz, 3=Triste, 4=Enojado)
void aplicarExprRostro(int modo);

//Dibuja el rostro con normales, textura y aristas del grafo
void dibujarRostroDiablo(float blendEnojo, int mostrarPuntos);

#endif