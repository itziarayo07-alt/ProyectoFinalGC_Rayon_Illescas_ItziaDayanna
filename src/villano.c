/*
 * ============================================================================
 * ARCHIVO: villano.c
 * PROYECTO: Sombras en la Pasarela de Medianoche
 * DESCRIPCIÓN GENERAL:

 * ============================================================================
 */

#include "villano.h" // Incluye las estructuras (Vtx, VillanoBoss, N_PTS) y prototipos de villano.h
#include <stdio.h>   // Incluye entrada/salida estándar
#include <stdlib.h>  // Incluye utilidades generales (rand)
#include <math.h>    // Incluye funciones matemáticas

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 1. VARIABLES INTERNAS DEL MÓDULO (ENCAPSULADAS CON STATIC)
VillanoBoss boss;                // Instancia global del estado del villano
static Vtx vBase[N_PTS];         // Almacena los 65 vértices neutros leídos de vertices.txt
static Vtx vObjetivo[N_PTS];     // Almacena la meta geométrica de la expresión elegida
static Vtx vAct[N_PTS];          // Almacena los vértices actuales interpolados en pantalla

static GLuint texId;             // ID en GPU de la textura de piel de porcelana con rubor
static GLuint texIrisId;         // ID en GPU de la textura circular degradada verde del iris
static GLuint texDalmataId;      // ID en GPU de la textura procedural de manchas dálmata (Cruella)
static GLuint texCebraId;        // ID en GPU de la textura procedural de rayas de cebra (Cruella)
static float tiempoLunar = 0.0f; // Acumulador de tiempo para animar el color de los lunares

// 2. DEFINICIÓN DE MATERIALES REACTIVOS A LA LUZ (glMaterialfv)
//    Nota: Cada arreglo tiene 4 valores {Rojo, Verde, Azul, Alpha} de 0.0f a 1.0f.

// Material: Piel (porcelana pálida mate con bajo brillo especular)
static const GLfloat mPielAmb[]  = {0.80f, 0.80f, 0.80f, 1.0f}; // Reflejo ambiental
static const GLfloat mPielDif[]  = {0.95f, 0.94f, 0.94f, 1.0f}; // Color difuso principal
static const GLfloat mPielSpe[]  = {0.05f, 0.05f, 0.05f, 1.0f}; // Reflejo especular mínimo
static const GLfloat mPielShi[]  = {5.0f};                      // Brillo mate (0-128)

// Material: Cejas (rojo cobrizo)
static const GLfloat mCejasAmb[] = {0.35f, 0.08f, 0.02f, 1.0f}; // Sombra cobriza
static const GLfloat mCejasDif[] = {0.75f, 0.20f, 0.05f, 1.0f}; // Color difuso cobrizo
static const GLfloat mCejasSpe[] = {0.20f, 0.05f, 0.02f, 1.0f}; // Especular suave
static const GLfloat mCejasShi[] = {15.0f};                     // Concentración media

// Material: Labios (rojo carmesí con efecto gloss)
static const GLfloat mLipsAmb[]  = {0.25f, 0.01f, 0.01f, 1.0f}; // Sombra roja oscura
static const GLfloat mLipsDif[]  = {0.75f, 0.02f, 0.04f, 1.0f}; // Rojo carmesí vibrante
static const GLfloat mLipsSpe[]  = {1.00f, 1.00f, 1.00f, 1.0f}; // Destello blanco puro
static const GLfloat mLipsShi[]  = {96.0f};                     // Brillo alto tipo gloss

// Material: Ojos
static const GLfloat mOjosAmb[]  = {0.40f, 0.40f, 0.40f, 1.0f}; // Sombra gris suave
static const GLfloat mOjosDif[]  = {0.95f, 0.95f, 0.95f, 1.0f}; // Blanco limpio
static const GLfloat mOjosSpe[]  = {0.80f, 0.80f, 0.80f, 1.0f}; // Reflejo húmedo
static const GLfloat mOjosShi[]  = {64.0f};                     // Brillo marcado

// Material: Pupila
static const GLfloat mPupilaAmb[] = {0.02f, 0.02f, 0.02f, 1.0f}; // Negro en sombra
static const GLfloat mPupilaDif[] = {0.05f, 0.05f, 0.05f, 1.0f}; // Negro difuso
static const GLfloat mPupilaSpe[] = {0.80f, 0.80f, 0.80f, 1.0f}; // Punto de luz central
static const GLfloat mPupilaShi[] = {64.0f};                      // Brillo concentrado

// Material: Delineador negro estilo cat-eye
static const GLfloat mDelineadoAmb[] = {0.02f, 0.02f, 0.02f, 1.0f}; // Negro base
static const GLfloat mDelineadoDif[] = {0.05f, 0.05f, 0.05f, 1.0f}; // Negro mate
static const GLfloat mDelineadoSpe[] = {0.10f, 0.10f, 0.10f, 1.0f}; // Bajo reflejo
static const GLfloat mDelineadoShi[] = {10.0f};                     // Opaco

// Material: Delineador verde inferior
static const GLfloat mDelineadoVerdeAmb[] = {0.05f, 0.20f, 0.08f, 1.0f}; // Verde oscuro
static const GLfloat mDelineadoVerdeDif[] = {0.18f, 0.55f, 0.22f, 1.0f}; // Verde esmeralda
static const GLfloat mDelineadoVerdeSpe[] = {0.10f, 0.30f, 0.12f, 1.0f}; // Reflejo leve
static const GLfloat mDelineadoVerdeShi[] = {16.0f};                     // Brillo suave

// Material: Sombra turquesa ojo derecho (estética Sombrerero)
static const GLfloat mSombraSombrereroAmb[] = {0.02f, 0.15f, 0.20f, 1.0f}; // Sombra azulada
static const GLfloat mSombraSombrereroDif[] = {0.10f, 0.55f, 0.65f, 1.0f}; // Turquesa vivo
static const GLfloat mSombraSombrereroSpe[] = {0.05f, 0.10f, 0.15f, 1.0f}; // Reflejo mínimo
static const GLfloat mSombraSombrereroShi[] = {8.0f};                      // Mate

// Material: Sombra gris ahumada ojo izquierdo 
static const GLfloat mSombraCruellaAmb[] = {0.05f, 0.05f, 0.05f, 1.0f}; // Gris oscuro
static const GLfloat mSombraCruellaDif[] = {0.20f, 0.20f, 0.25f, 1.0f}; // Ahumado
static const GLfloat mSombraCruellaSpe[] = {0.05f, 0.05f, 0.05f, 1.0f}; // Sin brillo
static const GLfloat mSombraCruellaShi[] = {5.0f};                      // Mate


// 3. TOPOLOGÍA DEL GRAFO FACIAL (ARISTAS Y TRIÁNGULOS INDEXADOS)

static const int aristas[][2] = {
    {0,1},{1,3},{3,5},{5,7},{7,9},{9,11},{11,13},{13,12},
    {12,10},{10,8},{8,6},{6,4},{4,2},{2,0},
    {0,14},{1,14},{2,14},{1,61},{61,14},{2,62},{62,14},{61,3},{62,4},{61,16},
    {61,17},{62,21},{62,20},{14,17},{14,20},{14,19},{19,17},{19,20},{19,36},
    {15,16},{16,17},{15,18},{18,16},{18,17},{20,21},{21,22},
    {20,23},{21,23},{22,23},{17,36},{20,36},{15,25},{18,26},{23,31},{22,32},
    {24,25},{25,26},{26,27},{27,28},{28,29},{29,24},{15,24},{18,26},{17,27},
    {30,31},{31,32},{32,33},{33,34},{34,35},{35,30},{22,33},{23,32},{20,30},{17,26},{20,31},{27,36},{30,36},
    {36,63},{36,64},{36,37},{63,37},{64,37},{27,63},{30,64},{28,63},{35,64},
    {63,40},{64,41},{28,40},{35,41},{29,40},{34,41},
    {37,38},{37,40},{37,41},
    {38,39},{38,40},{38,41},
    {40,39},{41,39},
    {40,42},{41,43},{39,44},{42,44},{43,44},
    {3,55},{5,55},{24,55},{29,55},{55,59},{59,57},{5,57},{7,57},{59,40},{57,40},{57,47},{4,56},
    {6,56},{33,56},{34,56},{56,60},{60,58},{6,58},{8,58},{60,41},{58,41},{58,49},{40,47},{41,49},{29,59},{34,60},
    {44,45},{44,46},{44,48},{45,47},{46,49},{45,48},{46,48},{42,45},{43,46},
    {47,52},{53,49},{50,51},{52,51},{53,51},{48,50},{47,50},{49,50},
    {51,54},{57,9},{58,10},{47,9},{49,10},{47,11},{49,12},{54,11},{54,53},
    {54,52},{54,12},{54,13},{52,11},{53,12}
};
static const int totalArist = sizeof(aristas) / sizeof(aristas[0]);

// Triángulos cerrados que conforman la superficie de la piel
static const int trPiel[][3] = {
    {0, 1, 14}, {1, 61, 14}, {0, 14, 2}, {2, 14, 62},
    {1, 3, 61}, {2, 62, 4}, {14, 61, 17}, {14, 62, 20},
    {14, 17, 19}, {14, 19, 20}, {19, 17, 36}, {19, 36, 20},
    {3, 55, 61}, {4, 62, 56}, {61, 15, 55}, {62, 22, 56},
    {15, 25, 55}, {22, 32, 56}, {61, 16, 17}, {62, 20, 21},
    {61, 15, 25}, {62, 22, 56}, {62, 20, 56}, {20, 31, 56},
    {18, 25, 26}, {17, 18, 26}, {17, 26, 27}, {17, 27, 36},
    {20, 30, 31}, {20, 31, 23}, {23, 31, 32}, {20, 36, 30},
    {3, 5, 55}, {5, 59, 55}, {24, 55, 29}, {29, 55, 59},
    {4, 56, 6}, {6, 56, 60}, {33, 56, 34}, {34, 60, 56},
    {5, 7, 57}, {5, 57, 59}, {6, 60, 58}, {6, 58, 8},
    {36, 63, 37}, {36, 37, 64}, {27, 36, 63}, {30, 64, 36},
    {63, 40, 37}, {64, 37, 41}, {37, 38, 40}, {37, 41, 38},
    {38, 39, 40}, {38, 41, 39}, {28, 63, 40}, {35, 41, 64},
    {27, 28, 63}, {30, 64, 35}, {29, 40, 59}, {34, 60, 41},
    {28, 29, 40}, {34, 35, 41}, {39, 40, 44}, {39, 44, 41},
    {40, 42, 44}, {41, 43, 44}, {40, 42, 45}, {44, 42, 45},
    {42, 44, 45}, {43, 44, 46}, {40, 42, 47}, {41, 43, 49},
    {44, 43, 46}, {41, 43, 46}, {44, 45, 48}, {44, 48, 46},
    {42, 45, 47}, {43, 46, 49}, {40, 47, 57}, {40, 59, 57},
    {41, 49, 58}, {41, 58, 60}, {40, 47, 59}, {41, 49, 60},
    {47, 57, 9}, {49, 10, 58}, {47, 9, 11}, {49, 12, 10},
    {47, 11, 52}, {49, 53, 12}, {51, 52, 54}, {51, 54, 53},
    {54, 11, 13}, {54, 13, 12}, {52, 11, 54}, {53, 54, 12},
    {7, 9, 57}, {8, 58, 10}
};
static const int totalTrPiel = sizeof(trPiel) / sizeof(trPiel[0]);

// Triángulos de labios, cejas y cuencas oculares
static const int trLips[][3] = {
    {45, 47, 48}, {46, 48, 49}, {47, 50, 48}, {48, 50, 49},
    {47, 52, 50}, {49, 50, 53}, {50, 51, 52}, {50, 51, 53}
};
static const int totalTrLips = sizeof(trLips) / sizeof(trLips[0]);

static const int trCejas[][3] = {
    {15, 16, 18}, {16, 17, 18}, {20, 21, 23}, {21, 22, 23}
};
static const int totalTrCejas = sizeof(trCejas) / sizeof(trCejas[0]);

static const int trOjos[][3] = {
    {24, 25, 29}, {25, 26, 29}, {26, 28, 29}, {26, 27, 28},
    {30, 31, 35}, {31, 32, 35}, {32, 34, 35}, {32, 33, 34}
};
static const int totalTrOjos = sizeof(trOjos) / sizeof(trOjos[0]);


// 4. FUNCIONES MATEMÁTICAS Y DE CÁLCULO GEOMÉTRICO

/*
 * Función: calcNormalTri
 * Propósito: Calcula el vector normal unitario perpendicular a un triángulo ABC
              mediante producto cruz (V1 x V2) para el cálculo de iluminación.
 */
static void calcNormalTri(Vtx a, Vtx b, Vtx c, float *n) {
    float v1x = b.x - a.x, v1y = b.y - a.y, v1z = b.z - a.z; // Vector arista AB
    float v2x = c.x - a.x, v2y = c.y - a.y, v2z = c.z - a.z; // Vector arista AC

    n[0] = v1y * v2z - v1z * v2y; // Componente X del producto cruz
    n[1] = v1z * v2x - v1x * v2z; // Componente Y del producto cruz
    n[2] = v1x * v2y - v1y * v2x; // Componente Z del producto cruz

    float mag = sqrtf(n[0]*n[0] + n[1]*n[1] + n[2]*n[2]); // Magnitud euclidiana
    if (mag > 1e-5f) { // Evita división entre cero en triángulos degenerados
        n[0] /= mag;   // Normaliza componente X a longitud 1.0
        n[1] /= mag;   // Normaliza componente Y a longitud 1.0
        n[2] /= mag;   // Normaliza componente Z a longitud 1.0
    }
}

/*
 * Función: calcNormalVert
 * Propósito: Promedia las normales de todos los triángulos adyacentes a un vértice
              para lograr sombreado suave en la piel.
 */
static void calcNormalVert(int v_id, float *nOut) {
    nOut[0] = 0.0f; nOut[1] = 0.0f; nOut[2] = 0.0f; // Inicializa acumulador en cero

    // Puntos centrales del puente nasal y párpados apuntan directo hacia +Z
    if (v_id == 25 || v_id == 26 || v_id == 31 || v_id == 32 ||
        v_id == 36 || v_id == 37 || v_id == 38 || v_id == 39) {
        nOut[2] = 1.0f;
        return;
    }

    // Recorre la malla buscando los triángulos incidentes al vértice v_id
    for (int i = 0; i < totalTrPiel; i++) {
        int a = trPiel[i][0], b = trPiel[i][1], c = trPiel[i][2];
        if (a == v_id || b == v_id || c == v_id) {
            float nTri[3];
            calcNormalTri(vAct[a], vAct[b], vAct[c], nTri); // Normal de la faceta
            if (nTri[2] < 0.0f) { // Asegura orientación frontal (+Z)
                nTri[0] = -nTri[0]; nTri[1] = -nTri[1]; nTri[2] = -nTri[2];
            }
            nOut[0] += nTri[0]; nOut[1] += nTri[1]; nOut[2] += nTri[2]; // Acumula
        }
    }

    // Normaliza el vector resultante a longitud unitaria (1.0)
    float mag = sqrtf(nOut[0]*nOut[0] + nOut[1]*nOut[1] + nOut[2]*nOut[2]);
    if (mag > 1e-5f) {
        nOut[0] /= mag; nOut[1] /= mag; nOut[2] /= mag;
    } else {
        nOut[2] = 1.0f;
    }
}

/*
 * Función: calcZ
 * Propósito: Asigna la profundidad tridimensional (eje Z) a cada punto anatómico
 *            del rostro (relieve en nariz, pómulos, frente, ojos y mentón).
 */
static float calcZ(int id) {
    switch(id) {
        // Frente y sienes
        case 0:  return  0.020f;
        case 14: return  0.030f; // Entrecejo
        case 1: case 2:   return -0.010f;
        case 61: case 62: return -0.020f;
        case 3: case 4:   return -0.035f;

        // Cejas
        case 16: case 17: case 20: case 21: return  0.015f;
        case 18: case 23:                   return  0.005f;
        case 15: case 22:                   return -0.015f;

        // Nariz (máximo relieve positivo en Z)
        case 39: return 0.110f; 
        case 38: return 0.095f;
        case 37: return 0.075f;
        case 36: return 0.045f;
        case 63: case 64: return 0.020f;
        case 40: case 41: return 0.025f;

        // Pómulos y mejillas
        case 55: case 56: return -0.01f;
        case 59: case 60: return  0.02f;
        case 57: case 58: return -0.02f;
        case 5: case 6:   return -0.07f;

        // Ojos
        case 24: case 25: case 26: case 27: case 28: case 29:
        case 30: case 31: case 32: case 33: case 34: case 35:
            return 0.015f;

        // Boca y labios
        case 42: case 43: case 44: case 45: case 46: return 0.020f;
        case 47: case 49: case 48: case 50:          return 0.018f;

        // Mentón y mandíbula
        case 13: return  0.040f;
        case 54: return  0.030f;
        case 52: case 53: case 51: return  0.020f;
        case 11: case 12:          return -0.030f;
        case 7: case 8:            return -0.070f;
        case 9: case 10:           return -0.080f;

        default: return 0.0f;
    }
}


// 5. GENERACIÓN PROCEDURAL DE TEXTURAS 2D EN MEMORIA GPU

/*
 * Función: genTextura
 * Propósito: Genera la textura de piel de porcelana pálida con
              rubor rosado en mejillas y punta de la nariz, y la sube a la GPU.
 */
static void genTextura(void) {
    GLubyte px[T_H][T_W][3]; // Matriz RGB de 64x64 píxeles en memoria RAM

    for(int i = 0; i < T_H; i++) {
        for(int j = 0; j < T_W; j++) {
            int ruido = (rand() % 7) - 3; // Textura sutil de porcelana
            int r = 248 + ruido;
            int g = 245 + ruido;
            int b = 245 + ruido;

            float u = (float)j / (T_W - 1); // Coordenada UV horizontal [0.0, 1.0]
            float v = (float)i / (T_H - 1); // Coordenada UV vertical [0.0, 1.0]

            // Toque rosado en la punta de la nariz
            float distNariz = sqrtf((u - 0.56f)*(u - 0.56f) + (v - 0.62f)*(v - 0.62f));
            if (distNariz < 0.05f) {
                float factor = (1.0f - (distNariz / 0.05f));
                r = (int)(r * (1.0f - factor) + 235 * factor);
                g = (int)(g * (1.0f - factor) + 115 * factor);
                b = (int)(b * (1.0f - factor) + 130 * factor);
            }

            // Rubor en mejilla derecha
            float distMejDer = sqrtf((u - 0.34f)*(u - 0.34f) + (v - 0.60f)*(v - 0.60f));
            if (distMejDer < 0.13f) { // [LIVE CODING - MODIFICABLE]: Radio del rubor
                float factor = (1.0f - (distMejDer / 0.13f));
                r = (int)(r * (1.0f - factor) + 242 * factor);
                g = (int)(g * (1.0f - factor) + 110 * factor);
                b = (int)(b * (1.0f - factor) + 135 * factor);
            }

            // Rubor en mejilla izquierda
            float distMejIzq = sqrtf((u - 0.76f)*(u - 0.76f) + (v - 0.60f)*(v - 0.60f));
            if (distMejIzq < 0.13f) {
                float factor = (1.0f - (distMejIzq / 0.13f));
                r = (int)(r * (1.0f - factor) + 242 * factor);
                g = (int)(g * (1.0f - factor) + 110 * factor);
                b = (int)(b * (1.0f - factor) + 135 * factor);
            }

            px[i][j][0] = (GLubyte)fmax(0, fmin(255, r)); // Canal Rojo
            px[i][j][1] = (GLubyte)fmax(0, fmin(255, g)); // Canal Verde
            px[i][j][2] = (GLubyte)fmax(0, fmin(255, b)); // Canal Azul
        }
    }

    glGenTextures(1, &texId);                                          // Reserva ID en GPU
    glBindTexture(GL_TEXTURE_2D, texId);                              // Enlaza textura activa
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);      // Evita repetición en U
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);      // Evita repetición en V
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // Suavizado al acercar
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // Suavizado al alejar
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, T_W, T_H, 0, GL_RGB, GL_UNSIGNED_BYTE, px);
}

/*
 * Función: genTexturaIris
 * Propósito: Crea una textura radial degradada en verde ácido para el iris ocular.
 */
static void genTexturaIris(void) {
    GLubyte px[64][64][3];
    float cx = 31.5f, cy = 31.5f;

    for(int i = 0; i < 64; i++) {
        for(int j = 0; j < 64; j++) {
            float dist = sqrtf((i - cx)*(i - cx) + (j - cy)*(j - cy)) / 31.5f;
            if (dist > 1.0f) dist = 1.0f;

            // Degradado radial de verde neón central a verde oscuro periférico
            px[i][j][0] = (GLubyte)((1.0f - dist) * 120 + dist * 20);
            px[i][j][1] = (GLubyte)((1.0f - dist) * 230 + dist * 80);
            px[i][j][2] = (GLubyte)((1.0f - dist) * 100 + dist * 30);
        }
    }

    glGenTextures(1, &texIrisId);
    glBindTexture(GL_TEXTURE_2D, texIrisId);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 64, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, px);
}


// 6. SUB-FUNCIONES DE RENDERIZADO DE DETALLES FACIALES Y SOMBRERO

/*
 * Función: dibujarCirculoOjo
 * Propósito: Dibuja un disco relleno usando GL_TRIANGLE_FAN en (cx, cy, cz + offsetZ).
              Se utiliza para dibujar las pupilas negras dentro de los ojos.
 */
static void dibujarCirculoOjo(float cx, float cy, float cz, float radio,
                              const GLfloat *amb, const GLfloat *dif,
                              const GLfloat *spe, const GLfloat *shi, float offsetZ) {
    glMaterialfv(GL_FRONT, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, dif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, spe);
    glMaterialfv(GL_FRONT, GL_SHININESS, shi);

    glBegin(GL_TRIANGLE_FAN); // Dibuja círculo relleno mediante abanico de triángulos
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(cx, cy, cz + offsetZ); // Vértice central del abanico
    for (int i = 0; i <= 30; i++) {
        float angle = 2.0f * 3.1415926f * (float)i / 30.0f;
        glVertex3f(cx + radio * cosf(angle), cy + radio * sinf(angle), cz + offsetZ);
    }
    glEnd();
}

/*
 * Función: dibujarIrisTexturizado
 * Propósito: Dibuja el iris circular mapeando la textura radial verde (texIrisId).
 */
static void dibujarIrisTexturizado(float cx, float cy, float cz, float radio, float offsetZ) {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texIrisId);
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE); // Combina textura con iluminación

    // Usa material blanco neutro para que no tiña el verde del iris
    glMaterialfv(GL_FRONT, GL_AMBIENT, mOjosAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mOjosDif);

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glTexCoord2f(0.5f, 0.5f); // Centro de la textura UV
    glVertex3f(cx, cy, cz + offsetZ);
    for (int i = 0; i <= 30; i++) {
        float angle = 2.0f * 3.1415926f * (float)i / 30.0f;
        float u = 0.5f + 0.5f * cosf(angle);
        float v = 0.5f + 0.5f * sinf(angle);
        glTexCoord2f(u, v); // Asigna coordenada UV antes de cada vértice
        glVertex3f(cx + radio * cosf(angle), cy + radio * sinf(angle), cz + offsetZ);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

/*
 * Función: dibujarDelineadoCatEye
 * Propósito: Dibuja el delineado negro estilo "cat-eye" en los párpados superiores
              y el delineado verde ácido en los párpados inferiores usando GL_TRIANGLE_STRIP.
 */
static void dibujarDelineadoCatEye(void) {
    glMaterialfv(GL_FRONT, GL_AMBIENT, mDelineadoAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mDelineadoDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mDelineadoSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mDelineadoShi);

    // Párpado superior ojo derecho
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[24].x - 0.018f, vAct[24].y - 0.005f, vAct[24].z + 0.003f);
    glVertex3f(vAct[24].x,         vAct[24].y + 0.015f, vAct[24].z + 0.003f);
    glVertex3f(vAct[25].x,         vAct[25].y,          vAct[25].z + 0.003f);
    glVertex3f(vAct[25].x,         vAct[25].y + 0.018f, vAct[25].z + 0.003f);
    glVertex3f(vAct[26].x,         vAct[26].y,          vAct[26].z + 0.003f);
    glVertex3f(vAct[26].x,         vAct[26].y + 0.015f, vAct[26].z + 0.003f);
    glVertex3f(vAct[27].x,         vAct[27].y,          vAct[27].z + 0.003f);
    glVertex3f(vAct[27].x,         vAct[27].y + 0.008f, vAct[27].z + 0.003f);
    glEnd();

    // Párpado superior ojo izquierdo
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[30].x,         vAct[30].y,          vAct[30].z + 0.003f);
    glVertex3f(vAct[30].x,         vAct[30].y + 0.008f, vAct[30].z + 0.003f);
    glVertex3f(vAct[31].x,         vAct[31].y,          vAct[31].z + 0.003f);
    glVertex3f(vAct[31].x,         vAct[31].y + 0.015f, vAct[31].z + 0.003f);
    glVertex3f(vAct[32].x,         vAct[32].y,          vAct[32].z + 0.003f);
    glVertex3f(vAct[32].x,         vAct[32].y + 0.018f, vAct[32].z + 0.003f);
    glVertex3f(vAct[33].x + 0.018f, vAct[33].y - 0.005f, vAct[33].z + 0.003f);
    glVertex3f(vAct[33].x,         vAct[33].y + 0.015f, vAct[33].z + 0.003f);
    glEnd();

    // Delineado inferior verde ácido
    glMaterialfv(GL_FRONT, GL_AMBIENT, mDelineadoVerdeAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mDelineadoVerdeDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mDelineadoVerdeSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mDelineadoVerdeShi);

    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[29].x, vAct[29].y, vAct[29].z + 0.004f);
    glVertex3f(vAct[29].x, vAct[29].y - 0.012f, vAct[29].z + 0.004f);
    glVertex3f(vAct[28].x, vAct[28].y, vAct[28].z + 0.004f);
    glVertex3f(vAct[28].x, vAct[28].y - 0.012f, vAct[28].z + 0.004f);
    glVertex3f(vAct[27].x, vAct[27].y, vAct[27].z + 0.004f);
    glVertex3f(vAct[27].x, vAct[27].y - 0.008f, vAct[27].z + 0.004f);
    glEnd();

    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[34].x, vAct[34].y, vAct[34].z + 0.004f);
    glVertex3f(vAct[34].x, vAct[34].y - 0.012f, vAct[34].z + 0.004f);
    glVertex3f(vAct[35].x, vAct[35].y, vAct[35].z + 0.004f);
    glVertex3f(vAct[35].x, vAct[35].y - 0.012f, vAct[35].z + 0.004f);
    glVertex3f(vAct[30].x, vAct[30].y, vAct[30].z + 0.004f);
    glVertex3f(vAct[30].x, vAct[30].y - 0.008f, vAct[30].z + 0.004f);
    glEnd();
}

/*
 * Función: dibujarSombraOjos
 * Propósito: Dibuja el maquillaje dual de sombras en los párpados:
              turquesa vivo en el ojo derecho (Sombrerero) y gris ahumado en el
              ojo izquierdo (Cruella).
 */
static void dibujarSombraOjos(void) {
    // Ojo derecho: Turquesa Sombrerero
    glMaterialfv(GL_FRONT, GL_AMBIENT, mSombraSombrereroAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mSombraSombrereroDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mSombraSombrereroSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mSombraSombrereroShi);

    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[24].x - 0.012f, vAct[24].y,          vAct[24].z + 0.002f);
    glVertex3f(vAct[24].x - 0.022f, vAct[24].y + 0.045f, vAct[24].z + 0.002f);
    glVertex3f(vAct[25].x,         vAct[25].y + 0.005f, vAct[25].z + 0.002f);
    glVertex3f(vAct[25].x,         vAct[25].y + 0.055f, vAct[25].z + 0.002f);
    glVertex3f(vAct[26].x,         vAct[26].y + 0.005f, vAct[26].z + 0.002f);
    glVertex3f(vAct[26].x,         vAct[26].y + 0.050f, vAct[26].z + 0.002f);
    glVertex3f(vAct[27].x,         vAct[27].y,          vAct[27].z + 0.002f);
    glVertex3f(vAct[27].x + 0.005f, vAct[27].y + 0.035f, vAct[27].z + 0.002f);
    glEnd();

    // Ojo izquierdo: Gris oscuro Cruella
    glMaterialfv(GL_FRONT, GL_AMBIENT, mSombraCruellaAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mSombraCruellaDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mSombraCruellaSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mSombraCruellaShi);

    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[30].x - 0.005f, vAct[30].y,          vAct[30].z + 0.002f);
    glVertex3f(vAct[30].x - 0.005f, vAct[30].y + 0.035f, vAct[30].z + 0.002f);
    glVertex3f(vAct[31].x,         vAct[31].y + 0.005f, vAct[31].z + 0.002f);
    glVertex3f(vAct[31].x,         vAct[31].y + 0.050f, vAct[31].z + 0.002f);
    glVertex3f(vAct[32].x,         vAct[32].y + 0.005f, vAct[32].z + 0.002f);
    glVertex3f(vAct[32].x,         vAct[32].y + 0.055f, vAct[32].z + 0.002f);
    glVertex3f(vAct[33].x + 0.012f, vAct[33].y,          vAct[33].z + 0.002f);
    glVertex3f(vAct[33].x + 0.022f, vAct[33].y + 0.045f, vAct[33].z + 0.002f);
    glEnd();
}

/*
 * Función: dibujarLunar
 * Propósito: Dibuja un corazón paramétrico y un rombo/diamante en la mejilla derecha
              que cambian de color continuamente mediante ondas senoidales (tiempoLunar).

 */
static void dibujarLunar(void) {
    // Oscilación senoidal de color RGB para el efecto mágico del villano
    float colR = 0.5f + 0.5f * sinf(tiempoLunar);
    float colG = 0.5f + 0.5f * sinf(tiempoLunar + 2.0f);
    float colB = 0.5f + 0.5f * sinf(tiempoLunar + 4.0f);

    GLfloat mLunarAmb[] = { colR * 0.4f, colG * 0.4f, colB * 0.4f, 1.0f };
    GLfloat mLunarDif[] = { colR, colG, colB, 1.0f };
    GLfloat mLunarSpe[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat mLunarShi[] = { 128.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT, mLunarAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mLunarDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mLunarSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mLunarShi);

    // Corazón paramétrico en pómulo derecho
    float lX1 = vAct[24].x - 0.048f, lY1 = vAct[24].y - 0.045f, lZ1 = vAct[24].z + 0.005f;
    float r1 = 0.030f; //Radio del lunar de corazón
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(lX1, lY1 - 0.008f, lZ1);
    for (int i = 0; i <= 30; i++) {
        float t = 2.0f * 3.1415926f * (float)i / 30.0f;
        float dx = 16.0f * powf(sinf(t), 3.0f);
        float dy = 13.0f * cosf(t) - 5.0f * cosf(2.0f*t) - 2.0f * cosf(3.0f*t) - cosf(4.0f*t);
        glVertex3f(lX1 + dx * 0.0006f * r1 / 0.010f, lY1 + dy * 0.0006f * r1 / 0.010f, lZ1);
    }
    glEnd();

    // Diamante en pómulo derecho
    float lX2 = vAct[24].x - 0.030f, lY2 = vAct[24].y - 0.095f, lZ2 = vAct[24].z + 0.005f;
    float r2 = 0.024f; // [LIVE CODING - MODIFICABLE]: Tamaño del diamante
    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(lX2, lY2 + r2, lZ2); glVertex3f(lX2 - r2*0.75f, lY2, lZ2); glVertex3f(lX2 + r2*0.75f, lY2, lZ2);
    glVertex3f(lX2, lY2 - r2, lZ2); glVertex3f(lX2 - r2*0.75f, lY2, lZ2); glVertex3f(lX2 + r2*0.75f, lY2, lZ2);
    glEnd();
}
