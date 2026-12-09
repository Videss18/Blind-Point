#include <GL/freeglut.h>
#include <stdio.h>

#define ANCHO_VENTANA 1024
#define ALTO_VENTANA  768

void display(void) {
    //Limpieza de cuadros
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //Escenas aqui
    glutSwapBuffers();
}

void teclado(unsigned char key, int x, int y) {
    (void)x;
    (void)y;
    if (key == 27) { // Tecla ESC para cerrar limpiamente
        printf("Cerrando ventana...\n");
        glutLeaveMainLoop();
    }
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(ANCHO_VENTANA, ALTO_VENTANA);
    glutCreateWindow("Proyecto GC - Paso 1 Base");

    //Profundidad
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.10f, 0.10f, 0.14f, 1.0f);

    glutDisplayFunc(display);
    glutKeyboardFunc(teclado);

    glutMainLoop();
    return 0;
}