#include "rostro_diablo.h"
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

static float escala = 1.0f;
static float intensidadLuz = 1.0f;
static int texturaOK = 0;
static GLuint id_textura = 0;

typedef struct Vecino {
    int destino;
    struct Vecino *sig;
} Vecino;

typedef struct {
    float x, y, z;
    float u, v;
    const char *id;
    char *nombre;
    Vecino *adyacente;
} Punto;

//Arreglo principal de las coordenadas de los puntos con nombres y adyacencias con vecinos
Punto carita[TOTAL_PUNTOS] = {
    //x      y        z    u     v     id      Nombre         adyacente
    //Ojo izquierdo
    {-0.43f, 0.07f, 0.0f, 0.0f, 0.0f, "O1", "OIParpadoIzq"   ,NULL},//0.- O1
    {-0.35f, 0.11f, 0.0f, 0.0f, 0.0f, "R1", "OIParpadoSupIzq"   ,NULL},//1.- R1
    {-0.24f, 0.1f,  0.0f, 0.0f, 0.0f, "S1", "OIParpadoSupDer"   ,NULL},//2.- S1
    {-0.16f, 0.04f, 0.0f, 0.0f, 0.0f, "N1", "OIParpadoDer"   ,NULL},//3.- N1
    {-0.26f, 0.0f,  0.0f, 0.0f, 0.0f, "Q1", "OIParpadoInfDer"   ,NULL},//4.- Q1
    {-0.35f, 0.0f,  0.0f, 0.0f, 0.0f, "P1", "OIParpadoInfIzq"   ,NULL},//5.- P1
    
    //Ojo derecho
    {0.43f,  0.07f, 0.0f, 0.0f, 0.0f, "K1", "ODParpadoDer"   ,NULL},//6.- K1
    {0.35f,  0.11f, 0.0f, 0.0f, 0.0f, "M1", "ODParpadoSupDer"   ,NULL},//7.- M1
    {0.24f,  0.1f,  0.0f, 0.0f, 0.0f, "L1", "ODParpadoSupIzq"   ,NULL},//8.- L1
    {0.16f,  0.04f, 0.0f, 0.0f, 0.0f, "H1", "ODParpadoIzq"   ,NULL},//9.- H1
    {0.26f,  0.0f,  0.0f, 0.0f, 0.0f, "I1", "ODParpadoInfIzq"   ,NULL},//10.- I1
    {0.35f,  0.0f,  0.0f, 0.0f, 0.0f, "J1", "ODParpadoInfDer"   ,NULL},//11.- J1

    //Nariz
    {0.0f,   0.14f, 0.1f, 0.0f, 0.0f, "G1", "NarizSup"   ,NULL},//12.- G1
    {-0.06f, 0.05f, 0.1f, 0.0f, 0.0f, "E1", "NarizsupIzq"   ,NULL},//13.- E1
    {0.07f,  0.05f, 0.1f, 0.0f, 0.0f, "F1", "NarizSupDer"   ,NULL},//14.- F1
    {0.0f,  -0.03f, 0.1f, 0.0f, 0.0f, "D1", "NarizMedioSup"   ,NULL},//15.- D1
    {0.0f,  -0.23f, 0.2f, 0.0f, 0.0f, "C",  "NarizMedioInf"   ,NULL},//16.- C
    {-0.16f,-0.26f, 0.06f, 0.0f, 0.0f, "D",  "NarizInfIzq"   ,NULL},//17.- D
    {0.14f, -0.26f, 0.06f, 0.0f, 0.0f, "E",  "NarizInfDer"   ,NULL},//18.- E
    {0.0f,  -0.34f, 0.02f, 0.0f, 0.0f, "F",  "NarizInf"   ,NULL},//19.- F

    //Ceja izquierda
    {-0.52f, 0.17f, 0.05f, 0.0f, 0.0f, "R2", "CIIzq"   ,NULL},//20.- R2
    {-0.4f,  0.29f, 0.07f, 0.0f, 0.0f, "S2", "CISupIzq"   ,NULL},//21.- S2
    {-0.19f, 0.28f, 0.07f, 0.0f, 0.0f, "K3", "CISupDer"   ,NULL},//22.- K3
    {-0.13f, 0.2f,  0.07f, 0.0f, 0.0f, "Q2", "CIInfDer"   ,NULL},//23.- Q2
    {-0.42f, 0.21f, 0.07f, 0.0f, 0.0f, "T2", "CIInfIzq"   ,NULL},//24.- T2

    //Ceja derecha
    {0.52f,  0.17f, 0.05f, 0.0f, 0.0f, "N2", "CDDer"   ,NULL},//25.- N2
    {0.4f,   0.29f, 0.07f, 0.0f, 0.0f, "P2", "CDSupDer"   ,NULL},//26.- P2
    {0.18f,  0.27f, 0.07f, 0.0f, 0.0f, "L3", "CDSupIzq"   ,NULL},//27.- L3
    {0.13f,  0.2f,  0.07f, 0.0f, 0.0f, "M2", "CDInfIzq"   ,NULL},//28.- M2
    {0.42f,  0.21f, 0.07f, 0.0f, 0.0f, "O2", "CDInfDer"   ,NULL},//29.- O2

    //Boca
    {-0.07f,-0.48f, 0.04f, 0.0f, 0.0f, "H", "LBSupIzq"    ,NULL},//30.- H
    {0.0f,  -0.5f,  0.06f, 0.0f, 0.0f, "G", "ArcoCupido"    ,NULL},//31.- G
    {0.07f, -0.49f, 0.04f, 0.0f, 0.0f, "I", "LBSupDer"    ,NULL},//32.- I
    {0.16f, -0.57f, 0.06f, 0.0f, 0.0f, "K", "ComisuraDer"    ,NULL},//33.- K
    {0.07f, -0.65f, 0.04f, 0.0f, 0.0f, "O", "LBInfDer"    ,NULL},//34.- O
    {0.0f,  -0.65f, 0.06f, 0.0f, 0.0f, "N", "LineaLabioInf"    ,NULL},//35.- N
    {-0.08f,-0.65f, 0.04f, 0.0f, 0.0f, "M", "LBInfIzq"    ,NULL},//36.- M
    {-0.2f, -0.57f, 0.06f, 0.0f, 0.0f, "J", "ComisuraIzq"    ,NULL},//37.- J
    {0.0f,  -0.57f, 0.04f, 0.0f, 0.0f, "L", "UnionLabios"    ,NULL},//38.- L

    //Frente
    {-0.6f,  0.4f,   -0.05f, 0.0f, 0.0f, "C3", "FrenteIzq"   ,NULL},//39.- C3
    {-0.48f, 0.74f,  -0.05f, 0.0f, 0.0f, "D3", "FrenteSupIzq1"   ,NULL},//40.- D3
    {-0.25f, 0.84f,  -0.05f, 0.0f, 0.0f, "E3", "FrenteSupIzq2"   ,NULL},//41.- E3
    {0.0f,   0.87f,  -0.05f, 0.0f, 0.0f, "F3", "FrenteSup"   ,NULL},//42.- F3
    {0.25f,  0.84f,  -0.05f, 0.0f, 0.0f, "G3", "FrenteSupDer2"   ,NULL},//43.- G3
    {0.48f,  0.74f,  -0.05f, 0.0f, 0.0f, "H3", "FrenteSupDer1"   ,NULL},//44.- H3
    {0.6f,   0.4f,   -0.05f, 0.0f, 0.0f, "I3", "FrenteDer"   ,NULL},//45.- I3
    {-0.48f, 0.44f,  0.06f, 0.0f, 0.0f, "A3", "FrenteInterIzq"   ,NULL},//46.- A3
    {-0.2f,  0.6f,   0.06f, 0.0f, 0.0f, "V2", "FrenteInterSupIzq"   ,NULL},//47.- V2
    {0.0f,   0.6f,   0.06f, 0.0f, 0.0f, "W2", "FrenteInterSup"   ,NULL},//48.- W2
    {0.2f,   0.6f,   0.06f, 0.0f, 0.0f, "X2", "FrenteInterSupDer"   ,NULL},//49.- X2
    {0.48f,  0.44f,  0.06f, 0.0f, 0.0f, "B3", "FrenteInterDer"   ,NULL},//50.- B3
    {0.0f,   0.4f,   0.065f, 0.0f, 0.0f, "U2", "FrenteCentro"   ,NULL},//51.- U2

    //Oreja izquierda
    {-0.58f, 0.07f,  -0.0f, 0.0f, 0.0f, "E2", "OrISupDer"   ,NULL},//52.- E2
    {-0.6f,  0.1f,   -0.1f, 0.0f, 0.0f, "D2", "OrISup"   ,NULL},//53.- D2
    {-0.63f, 0.06f,  -0.1f, 0.0f, 0.0f, "C2", "OrISupIzq1"   ,NULL},//54.- C2
    {-0.63f,-0.05f,  -0.1f, 0.0f, 0.0f, "A2", "OrISupIzq2"   ,NULL},//55.- A2
    {-0.62f,-0.2f,   -0.1f, 0.0f, 0.0f, "Z1", "OrIInfIzq"   ,NULL},//56.- Z1
    {-0.59f,-0.28f,  -0.1f, 0.0f, 0.0f, "W1", "OrIInf"   ,NULL},//57.- W1
    {-0.55f,-0.31f,  -0.0f, 0.0f, 0.0f, "V1", "OrIInfDer"   ,NULL},//58.- V1
    {-0.57f,-0.12f,  -0.0f, 0.0f, 0.0f, "B2", "OrIMedioDer"   ,NULL},//59.- B2

    //Oreja derecha
    {0.58f,  0.07f,  -0.0f, 0.0f, 0.0f, "L2", "OrDSupIzq"   ,NULL},//60.- L2
    {0.6f,   0.1f,   -0.1f, 0.0f, 0.0f, "K2", "OrDSup"   ,NULL},//61.- K2
    {0.63f,  0.06f,  -0.1f, 0.0f, 0.0f, "J2", "OrDSupDer1"   ,NULL},//62.- J2
    {0.63f, -0.05f,  -0.1f, 0.0f, 0.0f, "I2", "OrDSupDer2"   ,NULL},//63.- I2
    {0.62f, -0.2f,   -0.1f, 0.0f, 0.0f, "H2", "OrDInfDer"   ,NULL},//64.- H2
    {0.59f, -0.28f,  -0.1f, 0.0f, 0.0f, "G2", "OrDInf"   ,NULL},//65.- G2
    {0.55f, -0.31f,  -0.0f, 0.0f, 0.0f, "F2", "OrDInfIzq"   ,NULL},//66.- F2
    {0.57f, -0.12f,  -0.0f, 0.0f, 0.0f, "J3", "OrDMedioIzq"   ,NULL},//67.- J3

    //Mandibula
    {-0.48f,-0.55f,  -0.05f, 0.0f, 0.0f, "U", "ManIzq"    ,NULL},//68.- U
    {-0.41f,-0.68f,  -0.05f, 0.0f, 0.0f, "T", "ManInfIzq1"    ,NULL},//69.- T
    {-0.21f,-0.9f,   -0.05f, 0.0f, 0.0f, "R", "ManInfIzq2"    ,NULL},//70.- R
    {-0.04f,-0.93f,  -0.05f, 0.0f, 0.0f, "Q", "ManInf"    ,NULL},//71.- Q
    {0.13f, -0.9f,   -0.05f, 0.0f, 0.0f, "S", "ManInfDer2"    ,NULL},//72.- S
    {0.35f, -0.69f,  -0.05f, 0.0f, 0.0f, "V", "ManInfDer1"    ,NULL},//73.- V
    {0.43f, -0.56f,  -0.05f, 0.0f, 0.0f, "W", "ManDer"    ,NULL},//74.- W

    //Cachete izquierda
    {-0.4f, -0.2f,   0.03f, 0.0f, 0.0f, "T1", "CachISup"   ,NULL},//75.- T1
    {-0.27f,-0.34f,  0.03f, 0.0f, 0.0f, "B1", "CachIDer"   ,NULL},//76.- B1
    {-0.36f,-0.56f,  0.03f, 0.0f, 0.0f, "Z",  "CachIInf"   ,NULL},//77.- Z

    //Cachete derecha
    {0.4f,  -0.2f,   0.03f, 0.0f, 0.0f, "U1", "CachDSup"   ,NULL},//78.- U1
    {0.26f, -0.35f,  0.03f, 0.0f, 0.0f, "C1", "CachDIzq"   ,NULL},//79.- C1
    {0.31f, -0.55f,  0.03f, 0.0f, 0.0f, "A1", "CachDInf"   ,NULL},//80.- A1

    //cuernos
    {-0.4f,  1.0f,   0.04f, 0.0f, 0.0f, "B11", "CuernoIzq"   ,NULL},//81.- B!
    {0.4f,   1.0f,   0.04f, 0.0f, 0.0f, "C11", "CuernoDer"   ,NULL} //82.- C1
};

//Triangulos (conexiones)
int triangulos[][3] = {

    //Ojo izquierdo
    {0, 1, 24},
    {0, 20, 24},
    {1, 2, 24},
    {1, 23, 24},
    {2, 24, 23},
    {2, 3, 23},
    {3, 23, 13},
    {3, 4, 17},
    {3, 17, 15},
    {3, 13, 17},
    {3, 15, 13},
    {4, 17, 76},
    {4, 5, 76},
    {5, 76, 75},
    {5, 0, 75},
    {0, 75, 59},
    {0, 59, 52},
    {0, 52, 20},

    //Ojo derecho
    {6, 60, 25},
    {6, 25, 7},
    {7, 25, 29},
    {7, 29, 28},
    {7, 28, 8},
    {8, 28, 29},
    {8, 28, 9},
    {9, 28, 14},
    {9, 14, 15},
    {9, 15, 18},
    {9, 18, 10},
    {9, 18, 14},
    {10, 18, 79},
    {10, 79, 11},
    {11, 79, 78},
    {11, 78, 6},
    {6, 78, 67},
    {6, 67, 60},

    //Nariz
    {12, 13, 15},
    {12, 14, 15},

    //Ceja izquierda
    {20, 21, 24},
    {21, 22, 24},
    {22, 23, 24},

    //Ceja derecha
    {25, 26, 29},
    {26, 27, 29},
    {27, 28, 29},

    //Frente
    {39, 52, 20},
    {39, 40, 46},
    {40, 46, 47},
    {40, 41, 47},
    {41, 42, 47},
    {42, 48, 47},
    {42, 49, 48},
    {42, 43, 49},
    {43, 44, 49},
    {44, 50, 49},
    {44, 45, 50},
    {45, 50, 25},
    {45, 25, 60},
    {46, 21, 20},
    {46, 51, 47},
    {47, 51, 48},
    {47, 21, 51},
    {48, 49, 51},
    {49, 50, 51},
    {49, 26, 51},
    {50, 25, 26},
    {50, 26, 49},
    {51, 23, 22},
    {51, 27, 28},
    {51, 12, 23},
    {51, 12, 28},

    //Huecos que faltaban en la mascara jaja
    {12, 13, 23},
    {12, 14, 28},
    {20, 39, 46},
    {21, 22, 51},
    {21, 46, 51},
    {26, 27, 51},

    //Cuernos
    {40, 81, 41},
    {43, 82, 44},

    //De aqui pa bajo es piel
    //Nariz inferior
    {15, 16, 17},
    {15, 16, 18},
    {16, 17, 19},
    {16, 18, 19},
    {17, 19, 76},
    {18, 19, 79},
    {58, 75, 77},
    {66, 78, 80},

    //Boca
    {30, 19, 31},
    {31, 19, 32},
    {32, 19, 79},
    {32, 79, 33},
    {33, 79, 80},
    {33, 80, 72},
    {33, 72, 34},
    {34, 71, 72},
    {34, 71, 35},
    {35, 71, 36},
    {36, 71, 70},
    {36, 37, 70},
    {37, 77, 70},
    {37, 76, 77},
    {37, 30, 76},
    {30, 76, 19},
    {31, 37, 33},
    {35, 33, 37},
    {38, 37, 35},
    {38, 33, 35},
    {38, 33, 31},
    {38, 37, 31},
    {30, 31, 37},
    {32, 31, 33},
    {33, 34, 35},
    {35, 36, 37},

    //Oreja izquierda
    {52, 53, 54},
    {52, 54, 55},
    {52, 55, 59},
    {55, 56, 59},
    {56, 57, 59},
    {57, 58, 59},

    //Oreja derecha
    {60, 61, 62},
    {60, 62, 63},
    {60, 63, 67},
    {63, 64, 67},
    {64, 65, 67},
    {65, 66, 67},

    //Cachete izquierdo
    {75, 76, 77},
    {75, 59, 58},

    //Cachete derecho
    {78, 79, 80},
    {78, 67, 66},

    //Mandibula
    {68, 58, 77},
    {68, 69, 77},
    {69, 70, 77},
    {74, 66, 80},
    {74, 73, 80},
    {73, 72, 80}
};

#define TRIS_MASCARA 78
static int triangulos_tot = sizeof(triangulos) / sizeof(triangulos[0]);

static void calcularNormal(float ax, float ay, float az,
                           float bx, float by, float bz,
                           float cx, float cy, float cz) {
    float u_x = bx - ax, u_y = by - ay, u_z = bz - az;
    float v_x = cx - ax, v_y = cy - ay, v_z = cz - az;

    float nx = u_y * v_z - u_z * v_y;
    float ny = u_z * v_x - u_x * v_z;
    float nz = u_x * v_y - u_y * v_x;

    float len = sqrtf(nx * nx + ny * ny + nz * nz);
    if (len > 1e-8f) {
        nx /= len;
        ny /= len;
        nz /= len;
    }
    glNormal3f(nx, ny, nz);
}

static void inicializarTextura(void) {
    int ancho, alto, canales;
    stbi_set_flip_vertically_on_load(1);
    unsigned char *datos = stbi_load("cuerorojo.jpeg", &ancho, &alto, &canales, 3);
    if (!datos) {
        datos = stbi_load("assets/cuerorojo.jpeg", &ancho, &alto, &canales, 3);
    }

    if (datos) {
        glGenTextures(1, &id_textura);
        glBindTexture(GL_TEXTURE_2D, id_textura);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, 0x812F);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, 0x812F);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, ancho, alto, 0, GL_RGB, GL_UNSIGNED_BYTE, datos);
        stbi_image_free(datos);
        texturaOK = 1;
    } else {
        printf("Aviso: no se cargo cuerorojo.jpeg, se usara color de respaldo.\n");
    }
}

static void add_arista(int origen, int destino) {
    Vecino *nuevo = (Vecino *)malloc(sizeof(Vecino));
    if (!nuevo) return;
    nuevo->destino = destino;
    nuevo->sig = carita[origen].adyacente;
    carita[origen].adyacente = nuevo;
}

static void mod_xyz(int i, float mod_x, float mod_y, float mod_z) {
    if (i >= 0 && i < TOTAL_PUNTOS) {
        carita[i].x = mod_x;
        carita[i].y = mod_y;
        carita[i].z = mod_z;
    }
}

static void rostroNeutro(void) {
    mod_xyz(5, -0.35f, 0.0f, 0.0f);
    mod_xyz(4, -0.26f, 0.0f, 0.0f);
    mod_xyz(11, 0.35f, 0.0f, 0.0f);
    mod_xyz(10, 0.26f, 0.0f, 0.0f);
    mod_xyz(33, 0.16f, -0.57f, 0.06f);
    mod_xyz(37, -0.2f, -0.57f, 0.06f);
    mod_xyz(20, -0.52f, 0.17f, 0.07f);
    mod_xyz(22, -0.19f, 0.28f, 0.07f);
    mod_xyz(23, -0.13f, 0.2f, 0.07f);
    mod_xyz(25, 0.52f, 0.17f, 0.07f);
    mod_xyz(27, 0.18f, 0.27f, 0.07f);
    mod_xyz(28, 0.13f, 0.2f, 0.07f);
    mod_xyz(17, -0.16f, -0.26f, 0.06f);
    mod_xyz(18, 0.14f, -0.26f, 0.06f);
}

void initRostroDiablo(void) {
    inicializarTextura();
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    glEnable(GL_NORMALIZE);

    for (int i = 0; i < TOTAL_PUNTOS; i++) {
        carita[i].u = (carita[i].x + 0.6f) / 1.2f;
        carita[i].v = (carita[i].y + 0.9f) / 1.8f;
    }

    for (int i = 0; i < triangulos_tot; i++) {
        int a = triangulos[i][0];
        int b = triangulos[i][1];
        int c = triangulos[i][2];
        add_arista(a, b);
        add_arista(b, c);
        add_arista(c, a);
    }

    rostroNeutro();
    (void)escala;
    (void)intensidadLuz;
}

void aplicarExprRostro(int modo) {
    rostroNeutro();

    if (modo == 2) {
        // Feliz
        mod_xyz(5, -0.35f, 0.04f, 0.0f);
        mod_xyz(4, -0.26f, 0.04f, 0.0f);
        mod_xyz(11, 0.35f, 0.03f, 0.0f);
        mod_xyz(10, 0.26f, 0.03f, 0.0f);
        mod_xyz(33, 0.25f, -0.48f, 0.06f);
        mod_xyz(37, -0.26f, -0.47f, 0.06f);
    } else if (modo == 3) {
        // Triste
        mod_xyz(20, -0.52f, 0.15f, 0.07f);
        mod_xyz(23, -0.11f, 0.25f, 0.07f);
        mod_xyz(25, 0.5f, 0.14f, 0.07f);
        mod_xyz(28, 0.1f, 0.24f, 0.07f);
        mod_xyz(33, 0.23f, -0.64f, 0.06f);
        mod_xyz(37, -0.23f, -0.64f, 0.06f);
    } else if (modo == 4) {
        // Enojado
        mod_xyz(5, -0.35f, 0.04f, 0.0f);
        mod_xyz(4, -0.26f, 0.04f, 0.0f);
        mod_xyz(11, 0.35f, 0.03f, 0.0f);
        mod_xyz(10, 0.26f, 0.03f, 0.0f);
        mod_xyz(33, 0.2f, -0.63f, 0.06f);
        mod_xyz(37, -0.22f, -0.63f, 0.06f);
        mod_xyz(20, -0.5f, 0.25f, 0.07f);
        mod_xyz(22, -0.18f, 0.22f, 0.07f);
        mod_xyz(23, -0.1f, 0.16f, 0.07f);
        mod_xyz(25, 0.51f, 0.25f, 0.07f);
        mod_xyz(27, 0.19f, 0.22f, 0.07f);
        mod_xyz(28, 0.11f, 0.16f, 0.07f);
        mod_xyz(17, -0.14f, -0.18f, 0.06f);
        mod_xyz(18, 0.14f, -0.18f, 0.06f);
    }
}

void dibujarRostroDiablo(float blendEnojo, int mostrarPuntos) {
    if (blendEnojo < 0.0f) blendEnojo = 0.0f;
    if (blendEnojo > 1.0f) blendEnojo = 1.0f;

    // Deformacion continua (morphing) suave entre neutro (0.0) y enojado/alerta (1.0)
    rostroNeutro();
    float cejaExtY   = 0.17f  + (0.25f  - 0.17f)  * blendEnojo;
    float cejaIntY   = 0.20f  + (0.16f  - 0.20f)  * blendEnojo;
    float comisuraDerY = -0.57f + (-0.63f - (-0.57f)) * blendEnojo;
    float comisuraIzqY = -0.57f + (-0.63f - (-0.57f)) * blendEnojo;

    carita[20].y = cejaExtY;
    carita[25].y = cejaExtY;
    carita[23].y = cejaIntY;
    carita[28].y = cejaIntY;
    carita[33].y = comisuraDerY;
    carita[37].y = comisuraIzqY;

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glEnable(GL_POLYGON_OFFSET_FILL);
    glPolygonOffset(1.0f, 1.0f);

    for (int i = 0; i < triangulos_tot; i++) {
        int a = triangulos[i][0];
        int b = triangulos[i][1];
        int c = triangulos[i][2];
        int mascara = (i < TRIS_MASCARA);

        if (mascara && texturaOK) {
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, id_textura);
            glColor3f(1.0f, 1.0f, 1.0f);
        } else {
            glDisable(GL_TEXTURE_2D);
            if (mascara) glColor3f(0.75f, 0.05f, 0.05f);
            else         glColor3f(0.9f, 0.75f, 0.65f);
        }

        calcularNormal(carita[a].x, carita[a].y, carita[a].z,
                       carita[b].x, carita[b].y, carita[b].z,
                       carita[c].x, carita[c].y, carita[c].z);

        glBegin(GL_TRIANGLES);
            glTexCoord2f(carita[a].u, carita[a].v);
            glVertex3f(carita[a].x, carita[a].y, carita[a].z);
            glTexCoord2f(carita[b].u, carita[b].v);
            glVertex3f(carita[b].x, carita[b].y, carita[b].z);
            glTexCoord2f(carita[c].u, carita[c].v);
            glVertex3f(carita[c].x, carita[c].y, carita[c].z);
        glEnd();
    }

    glDisable(GL_POLYGON_OFFSET_FILL);
    glDisable(GL_TEXTURE_2D);

    if (mostrarPuntos) {
        glDisable(GL_LIGHTING);
        glPointSize(6.0f);
        glColor3f(1.0f, 0.0f, 0.0f);
        glBegin(GL_POINTS);
            for (int i = 0; i < TOTAL_PUNTOS; i++) {
                glVertex3f(carita[i].x, carita[i].y, carita[i].z);
            }
        glEnd();
        glEnable(GL_LIGHTING);
    }
}