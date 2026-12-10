#ifndef CAMARA_Y_LUZ_H
#define CAMARA_Y_LUZ_H

#include <GL/freeglut.h>

//Cambia la persperctiva de la cámara a 3D con fov
void setPers(int ancho, int alto, float fovGrados);

//Cambia la matriz de proyeccion a ortografica 2D para HUD, menus y subtitulos
void setOrtog2D(int ancho, int alto);

//Dibuja texto 2D en coordenadas de pantalla mediante los pixeles
void dibujarTexto2D(float x, float y, const char *texto, void *fuente);

//Configura las dos fuentes de luz activas ambiental o de foco
void configLuces(float villanoX, float villanoY, float villanoZ, float intensidadExtra);

//Aplica propiedades de material (ambiental, difusa, especular y brillo)
void aplicarMaterial(float r, float g, float b, float brillo);

#endif