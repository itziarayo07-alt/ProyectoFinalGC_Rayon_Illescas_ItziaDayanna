#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Definiciones de constantes para puntos y tamano de texturas
#define N_PTS 65
#define T_W 64
#define T_H 64

// Estructura para representar un punto 3D con sus coordenadas UV de textura
typedef struct {
    int id;            // Numero de identificacion del punto
    char tag[32];      // Nombre o etiqueta del punto
    float x, y, z;     // Posiciones en los ejes X, Y, Z
    float u, v;        // Coordenadas de textura 2D en U y V
} Vtx;

// Variables globales para guardar los puntos de la cara
Vtx vBase[N_PTS];      // Guarda los puntos originales leidos del archivo
Vtx vAct[N_PTS];       // Guarda los puntos modificados con las expresiones
static GLuint texId;   // Identificador de la textura de la piel
int mVer = 1;          // Eliges si renderizar en modo Solido (1) o Alambrico (0)

// Variables para traslacion, rotacion, escalado y zoom
float tx = 0.0f, ty = 0.0f;            // Posicion de movimiento en X e Y
float rx = 0.0f, ry = 0.0f;            // Angulos de giro de la cara
float sx = 1.0f, sy = 1.0f, sz = 1.0f; // Tamano o escala de la cara
float zm = 2.3f;                       // Distancia de la camara (zoom)
int mx, my;                            // Ultima posicion registrada del mouse
int mDown = 0;                         // Indica si se mantiene presionado el click
int currentProjection = 1;             // Tipo de camara: 1=Perspective, 2=Ortho, 3=Frustum

// Variables de textura y tiempo
static GLuint texIrisId; // Identificador de la textura del iris
float tiempoLunar = 0.0f; // Contador para animar el cambio de color en los lunares

// Configuracion de la fuente de luz
const GLfloat lAmb[] = {0.18f, 0.18f, 0.18f, 1.0f};  // Luz ambiental bajita
const GLfloat lDif[] = {0.85f, 0.85f, 0.85f, 1.0f};  // Luz directa para iluminar la cara
const GLfloat lSpe[] = {0.40f, 0.40f, 0.40f, 1.0f};  // Brillo del reflejo
const GLfloat lPos[] = {2.0f, 4.0f, 3.5f, 1.0f};     // Ubicacion del foco de luz

// Material: Piel (blanca de porcelana mate)
const GLfloat mPielAmb[]  = {0.80f, 0.80f, 0.80f, 1.0f};  // Color en la sombra
const GLfloat mPielDif[]  = {0.95f, 0.94f, 0.94f, 1.0f};  // Color pálido con luz
const GLfloat mPielSpe[]  = {0.05f, 0.05f, 0.05f, 1.0f};  // Brillo casi nulo (mate)
const GLfloat mPielShi[]  = {5.0f};                       // Opacidad mate

// Material: Cejas (rojo cobrizo pelirrojo)
const GLfloat mCejasAmb[]  = {0.35f, 0.08f, 0.02f, 1.0f};  // Base anaranjada oscura
const GLfloat mCejasDif[]  = {0.75f, 0.20f, 0.05f, 1.0f};  // Color cobrizo intenso
const GLfloat mCejasSpe[]  = {0.20f, 0.05f, 0.02f, 1.0f};  // Leve reflejo
const GLfloat mCejasShi[]  = {15.0f};                     // Brillo medio

// Material: Labios (rojo con brillo liquido intense)
const GLfloat mLipsAmb[]   = { 0.25f, 0.01f, 0.01f, 1.0f }; // Base roja oscura
const GLfloat mLipsDif[]   = { 0.75f, 0.02f, 0.04f, 1.0f }; // Rojo brillante
const GLfloat mLipsSpe[]   = { 1.0f,  1.0f,  1.0f,  1.0f }; // Destello blanco puro
const GLfloat mLipsShi[]   = { 96.0f };                    // Concentracion de brillo alto

// Material: Ojos (globos oculares blancos)
const GLfloat mOjosAmb[]   = {0.4f, 0.4f, 0.4f, 1.0f};     // Gris claro en la sombra
const GLfloat mOjosDif[]   = {0.95f, 0.95f, 0.95f, 1.0f};  // Blanco limpio al frente
const GLfloat mOjosSpe[]   = {0.8f, 0.8f, 0.8f, 1.0f};     // Reflejo alto
const GLfloat mOjosShi[]   = {64.0f};                      // Brillo marcado

// Material: Iris (verde aceitunado)
const GLfloat mIrisAmb[]   = {0.18f, 0.24f, 0.08f, 1.0f}; // Verde oscuro en sombra
const GLfloat mIrisDif[]   = {0.42f, 0.52f, 0.18f, 1.0f}; // Verde aceitunado al frente
const GLfloat mIrisSpe[]   = {0.30f, 0.35f, 0.15f, 1.0f}; // Reflejo suave
const GLfloat mIrisShi[]   = {32.0f};                     // Brillo medio

// Material: Pupila (negra)
const GLfloat mPupilaAmb[] = {0.02f, 0.02f, 0.02f, 1.0f};  // Negro base
const GLfloat mPupilaDif[] = {0.05f, 0.05f, 0.05f, 1.0f};  // Negro frontal
const GLfloat mPupilaSpe[] = {0.80f, 0.80f, 0.80f, 1.0f};  // Punto brillante al centro
const GLfloat mPupilaShi[] = {64.0f};                      // Brillo alto

// Material: Delineador negro estilo cat-eye
const GLfloat mDelineadoAmb[] = { 0.02f, 0.02f, 0.02f, 1.0f }; // Negro base
const GLfloat mDelineadoDif[] = { 0.05f, 0.05f, 0.05f, 1.0f }; // Negro mate
const GLfloat mDelineadoSpe[] = { 0.10f, 0.10f, 0.10f, 1.0f }; // Poco reflejo
const GLfloat mDelineadoShi[] = { 10.0f };                     // Opaco

// Material: Delineador verde inferior esmeralda
const GLfloat mDelineadoVerdeAmb[] = { 0.05f, 0.20f, 0.08f, 1.0f }; // Verde oscuro base
const GLfloat mDelineadoVerdeDif[] = { 0.18f, 0.55f, 0.22f, 1.0f }; // Verde esmeralda vivo
const GLfloat mDelineadoVerdeSpe[] = { 0.10f, 0.30f, 0.12f, 1.0f }; // Reflejo suave
const GLfloat mDelineadoVerdeShi[] = { 16.0f };                     // Brillo medio

// Material: Sombra gris ahumada
const GLfloat mSombraOjosAmb[] = { 0.05f, 0.05f, 0.05f, 1.0f }; // Base gris
const GLfloat mSombraOjosDif[] = { 0.15f, 0.15f, 0.18f, 1.0f }; // Gris ahumado
const GLfloat mSombraOjosSpe[] = { 0.10f, 0.10f, 0.12f, 1.0f }; // Reflejo bajo
const GLfloat mSombraOjosShi[] = { 10.0f };                     // Opaco

// Material: Lunar negro mate
const GLfloat mLunarAmb[]   = { 0.01f, 0.01f, 0.01f, 1.0f }; // Negro base
const GLfloat mLunarDif[]   = { 0.02f, 0.02f, 0.02f, 1.0f }; // Negro mate
const GLfloat mLunarSpe[]   = { 0.05f, 0.05f, 0.05f, 1.0f }; // Sin reflejo
const GLfloat mLunarShi[]   = { 5.0f };                      // Opaco

// Material: Sombra turquesa ojo derecho (Sombrerero)
const GLfloat mSombraSombrereroAmb[] = { 0.02f, 0.15f, 0.20f, 1.0f }; // Base azulina
const GLfloat mSombraSombrereroDif[] = { 0.10f, 0.55f, 0.65f, 1.0f }; // Turquesa vivo
const GLfloat mSombraSombrereroSpe[] = { 0.05f, 0.10f, 0.15f, 1.0f }; // Reflejo suave
const GLfloat mSombraSombrereroShi[] = { 8.0f };                      // Mate

// Material: Sombra gris oscura ojo izquierdo (Cruella)
const GLfloat mSombraCruellaAmb[] = { 0.05f, 0.05f, 0.05f, 1.0f }; // Gris oscuro base
const GLfloat mSombraCruellaDif[] = { 0.20f, 0.20f, 0.25f, 1.0f }; // Negro ahumado
const GLfloat mSombraCruellaSpe[] = { 0.05f, 0.05f, 0.05f, 1.0f }; // Sin reflejo
const GLfloat mSombraCruellaShi[] = { 5.0f };                      // Mate

// Lista de conexiones de lineas entre puntos de la malla
const int aristas[][2] = {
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
const int totalArist = sizeof(aristas)/sizeof(aristas[0]);

// Triangulos para formar la piel de la cara
const int trPiel[][3] = {
    {0, 1, 14}, {1, 61, 14}, {0, 14, 2}, {2, 14, 62},
    {1, 3, 61}, {2, 62, 4}, {14, 61, 17}, {14, 62, 20},
    {14, 17, 19}, {14, 19, 20}, {19, 17, 36}, {19, 36, 20},
    {3, 55, 61}, {4, 62, 56},
    {61, 15, 55}, {62, 22, 56},
    {15, 25, 55}, {22, 32, 56},
    {61, 16, 17}, {62, 20, 21},
    {61, 15, 25}, {62, 22, 56},
    {62, 20, 56}, {20, 31, 56},
    {18, 25, 26}, {17, 18, 26}, {17, 26, 27}, {17, 27, 36},
    {20, 30, 31}, {20, 31, 23}, {23, 31, 32}, {20, 36, 30},
    {3, 5, 55}, {5, 59, 55}, {24, 55, 29}, {29, 55, 59},
    {4, 56, 6}, {6, 56, 60}, {33, 56, 34}, {34, 60, 56},
    {5, 7, 57}, {5, 57, 59}, {6, 60, 58}, {6, 58, 8},
    {36, 63, 37}, {36, 37, 64}, {27, 36, 63}, {30, 64, 36},
    {63, 40, 37}, {64, 37, 41}, 
    {37, 38, 40}, {37, 41, 38}, 
    {38, 39, 40}, {38, 41, 39}, 
    {28, 63, 40}, {35, 41, 64}, {27, 28, 63}, {30, 64, 35},
    {29, 40, 59}, {34, 60, 41}, {28, 29, 40}, {34, 35, 41},
    {39, 40, 44}, {39, 44, 41},
    {40, 42, 44}, {41, 43, 44},
    {40, 42, 45}, {44, 42, 45},
    {42, 44, 45}, {43, 44, 46},
    {40, 42, 47}, {41, 43, 49},
    {44, 43, 46}, {41, 43, 46},
    {44, 45, 48}, {44, 48, 46},
    {42, 45, 47}, {43, 46, 49},
    {40, 47, 57}, {40, 59, 57}, {41, 49, 58}, {41, 58, 60}, {40, 47, 59}, {41, 49, 60},
    {47, 57, 9}, {49, 10, 58}, {47, 9, 11}, {49, 12, 10},
    {47, 11, 52}, {49, 53, 12}, {51, 52, 54}, {51, 54, 53},
    {54, 11, 13}, {54, 13, 12}, {52, 11, 54}, {53, 54, 12},
    {7, 9, 57}, {8, 58, 10}
};
const int totalTrPiel = sizeof(trPiel)/sizeof(trPiel[0]);

// Triangulos para formar los labios
const int trLips[][3] = {
    {45, 47, 48}, {46, 48, 49},
    {47, 50, 48}, {48, 50, 49},
    {47, 52, 50}, {49, 50, 53},
    {50, 51, 52}, {50, 51, 53}
};
const int totalTrLips = sizeof(trLips)/sizeof(trLips[0]);

// Triangulos para formar las cejas
const int trCejas[][3] = {
    {15, 16, 18}, {16, 17, 18}, {20, 21, 23}, {21, 22, 23}
};
const int totalTrCejas = sizeof(trCejas)/sizeof(trCejas[0]);

// Triangulos para formar las bases de los ojos
const int trOjos[][3] = {
    {24, 25, 29}, {25, 26, 29}, {26, 28, 29}, {26, 27, 28},
    {30, 31, 35}, {31, 32, 35}, {32, 34, 35}, {32, 33, 34}
};
const int totalTrOjos = sizeof(trOjos)/sizeof(trOjos[0]);

/*
 * Función: calcNormalTri
 * Propósito: Calcula la normal perpendicular de un triangulo formado por 3 puntos.
 * Utilidad: Saca la flecha de direccion a 90 grados para que la luz rebot en cada cara.
 */
void calcNormalTri(Vtx a, Vtx b, Vtx c, float *n) {
    // Saca las distancias en X, Y, Z del primer lado (punto A a punto B)
    float v1x = b.x - a.x, v1y = b.y - a.y, v1z = b.z - a.z;
    // Saca las distancias en X, Y, Z del segundo lado (punto A a punto C)
    float v2x = c.x - a.x, v2y = c.y - a.y, v2z = c.z - a.z;

    // Aplica formula de producto cruz para sacar la perpendicular
    n[0] = v1y * v2z - v1z * v2y; // Componente X
    n[1] = v1z * v2x - v1x * v2z; // Componente Y
    n[2] = v1x * v2y - v1y * v2x; // Componente Z

    // Saca la longitud total con Pitagoras y normaliza a 1.0
    float mag = sqrtf(n[0]*n[0] + n[1]*n[1] + n[2]*n[2]);
    if (mag > 1e-5f) { // Revisa que no sea 0 para no dividir entre 0
        n[0] /= mag;   // Normaliza X
        n[1] /= mag;   // Normaliza Y
        n[2] /= mag;   // Normaliza Z
    }
}

/*
 * Función: genTextura
 * Propósito: Genera una textura de piel pálida de porcelana en memoria GPU.
 * Utilidad: Pinta el fondo claro, la nariz roja y el rubor rosa de los cachetes.
 */
void genTextura(void) {
    GLubyte px[T_H][T_W][3]; // Matriz de 64x64 pixeles en formato RGB

    for(int i = 0; i < T_H; i++) { // Recorre de arriba a abajo
        for(int j = 0; j < T_W; j++) { // Recorre de izquierda a derecha
            // Genera tono base claro de porcelana con ruido suave
            int ruido = (rand() % 7) - 3; // Variacion aleatoria entre -3 y 3
            int r = 248 + ruido;          // Color base Rojo
            int g = 245 + ruido;          // Color base Verde
            int b = 245 + ruido;          // Color base Azul

            // Convierte la posicion del pixel a coordenadas de textura UV (0.0 a 1.0)
            float u = (float)j / (T_W - 1); // Posicion horizontal UV
            float v = (float)i / (T_H - 1); // Posicion vertical UV

            // 1. Nariz: Pinta el toque rojo en la punta
            float distNariz = sqrtf((u - 0.56f)*(u - 0.56f) + (v - 0.62f)*(v - 0.62f));
            if (distNariz < 0.05f) { // Si esta dentro del circulito de la nariz
                float factor = (1.0f - (distNariz / 0.05f));  // Suaviza la orilla
                r = (int)(r * (1.0f - factor) + 235 * factor); // Pinta mas rojo
                g = (int)(g * (1.0f - factor) + 115 * factor);
                b = (int)(b * (1.0f - factor) + 130 * factor);
            }

            // 2. Mejilla Izquierda: Pinta el rubor rosado
            float distMejDer = sqrtf((u - 0.34f)*(u - 0.34f) + (v - 0.60f)*(v - 0.60f));
            if (distMejDer < 0.13f) { // Si esta dentro del radio del cachete
                float factor = (1.0f - (distMejDer / 0.13f));  // Mezcla suave
                r = (int)(r * (1.0f - factor) + 242 * factor); // Mezcla tono rosado
                g = (int)(g * (1.0f - factor) + 110 * factor);
                b = (int)(b * (1.0f - factor) + 135 * factor);
            }

            // 3. Mejilla Derecha: Pinta el rubor rosado
            float distMejIzq = sqrtf((u - 0.76f)*(u - 0.76f) + (v - 0.60f)*(v - 0.60f));
            if (distMejIzq < 0.13f) { // Si esta dentro del radio del cachete
                float factor = (1.0f - (distMejIzq / 0.13f));  // Mezcla suave
                r = (int)(r * (1.0f - factor) + 242 * factor); // Mezcla tono rosado
                g = (int)(g * (1.0f - factor) + 110 * factor);
                b = (int)(b * (1.0f - factor) + 135 * factor);
            }

            // Asegura que los limites de color no se pasen de 0 a 255
            px[i][j][0] = (GLubyte)fmax(0, fmin(255, r)); // Guarda componente Rojo
            px[i][j][1] = (GLubyte)fmax(0, fmin(255, g)); // Guarda componente Verde
            px[i][j][2] = (GLubyte)fmax(0, fmin(255, b)); // Guarda componente Azul
        }
    }

    // Configura y sube la textura a la memoria de la GPU
    glGenTextures(1, &texId);                                          // Crea ID unico de la textura
    glBindTexture(GL_TEXTURE_2D, texId);                              // Activa la textura de la piel
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);      // Congela bordes horizontales
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);      // Congela bordes verticales
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // Suaviza la imagen al acercarse
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // Suaviza la imagen al alejarse
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, T_W, T_H, 0, GL_RGB, GL_UNSIGNED_BYTE, px); // Pasa los pixeles
}

/*
 * Función: genTexturaIris
 * Propósito: Genera una textura circular de degradado verde en memoria GPU para el iris.
 * Utilidad: Crea un patron de color verde neon a oscuro para la mirada.
 */
void genTexturaIris(void) {
    GLubyte px[64][64][3];    // Matriz de pixeles de 64x64
    float cx = 31.5f, cy = 31.5f; // Centro del circulo

    for(int i = 0; i < 64; i++) { // Recorre alto
        for(int j = 0; j < 64; j++) { // Recorre ancho
            // Saca la distancia desde el centro del circulo
            float dist = sqrtf((i - cx)*(i - cx) + (j - cy)*(j - cy)) / 31.5f;
            if (dist > 1.0f) dist = 1.0f; // Limita al borde

            // Mezcla degradado de verde claro neón en el centro a verde oscuro afuera
            px[i][j][0] = (GLubyte)((1.0f - dist) * 120 + dist * 20);  // Canal Rojo
            px[i][j][1] = (GLubyte)((1.0f - dist) * 230 + dist * 80);  // Canal Verde
            px[i][j][2] = (GLubyte)((1.0f - dist) * 100 + dist * 30);  // Canal Azul
        }
    }

    // Sube la textura del iris a la GPU
    glGenTextures(1, &texIrisId);                                      // Crea el ID del iris
    glBindTexture(GL_TEXTURE_2D, texIrisId);                          // Activa la textura del iris
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);      // Ajuste de borde X
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);      // Ajuste de borde Y
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR); // Filtro suavizado
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR); // Filtro suavizado
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, 64, 64, 0, GL_RGB, GL_UNSIGNED_BYTE, px); // Sube pixeles
}

/*
 * Función: init
 * Propósito: Configura los valores y estados iniciales de OpenGL.
 * Utilidad: Prepara la pantalla, las luces, el sombreado suave y activa texturas.
 */
void init(void) {
    glClearColor(0.12f, 0.12f, 0.15f, 1.0f); // Define el color gris oscuro de fondo
    glEnable(GL_DEPTH_TEST);                 // Activa la prueba de profundidad
    glDepthFunc(GL_LESS);                    // Dibuja lo que esta enfrente de lo demas

    glShadeModel(GL_SMOOTH);                 // Sombreado de colores suave
    glEnable(GL_NORMALIZE);                  // Ajusta el tamano de las normales a 1

    glEnable(GL_LIGHTING);                   // Prende el motor de iluminacion
    glEnable(GL_LIGHT0);                     // Activa la fuente de luz 0

    // Envia los parametros de ambiente, difusa y especular a la luz 0
    glLightfv(GL_LIGHT0, GL_AMBIENT, lAmb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, lDif);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lSpe);

    genTextura();     // Carga la textura de la piel
    genTexturaIris(); // Carga la textura del iris
}

/*
 * Función: calcZ
 * Propósito: Determina la profundidad Z (relieve 3D) de cada punto de la cara.
 * Utilidad: Le da volumen tridimensional a la nariz, pomulos, frente y barbilla.
 */
float calcZ(int id) {

    switch(id) {

        // Frente, Cejas y Sienes
        case 0:  return  0.020f;  // Frente superior (suave salida)
        case 14: return  0.030f;  // Entrecejo (mas salido)
        case 1: case 2:   return -0.010f; // Frente a los lados
        case 61: case 62: return -0.020f; // Sienes altas
        case 3: case 4:   return -0.035f; // Sienes profundas a los lados

        // Cejas
        case 16: case 17: case 20: case 21: return  0.015f; // Centro de ceja atrapa luz
        case 18: case 23:                   return  0.005f; // Ceja parte media
        case 15: case 22:                   return -0.015f; // Extremos exteriores se meten

        // Nariz
        case 39: return 0.110f; // Punta de la nariz (la parte mas salida de la cara)
        case 38: return 0.095f; // Tabique nasal bajo
        case 37: return 0.075f; // Tabique nasal medio
        case 36: return 0.045f; // Raiz entre los ojos
        case 63: case 64: return 0.020f; // Lados de la nariz
        case 40: case 41: return 0.025f; // Aletas nasales

        // Pomulos y mejillas
        case 55: case 56: return -0.01f; // Pomulos superiores
        case 59: case 60: return 0.02f;  // Pomulos centrales salidos
        case 57: case 58: return -0.02f; // Mejillas abajo
        case 5: case 6:   return -0.07f; // Contornos hacia atras

        // Ojos y cuencas
        case 24: case 25: case 26: case 27: case 28: case 29: // Ojo derecho
        case 30: case 31: case 32: case 33: case 34: case 35: // Ojo izquierdo
            return 0.015f; // Ojos levantados sobre las cuencas

        // Boca y labios
        case 42: case 43: case 44:  return 0.020f; // Comisuras y surco
        case 45: case 46:           return 0.020f; // Labio superior sobresaliente
        case 47: case 49:           return 0.018f; // Labio inferior
        case 48:                    return 0.018f; // Centro de la boca
        case 50:                    return 0.018f; // Arriba de la barbilla

        // Menton y mandibula
        case 13: return 0.04f;          // Punta del menton
        case 54: return 0.03f;          // Centro de la barbilla
        case 52: case 53: case 51:          return 0.020f; // Lados de la barbilla
        case 11: case 12: return -0.03f; // Base inferior del menton
        case 7: case 8:   return -0.07f; // Lados de la mandibula
        case 9: case 10:  return -0.08f; // Esquinas traseras de la mandibula

        // Plano base por defecto
        default: return 0.0f;

    }

}

/*
 * Función: esPuntoClave
 * Propósito: Revisa si un punto pertenece a los rasgos principales de la cara.
 * Utilidad: Ayuda a controlar la malla facial.
 */
int esPuntoClave(int id) {
    switch(id) {
        case 0:case 1:case 2:case 3:case 4:case 7:case 8:case 9:case 10:
        case 15:case 16:case 17:case 18:case 20:case 21:case 22:case 23:
        case 24:case 25:case 26:case 27:case 28:case 29:case 30:case 31:
        case 32:case 33:case 34:case 35:case 38:case 40:case 41:case 45:
        case 46:case 47:case 48:case 49:case 51:case 52:case 53:case 13:
            return 1; // Si pertenece a rasgos clave
        default:
            return 0; // No es clave
    }
}

/*
 * Función: esAristaDestacada
 * Propósito: Verifica si una linea une puntos de ojos, labios o cejas.
 * Utilidad: Permite resaltar los bordes principales de la cara.
 */
int esAristaDestacada(int o, int d) {
    int a = (o < d) ? o : d; // Toma el ID menor
    int b = (o < d) ? d : o; // Toma el ID mayor
    if((a==15&&b==16)||(a==16&&b==17)||(a==15&&b==18)||(a==17&&b==18)) return 1; // Ceja izquierda
    if((a==20&&b==21)||(a==21&&b==22)||(a==20&&b==23)||(a==22&&b==23)) return 1; // Ceja derecha
    if((a==24&&b==25)||(a==25&&b==26)||(a==26&&b==27)||(a==27&&b==28)||(a==28&&b==29)||(a==24&&b==29)) return 1; // Ojo derecho
    if((a==30&&b==31)||(a==31&&b==32)||(a==32&&b==33)||(a==33&&b==34)||(a==34&&b==35)||(a==30&&b==35)) return 1; // Ojo izquierdo
    if((a==40&&b==63)||(a==41&&b==64)) return 1; // Paredes nariz
    if((a==39&&b==40)||(a==39&&b==41)) return 1; // Punta de la nariz
    if((a==45&&b==47)||(a==45&&b==48)||(a==46&&b==48)||(a==46&&b==49)) return 1; // Labio superior
    if((a==47&&b==52)||(a==51&&b==52)||(a==51&&b==53)||(a==49&&b==53)) return 1; // Labio inferior
    return 0; // No es destacada
}

/*
 * Función: setExpresion
 * Propósito: Modifica la posicion de los puntos para hacer expresiones de cara.
 * Utilidad: Cambia el gesto a neutro, feliz, enojado o triste.
 */
void setExpresion(int exp) {
    // Copia los puntos base originales
    for(int i = 0; i < N_PTS; i++) {
        vAct[i] = vBase[i];
    }
    
    // Mueve puntos segun el numero de expresion
    switch(exp) {
        case 1: // Expresion Feliz
            vAct[15].x += 0.0134f; vAct[15].y += 0.0377f; // Subir ceja izquierda
            vAct[16].x += 0.0268f; vAct[16].y += 0.0075f;
            vAct[17].x += 0.0067f; vAct[17].y -= 0.0050f;
            vAct[18].x += 0.0234f; vAct[18].y += 0.0025f;
            vAct[21].x -= 0.0402f; vAct[21].y += 0.0051f; // Subir ceja derecha
            vAct[22].x -= 0.0268f; vAct[22].y += 0.0276f;
            vAct[23].x -= 0.0268f;
            vAct[47].x += 0.0067f; vAct[47].y += 0.0251f; // Elevar comisuras boca
            vAct[48].y -= 0.0075f;
            vAct[49].x += 0.0067f; vAct[49].y += 0.0326f;
            vAct[50].y -= 0.0100f;
            vAct[52].x -= 0.0167f; vAct[52].y += 0.0126f;
            vAct[53].x += 0.0100f; vAct[53].y += 0.0151f;
            break;

        case 2: // Expresion Enojado
            vAct[15].x += 0.0569f; vAct[15].y += 0.0603f; // Bajar entrecejo
            vAct[16].x += 0.0905f; vAct[16].y -= 0.0051f;
            vAct[17].x += 0.0301f; vAct[17].y -= 0.0276f;
            vAct[18].x += 0.0603f;
            vAct[21].x -= 0.1139f; vAct[21].y -= 0.0100f;
            vAct[22].x -= 0.0838f; vAct[22].y += 0.0402f;
            vAct[23].x -= 0.0737f; vAct[23].y -= 0.0075f;
            vAct[27].y -= 0.0075f;
            vAct[45].x += 0.0033f; vAct[45].y -= 0.0050f; // Apretar labios
            vAct[46].x += 0.0268f; vAct[46].y += 0.0076f;
            vAct[47].x += 0.0101f; vAct[47].y -= 0.0051f;
            vAct[49].x += 0.0100f; vAct[49].y += 0.0050f;
            vAct[51].x -= 0.0034f; vAct[51].y += 0.0201f;
            vAct[52].x += 0.0067f; vAct[52].y += 0.0075f;
            vAct[53].x -= 0.0034f; vAct[53].y += 0.0075f;
            break;

        case 3: // Expresion Triste
            vAct[15].x += 0.0402f; vAct[15].y += 0.0352f; // Subir centro de las cejas
            vAct[16].x += 0.0704f; vAct[16].y -= 0.0026f;
            vAct[17].x += 0.0268f; vAct[17].y -= 0.0301f;
            vAct[18].x += 0.0603f;
            vAct[21].x -= 0.0603f;
            vAct[22].x -= 0.0369f; vAct[22].y += 0.0150f;
            vAct[23].x -= 0.0536f; vAct[23].y -= 0.0050f;
            vAct[27].y -= 0.0075f;
            vAct[45].x += 0.0033f; vAct[45].y += 0.0151f; // Bajar esquinas boca
            vAct[46].x += 0.0067f; vAct[46].y += 0.0176f;
            vAct[47].x -= 0.0100f; vAct[47].y -= 0.0201f;
            vAct[49].x += 0.0100f; vAct[49].y -= 0.0277f;
            vAct[51].x -= 0.0034f; vAct[51].y += 0.0201f;
            break;

        default:
            break; // Neutro
    }

    // Vuelve a calcular Z para los puntos modificados
    for(int i = 0; i < N_PTS; i++) {
        vAct[i].z = calcZ(vAct[i].id);
    }
}

/*
 * Función: imprimirPuntos
 * Propósito: Muestra en la consola la lista formateada de los puntos base.
 * Utilidad: Permite revisar si todos los puntos se leyeron bien del texto.
 */
void imprimirPuntos(void) {
    printf("\nLISTA DE VERTICES\n"); // Encabezado
    printf("ID   Nombre                   X         Y         Z\n");
    for(int i = 0; i < N_PTS; i++) {
        // Imprime id, nombre y coordenadas X, Y, Z
        printf("[%02d] %-24s %9.4f %9.4f %9.4f\n", vBase[i].id, vBase[i].tag, vBase[i].x, vBase[i].y, vBase[i].z);
    }
    printf("\n");
}

/*
 * Función: cargarArchivo
 * Propósito: Abre y lee el archivo 'vertices.txt' con los 65 puntos iniciales.
 * Utilidad: Carga la lista de puntos asignando coordenadas X, Y, Z y textura UV.
 */
int cargarArchivo(const char* ruta) {
    FILE* f = fopen(ruta, "r"); // Abre archivo en lectura
    if(!f) return 0;            // Falla al abrir archivo

    for(int i = 0; i < N_PTS; i++) {
        // Lee id, tag, X e Y de cada vertice
        if(fscanf(f, "%d %s %f %f", &vAct[i].id, vAct[i].tag, &vAct[i].x, &vAct[i].y) != 4) {
            fclose(f); // Cierra si hay error
            return 0;
        }

        // Ajuste de altura en el tabique nasal
        if (vAct[i].id == 38) {
            vAct[i].y += 0.05f; 
        }

        vAct[i].z = calcZ(vAct[i].id); // Genera la profundidad Z
        
        // Mapea las coordenadas a formato UV (de 0.0 a 1.0)
        vAct[i].u = (vAct[i].x + 1.0f) / 2.0f;
        vAct[i].v = (vAct[i].y + 1.0f) / 2.0f;

        vBase[i] = vAct[i]; // Guarda la referencia original
    }
    fclose(f); // Cierra archivo
    return 1;   // Exito al cargar
}

/*
 * Función: calcNormalVert
 * Propósito: Obtiene la normal promedio de un vertice uniendo las de sus triangulos vecinos.
 * Utilidad: Aplica un sombreado suave de Gouraud a la piel de la cara.
 */
void calcNormalVert(int v_id, float *nOut) {
    nOut[0] = 0.0f; nOut[1] = 0.0f; nOut[2] = 0.0f; // Limpia acumulación

    // Puntos centrales: fija normal viendo directo al frente (+Z)
    if (v_id == 25 || v_id == 26 || v_id == 31 || v_id == 32 ||
        v_id == 36 || v_id == 37 || v_id == 38 || v_id == 39) {
        nOut[2] = 1.0f;
        return;
    }

    // Busca triangulos que comparten este punto y suma sus normales
    for (int i = 0; i < totalTrPiel; i++) {
        int a = trPiel[i][0], b = trPiel[i][1], c = trPiel[i][2];
        if (a == v_id || b == v_id || c == v_id) { // Si toca este vertice
            float nTri[3];
            calcNormalTri(vAct[a], vAct[b], vAct[c], nTri); // Saca normal de la cara
            if (nTri[2] < 0.0f) { nTri[0] = -nTri[0]; nTri[1] = -nTri[1]; nTri[2] = -nTri[2]; } // Invierte si apunta atras
            nOut[0] += nTri[0]; nOut[1] += nTri[1]; nOut[2] += nTri[2]; // Suma
        }
    }

    // Saca longitud y normaliza a 1.0
    float mag = sqrtf(nOut[0]*nOut[0] + nOut[1]*nOut[1] + nOut[2]*nOut[2]);
    if (mag > 1e-5f) {
        nOut[0] /= mag; nOut[1] /= mag; nOut[2] /= mag;
    } else {
        nOut[2] = 1.0f; // Caso por defecto
    }
}

/*
 * Función: dibujarCirculoOjo
 * Propósito: Dibuja las pupilas negras circulares.
 * Utilidad: Renderiza circulos rellenos en los ojos.
 */
void dibujarCirculoOjo(float cx, float cy, float cz, float radio, const GLfloat *amb, const GLfloat *dif, const GLfloat *spe, const GLfloat *shi, float offsetZ) {
    // Configura los materiales de color y brillo
    glMaterialfv(GL_FRONT, GL_AMBIENT, amb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, dif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, spe);
    glMaterialfv(GL_FRONT, GL_SHININESS, shi);

    // Dibuja en abanico de triangulos
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal viendo al frente
    glVertex3f(cx, cy, cz + offsetZ); // Centro
    for (int i = 0; i <= 30; i++) {
        float angle = 2.0f * 3.1415926f * (float)i / 30.0f; // Angulo del paso
        glVertex3f(cx + radio * cosf(angle), cy + radio * sinf(angle), cz + offsetZ); // Punto borde
    }
    glEnd();
}

/*
 * Función: dibujarDelineadoCatEye
 * Propósito: Dibuja los trazos de delineado negro y verde de los ojos.
 * Utilidad: Agrega el estilo cat-eye superior y la linea inferior verde.
 */
void dibujarDelineadoCatEye(void) {
    // ==========================================
    // 1. DELINEADO NEGRO (Párpado Superior y Mitad Exterior Inferior)
    // ==========================================
    glMaterialfv(GL_FRONT, GL_AMBIENT, mDelineadoAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mDelineadoDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mDelineadoSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mDelineadoShi);

    // Ojo Derecho: Parpado superior
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[24].x - 0.018f, vAct[24].y - 0.005f, vAct[24].z + 0.003f);
    glVertex3f(vAct[24].x,         vAct[24].y + 0.015f,  vAct[24].z + 0.003f);
    glVertex3f(vAct[25].x,         vAct[25].y,          vAct[25].z + 0.003f);
    glVertex3f(vAct[25].x,         vAct[25].y + 0.018f,  vAct[25].z + 0.003f);
    glVertex3f(vAct[26].x,         vAct[26].y,          vAct[26].z + 0.003f);
    glVertex3f(vAct[26].x,         vAct[26].y + 0.015f,  vAct[26].z + 0.003f);
    glVertex3f(vAct[27].x,         vAct[27].y,          vAct[27].z + 0.003f);
    glVertex3f(vAct[27].x,         vAct[27].y + 0.008f,  vAct[27].z + 0.003f);
    glEnd();

    // Ojo Derecho: Linea inferior exterior
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[24].x - 0.012f, vAct[24].y - 0.003f, vAct[24].z + 0.003f);
    glVertex3f(vAct[24].x,         vAct[24].y - 0.010f,  vAct[24].z + 0.003f);
    glVertex3f(vAct[29].x,         vAct[29].y,          vAct[29].z + 0.003f);
    glVertex3f(vAct[29].x,         vAct[29].y - 0.012f,  vAct[29].z + 0.003f);
    glEnd();

    // Ojo Izquierdo: Parpado superior
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[30].x,         vAct[30].y,          vAct[30].z + 0.003f);
    glVertex3f(vAct[30].x,         vAct[30].y + 0.008f,  vAct[30].z + 0.003f);
    glVertex3f(vAct[31].x,         vAct[31].y,          vAct[31].z + 0.003f);
    glVertex3f(vAct[31].x,         vAct[31].y + 0.015f,  vAct[31].z + 0.003f);
    glVertex3f(vAct[32].x,         vAct[32].y,          vAct[32].z + 0.003f);
    glVertex3f(vAct[32].x,         vAct[32].y + 0.018f,  vAct[32].z + 0.003f);
    glVertex3f(vAct[33].x + 0.018f, vAct[33].y - 0.005f, vAct[33].z + 0.003f);
    glVertex3f(vAct[33].x,         vAct[33].y + 0.015f,  vAct[33].z + 0.003f);
    glEnd();

    // Ojo Izquierdo: Linea inferior exterior
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[33].x + 0.012f, vAct[33].y - 0.003f, vAct[33].z + 0.003f);
    glVertex3f(vAct[33].x,         vAct[33].y - 0.010f,  vAct[33].z + 0.003f);
    glVertex3f(vAct[34].x,         vAct[34].y,          vAct[34].z + 0.003f);
    glVertex3f(vAct[34].x,         vAct[34].y - 0.012f,  vAct[34].z + 0.003f);
    glEnd();

    // ==========================================
    // 2. DELINEADO VERDE INFERIOR (Mitad Interior)
    // ==========================================
    glMaterialfv(GL_FRONT, GL_AMBIENT, mDelineadoVerdeAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mDelineadoVerdeDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mDelineadoVerdeSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mDelineadoVerdeShi);

    // Ojo Derecho: Linea verde inferior interior
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[29].x, vAct[29].y,          vAct[29].z + 0.004f);
    glVertex3f(vAct[29].x, vAct[29].y - 0.012f,  vAct[29].z + 0.004f);
    glVertex3f(vAct[28].x, vAct[28].y,          vAct[28].z + 0.004f);
    glVertex3f(vAct[28].x, vAct[28].y - 0.012f,  vAct[28].z + 0.004f);
    glVertex3f(vAct[27].x, vAct[27].y,          vAct[27].z + 0.004f);
    glVertex3f(vAct[27].x, vAct[27].y - 0.008f,  vAct[27].z + 0.004f);
    glEnd();

    // Ojo Izquierdo: Linea verde inferior interior
    glBegin(GL_TRIANGLE_STRIP);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(vAct[34].x, vAct[34].y,          vAct[34].z + 0.004f);
    glVertex3f(vAct[34].x, vAct[34].y - 0.012f,  vAct[34].z + 0.004f);
    glVertex3f(vAct[35].x, vAct[35].y,          vAct[35].z + 0.004f);
    glVertex3f(vAct[35].x, vAct[35].y - 0.012f,  vAct[35].z + 0.004f);
    glVertex3f(vAct[30].x, vAct[30].y,          vAct[30].z + 0.004f);
    glVertex3f(vAct[30].x, vAct[30].y - 0.008f,  vAct[30].z + 0.004f);
    glEnd();
}

/*
 * Función: dibujarSombraOjos
 * Propósito: Renderiza la sombra turquesa en el ojo derecho y la sombra gris en el ojo izquierdo.
 * Utilidad: Aplica las sombras de parpados estilizadas.
 */
void dibujarSombraOjos(void) {
    // 1. OJO DERECHO: Sombra Turquesa "Sombrerero Loco"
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

    // 2. OJO IZQUIERDO: Sombra Gris Oscura "Cruella"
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
 * Función: dibujarIrisTexturizado
 * Propósito: Renderiza la textura de degradado verde sobre el iris del ojo.
 * Utilidad: Aplica la imagen de iris verde en forma circular.
 */
void dibujarIrisTexturizado(float cx, float cy, float cz, float radio, float offsetZ) {
    glEnable(GL_TEXTURE_2D);                             // Activa texturas
    glBindTexture(GL_TEXTURE_2D, texIrisId);             // Selecciona textura del iris
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_REPLACE); // Color puro sin sombra

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, 1.0f); // Normal al frente
    glTexCoord2f(0.5f, 0.5f);     // Centro UV
    glVertex3f(cx, cy, cz + offsetZ); // Centro 3D

    for (int i = 0; i <= 30; i++) {
        float angle = 2.0f * 3.1415926f * (float)i / 30.0f; // Angulo del circulo
        float u = 0.5f + 0.5f * cosf(angle);               // Coordenada U
        float v = 0.5f + 0.5f * sinf(angle);               // Coordenada V
        glTexCoord2f(u, v);
        glVertex3f(cx + radio * cosf(angle), cy + radio * sinf(angle), cz + offsetZ); // Punto borde
    }
    glEnd();
    glDisable(GL_TEXTURE_2D); // Apaga texturas
}

/*
 * Función: dibujarLunar
 * Propósito: Dibuja las dos figuras decorativas (corazon y diamante) en el pomulo derecho.
 * Utilidad: Renderiza los lunares animados que cambian de color continuamente.
 */
void dibujarLunar(void) {
    // Saca colores animados RGB con funciones senoidales desfasadas
    float colR = 0.5f + 0.5f * sinf(tiempoLunar);
    float colG = 0.5f + 0.5f * sinf(tiempoLunar + 2.0f);
    float colB = 0.5f + 0.5f * sinf(tiempoLunar + 4.0f);

    // Asigna el nuevo color animado con brillo alto
    GLfloat mLunarDinamicoAmb[] = { colR * 0.4f, colG * 0.4f, colB * 0.4f, 1.0f };
    GLfloat mLunarDinamicoDif[] = { colR, colG, colB, 1.0f };
    GLfloat mLunarDinamicoSpe[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat mLunarDinamicoShi[] = { 128.0f };

    glMaterialfv(GL_FRONT, GL_AMBIENT, mLunarDinamicoAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mLunarDinamicoDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mLunarDinamicoSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mLunarDinamicoShi);

    // --- 1. CORAZÓN ---
    float lX1 = vAct[24].x - 0.048f; // Posicion X
    float lY1 = vAct[24].y - 0.045f; // Posicion Y
    float lZ1 = vAct[24].z + 0.005f; // Posicion Z
    float r1 = 0.030f;               // Tamano corazon

    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(lX1, lY1 - 0.008f, lZ1); // Centro
    for (int i = 0; i <= 30; i++) {
        float t = 2.0f * 3.1415926f * (float)i / 30.0f; // Angulo del paso
        float dx = 16.0f * powf(sinf(t), 3.0f); // Formula X corazon
        float dy = 13.0f * cosf(t) - 5.0f * cosf(2.0f*t) - 2.0f * cosf(3.0f*t) - cosf(4.0f*t); // Formula Y corazon
        glVertex3f(lX1 + dx * 0.0006f * r1 / 0.010f, lY1 + dy * 0.0006f * r1 / 0.010f, lZ1);
    }
    glEnd();

    // --- 2. DIAMANTE ---
    float lX2 = vAct[24].x - 0.030f; // Posicion X
    float lY2 = vAct[24].y - 0.095f; // Posicion Y
    float lZ2 = vAct[24].z + 0.005f; // Posicion Z
    float r2 = 0.024f;               // Tamano diamante

    glBegin(GL_TRIANGLES);
    glNormal3f(0.0f, 0.0f, 1.0f);
    // Triangulo superior
    glVertex3f(lX2, lY2 + r2, lZ2);
    glVertex3f(lX2 - r2*0.75f, lY2, lZ2);
    glVertex3f(lX2 + r2*0.75f, lY2, lZ2);
    // Triangulo inferior
    glVertex3f(lX2, lY2 - r2, lZ2);
    glVertex3f(lX2 - r2*0.75f, lY2, lZ2);
    glVertex3f(lX2 + r2*0.75f, lY2, lZ2);
    glEnd();
}

/*
 * Función: display
 * Propósito: Renderiza la escena 3D completa paso a paso en cada fotograma.
 * Utilidad: Dibuja la piel, ojos, cejas, labios, sombras, iris y lunares.
 */
void display(void) {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Limpia pantalla y profundidad
    
    // Recalcula dimensiones de la ventana
    int w = glutGet(GLUT_WINDOW_WIDTH);
    int h = glutGet(GLUT_WINDOW_HEIGHT);
    reshape(w, h);

    glMatrixMode(GL_MODELVIEW); // Cambia a matriz de modelo
    glLoadIdentity();           // Limpia transformaciones

    // Posiciona la camara a distancia zm
    gluLookAt(0.0, 0.0, zm, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    // Aplica transformaciones del usuario
    glTranslatef(tx, ty, 0.0f);      // Mueve la cara en X e Y
    glRotatef(rx, 1.0f, 0.0f, 0.0f);  // Rota en X
    glRotatef(ry, 0.0f, 1.0f, 0.0f);  // Rota en Y
    glScalef(sx, sy, sz);            // Escala la cara en X, Y, Z

    glLightfv(GL_LIGHT0, GL_POSITION, lPos); // Posiciona la luz 0

    // Modo solido o alambrico
    if (mVer) {
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL); // Solido
    } else {
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE); // Alambrico
    }

    float n[3]; // Vector normal temporal

    // RENDERIZADO: PIEL CON TEXTURA
    glMaterialfv(GL_FRONT, GL_AMBIENT, mPielAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mPielDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mPielSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mPielShi);

    glEnable(GL_TEXTURE_2D);                             // Activa texturas 2D
    glBindTexture(GL_TEXTURE_2D, texId);                 // Selecciona textura de piel
    glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE); // Combina luz con textura

    glBegin(GL_TRIANGLES);
    for (int i = 0; i < totalTrPiel; i++) {
        int a = trPiel[i][0], b = trPiel[i][1], c = trPiel[i][2];
        float n0[3], n1[3], n2[3];

        calcNormalVert(a, n0); calcNormalVert(b, n1); calcNormalVert(c, n2); // Saca normales suaves

        glNormal3f(n0[0], n0[1], n0[2]);
        glTexCoord2f(vAct[a].u, vAct[a].v);
        glVertex3f(vAct[a].x, vAct[a].y, vAct[a].z);

        glNormal3f(n1[0], n1[1], n1[2]);
        glTexCoord2f(vAct[b].u, vAct[b].v);
        glVertex3f(vAct[b].x, vAct[b].y, vAct[b].z);

        glNormal3f(n2[0], n2[1], n2[2]);
        glTexCoord2f(vAct[c].u, vAct[c].v);
        glVertex3f(vAct[c].x, vAct[c].y, vAct[c].z);
    }
    glEnd();
    glDisable(GL_TEXTURE_2D); // Apaga texturas para el resto

    // RENDERIZADO: OJOS (BASE BLANCA)
    glMaterialfv(GL_FRONT, GL_AMBIENT, mOjosAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mOjosDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mOjosSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mOjosShi);

    glBegin(GL_TRIANGLES);
    for (int i = 0; i < totalTrOjos; i++) {
        int a = trOjos[i][0], b = trOjos[i][1], c = trOjos[i][2];
        calcNormalTri(vAct[a], vAct[b], vAct[c], n);
        if (n[2] < 0.0f) { n[0] = -n[0]; n[1] = -n[1]; n[2] = -n[2]; } // Invierte si apunta atras
        glNormal3f(n[0], n[1], n[2]);

        glVertex3f(vAct[a].x, vAct[a].y, vAct[a].z);
        glVertex3f(vAct[b].x, vAct[b].y, vAct[b].z);
        glVertex3f(vAct[c].x, vAct[c].y, vAct[c].z);
    }
    glEnd();

    // RENDERIZADO: SOMBRA DE OJOS
    dibujarSombraOjos();

    // RENDERIZADO: LUNAR CARACTERÍSTICO
    dibujarLunar();

    // RENDERIZADO: IRIS TEXTURIZADO Y PUPILA NEGRA
    float cDerX = (vAct[24].x + vAct[25].x + vAct[26].x + vAct[27].x + vAct[28].x + vAct[29].x) / 6.0f; // Centro X ojo der
    float cDerY = (vAct[24].y + vAct[25].y + vAct[26].y + vAct[27].y + vAct[28].y + vAct[29].y) / 6.0f; // Centro Y ojo der
    float cDerZ = (vAct[24].z + vAct[25].z + vAct[26].z + vAct[27].z + vAct[28].z + vAct[29].z) / 6.0f; // Centro Z ojo der

    float cIzqX = (vAct[30].x + vAct[31].x + vAct[32].x + vAct[33].x + vAct[34].x + vAct[35].x) / 6.0f; // Centro X ojo izq
    float cIzqY = (vAct[30].y + vAct[31].y + vAct[32].y + vAct[33].y + vAct[34].y + vAct[35].y) / 6.0f; // Centro Y ojo izq
    float cIzqZ = (vAct[30].z + vAct[31].z + vAct[32].z + vAct[33].z + vAct[34].z + vAct[35].z) / 6.0f; // Centro Z ojo izq

    // Iris con textura procedural de degradado
    dibujarIrisTexturizado(cDerX, cDerY, cDerZ, 0.045f, 0.003f); // Ojo derecho
    dibujarIrisTexturizado(cIzqX, cIzqY, cIzqZ, 0.045f, 0.003f); // Ojo izquierdo

    // Pupila negra
    dibujarCirculoOjo(cDerX, cDerY, cDerZ, 0.022f, mPupilaAmb, mPupilaDif, mPupilaSpe, mPupilaShi, 0.005f); // Ojo derecho
    dibujarCirculoOjo(cIzqX, cIzqY, cIzqZ, 0.022f, mPupilaAmb, mPupilaDif, mPupilaSpe, mPupilaShi, 0.005f); // Ojo izquierdo

    // RENDERIZADO: DELINEADO CAT-EYE
    dibujarDelineadoCatEye();

    // RENDERIZADO: LABIOS (EFECTO GLOSS / BRILLO INTENSO)
    glDisable(GL_TEXTURE_2D); // Apaga texturas para los labios

    glMaterialfv(GL_FRONT, GL_AMBIENT, mLipsAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mLipsDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mLipsSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mLipsShi);

    glBegin(GL_TRIANGLES);
    for (int i = 0; i < totalTrLips; i++) {
        int a = trLips[i][0], b = trLips[i][1], c = trLips[i][2];
        
        float nTri[3];
        calcNormalTri(vAct[a], vAct[b], vAct[c], nTri); // Saca normal del triangulo
        if (nTri[2] < 0.0f) { nTri[0] = -nTri[0]; nTri[1] = -nTri[1]; nTri[2] = -nTri[2]; }
        
        glNormal3f(nTri[0], nTri[1], nTri[2]);

        glVertex3f(vAct[a].x, vAct[a].y, vAct[a].z);
        glVertex3f(vAct[b].x, vAct[b].y, vAct[b].z);
        glVertex3f(vAct[c].x, vAct[c].y, vAct[c].z);
    }
    glEnd();

    // RENDERIZADO: CEJAS
    glMaterialfv(GL_FRONT, GL_AMBIENT, mCejasAmb);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mCejasDif);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mCejasSpe);
    glMaterialfv(GL_FRONT, GL_SHININESS, mCejasShi);

    glBegin(GL_TRIANGLES);
    for (int i = 0; i < totalTrCejas; i++) {
        int a = trCejas[i][0], b = trCejas[i][1], c = trCejas[i][2];
        calcNormalTri(vAct[a], vAct[b], vAct[c], n);
        if (n[2] < 0.0f) { n[0] = -n[0]; n[1] = -n[1]; n[2] = -n[2]; }
        glNormal3f(n[0], n[1], n[2]);

        glVertex3f(vAct[a].x, vAct[a].y, vAct[a].z);
        glVertex3f(vAct[b].x, vAct[b].y, vAct[b].z);
        glVertex3f(vAct[c].x, vAct[c].y, vAct[c].z);
    }
    glEnd();

    // Restaura siempre a renderizado solido por defecto
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    glutSwapBuffers(); // Cambia los dos buffers de pantalla
}

/*
 * Función: keySpecial
 * Propósito: Maneja las entradas del teclado mediante flechas de direccion.
 * Utilidad: Rota la cabeza en los ejes X e Y al presionar las flechas.
 */
void keySpecial(int key, int x, int y) {
    switch(key) {
        case GLUT_KEY_RIGHT: ry += 5.0f; break; // Rota derecha en Y
        case GLUT_KEY_LEFT:  ry -= 5.0f; break; // Rota izquierda en Y
        case GLUT_KEY_UP:    rx += 5.0f; break; // Rota arriba en X
        case GLUT_KEY_DOWN:  rx -= 5.0f; break; // Rota abajo en X
    }
    glutPostRedisplay(); // Redibuja la escena
}

/*
 * Función: keyAlpha
 * Propósito: Administra las teclas normales (letras y numeros).
 * Utilidad: Mueve, gira, escala, cambia expresiones y camaras o reinicia la figura.
 */
void keyAlpha(unsigned char key, int x, int y) {
    switch(key) {

        // --- TRASLACIÓN ---
        case 'a': case 'A': ty += 0.05f; printf("Traslacion Y: %.2f\n", ty); break; // Sube la cara
        case 'b': case 'B': ty -= 0.05f; printf("Traslacion Y: %.2f\n", ty); break; // Baja la cara
        case 'l': case 'L': tx -= 0.05f; printf("Traslacion X: %.2f\n", tx); break; // Izquierda
        case 'r': case 'R': tx += 0.05f; printf("Traslacion X: %.2f\n", tx); break; // Derecha
        
        // --- ROTACIÓN CON TECLAS (I, K, J, S) ---
        case 'i': case 'I': rx -= 5.0f; printf("Rotacion X: %.2f\n", rx); break; // Rotar arriba
        case 'k': case 'K': rx += 5.0f; printf("Rotacion X: %.2f\n", rx); break; // Rotar abajo
        case 'j': case 'J': ry -= 5.0f; printf("Rotacion Y: %.2f\n", ry); break; // Rotar izquierda
        case 's': case 'S': ry += 5.0f; printf("Rotacion Y: %.2f\n", ry); break; // Rotar derecha

        // --- ESCALADO ---
        case '+': sx += 0.05f; sy += 0.05f; sz += 0.05f; printf("Escala: %.2f\n", sx); break; // Agrandar
        case '-': 
            sx -= 0.05f; sy -= 0.05f; sz -= 0.05f; // Reducir
            if (sx < 0.1f) { sx = 0.1f; sy = 0.1f; sz = 0.1f; } // Limite minimo
            printf("Escala: %.2f\n", sx);
            break;

        // --- RESET TOTAL ---
        case 'n': case 'N':
            tx = 0.0f; ty = 0.0f;             // Reinicia traslacion
            rx = 0.0f; ry = 0.0f;             // Reinicia rotacion
            sx = 1.0f; sy = 1.0f; sz = 1.0f;  // Reinicia escala
            zm = 2.3f;                        // Reinicia zoom
            setExpresion(0);                  // Vuelve a cara neutra
            printf("Modelo restablecido a su estado inicial.\n");
            break;

        // Expresiones faciales
        case '1': setExpresion(0); break; // Neutro
        case '2': setExpresion(1); break; // Feliz
        case '3': setExpresion(2); break; // Enojado
        case '4': setExpresion(3); break; // Triste

        // Seleccion de Camara / Proyeccion
        case 'c': case 'C': // Cambia progresivamente entre 1, 2 y 3
            currentProjection++;
            if (currentProjection > 3) currentProjection = 1;
            break;
        case 'p': case 'P': currentProjection = 1; break; // Perspective
        case 'o': case 'O': currentProjection = 2; break; // Ortho
        case 'f': case 'F': currentProjection = 3; break; // Frustum

        // Malla (Alternar Solido / Alambrico) y Salida
        case 'm': case 'M': 
            mVer = !mVer; // Alterna bandera de renderizado
            if(mVer) printf("Modo renderizado: SOLIDO (GL_FILL)\n");
            else printf("Modo renderizado: ALAMBRICO (GL_LINE)\n");
            break;
        case 27: case 'q': case 'Q': exit(0); break; // Salir del programa
    }
    glutPostRedisplay(); // Redibuja pantalla
}

/*
 * Función: mouseClick
 * Propósito: Detecta los clicks del mouse y la rueda de desplazamiento.
 * Utilidad: Permite agarrar la vista y hacer zoom.
 */
void mouseClick(int btn, int st, int x, int y) {
    if(btn == GLUT_LEFT_BUTTON) { // Click izquierdo
        if(st == GLUT_DOWN) {
            mDown = 1; mx = x; my = y; // Guarda inicio de arrastre
        } else {
            mDown = 0; // Suelta el click
        }
    } else if(btn == 3) { // Rueda arriba
        zm -= 0.1f; // Acerca la camara
        if(zm < 0.8f) zm = 0.8f; // Limite cercano
        glutPostRedisplay();
    } else if(btn == 4) { // Rueda abajo
        zm += 0.1f; // Aleja la camara
        if(zm > 5.0f) zm = 5.0f; // Limite lejano
        glutPostRedisplay();
    }
}

/*
 * Función: mouseMove
 * Propósito: Procesa el movimiento del mouse mientras se da click presionado.
 * Utilidad: Rota la cara 3D suavemente segun el arrastre del puntero.
 */
void mouseMove(int x, int y) {
    if(mDown) {
        ry += (float)(x - mx) * 0.45f; // Suma rotacion Y
        rx += (float)(y - my) * 0.45f; // Suma rotacion X
        mx = x; my = y;               // Actualiza ultima posicion
        glutPostRedisplay();
    }
}

/*
 * Función: reshape
 * Propósito: Ajusta la proyeccion de la camara al redimensionar la ventana.
 * Utilidad: Evita que la cara se estire o distorsione al cambiar el tamano del marco.
 */
void reshape(int w, int h) {
    if (h == 0) h = 1;      // Evita division entre cero
    glViewport(0, 0, w, h); // Ajusta la vista al tamano de pantalla
    glMatrixMode(GL_PROJECTION); // Cambia a matriz de proyeccion
    glLoadIdentity();       // Restablece matriz
    
    float aspect = (float)w / (float)h; // Saca relacion de aspecto

    if (currentProjection == 1) {
        // Perspective: Vista estandar 3D
        gluPerspective(45.0, aspect, 1.0, 20.0);
    } 
    else if (currentProjection == 2) {
        // Ortho: Vista plana sin deformacion por distancia
        glOrtho(-1.2 * aspect, 1.2 * aspect, -1.2, 1.2, 1.0, 20.0);
    } 
    else if (currentProjection == 3) {
        // Frustum: Vista piramidal de perspectiva abierta
        glFrustum(-1.0 * aspect, 1.0 * aspect, -1.0, 1.0, 1.5, 20.0);
    }

    glMatrixMode(GL_MODELVIEW); // Regresa a matriz de modelo
}

/*
 * Función: timer
 * Propósito: Avanza la variable de tiempo y manda a actualizar la escena.
 * Utilidad: Mantiene la animacion de cambio de color en los lunares a ~60 FPS.
 */
void timer(int value) {
    tiempoLunar += 0.05f;         // Avanza el contador de tiempo
    glutPostRedisplay();          // Manda a redibujar la pantalla
    glutTimerFunc(16, timer, 0);  // Se vuelve a llamar cada 16ms
}

/*
 * Función: main
 * Propósito: Punto de entrada principal del programa en C.
 * Utilidad: Inicializa GLUT, carga datos, registra llamadas e inicia el bucle principal.
 */
int main(int argc, char** argv) {
    // Carga la lista de vertices desde el texto
    if(!cargarArchivo("vertices.txt")) {
        printf("Error: No se pudo cargar el archivo 'vertices.txt'.\n");
        return 1; // Cancela si falla la carga
    }

    imprimirPuntos(); // Imprime puntos en consola

    // Inicializa la ventana de GLUT
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH); // Buffer doble, RGB y profundidad
    glutInitWindowSize(800, 850);                             // Tamano de la ventana
    glutCreateWindow("Modelo Facial 3D");                     // Titulo de la ventana

    init(); // Configura luces, materiales y texturas

    // Registro de funciones Callback de eventos
    glutReshapeFunc(reshape);   // Redimensionar ventana
    glutDisplayFunc(display);   // Dibujado principal
    glutSpecialFunc(keySpecial); // Flechas teclado
    glutKeyboardFunc(keyAlpha); // Teclas normales
    glutMouseFunc(mouseClick);  // Clicks mouse
    glutMotionFunc(mouseMove);  // Movimiento mouse

    // Imprime menu de controles en la consola
    printf(" .--------------------------------------------------------------------------.\n");
    printf(" |  [ CONTROL DEL ROSTRO]                                                   |\n");
    printf(" |  >> MOVER     :  [A] Arriba    [B] Abajo      [L] Izquierda   [R] Derecha|\n");
    printf(" |  >> ESCALA    :  [+] Agrandar  [-] Reducir    [N] Reset Total            |\n");
    printf(" |                                                                          |\n");
    printf(" |  [ ROTACION]                                                             |\n");
    printf(" |  >> MOVER     :  [I] Arriba    [K] Abajo      [J] Izquierda   [S] Derecha|\n");
    printf(" |                                                                          |\n");
    printf(" |  [ CONFIGURACION FACIAL ]                                                |\n");
    printf(" |  >> BASE      :  [1] Neutro                                              |\n");
    printf(" |  >> EMOCION   :  [2] Feliz  [3] Enojado  [4] Triste                      |\n");
    printf(" |                                                                          |\n");
    printf(" |  [ CAMARA Y RENDER ]                                                     |\n");
    printf(" |  >> PROYECCION:  [C] Cambiar Proyeccion Progresiva (1 -> 2 -> 3)         |\n");
    printf(" |                  [P] Perspectiva     [O] Ortogonal    [F] Frustum        |\n");
    printf(" |  >> MALLA     :  [M] Alternar Solido / Alambrico                         |\n");
    printf(" |  >> ESCAPE    :  [Q / ESC] Salir                                         |\n");
    printf(" '--------------------------------------------------------------------------'\n");

    glutTimerFunc(0, timer, 0); // Inicia el reloj de animacion
    glutMainLoop();              // Bucle infinito de GLUT
    return 0;
}