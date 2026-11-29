/*
 * ============================================================================
 * ARCHIVO: villano.h
 * PROYECTO: Sombras en la Pasarela de Medianoche
 * DESCRIPCIÓN GENERAL:
    Archivo de cabecera (Header) que declara las estructuras de datos,
    constantes y prototipos de funciones para controlar al antagonista
    principal ("La Sombrera De Vil"), integrando el modelo facial 3D de la
    Fase 3 (65 vértices, normales suaves, texturas y morphing de expresiones).
 
 * TEMAS DE GRAFICACIÓN APLICADOS:
    - Estructuras de datos para mallas 3D (Vértices con coordenadas UV).
    - Grafo de conectividad facial (aristas y triángulos indexados).
    - Máquina de estados de animación (interpolación / morphing continuo).
 * ============================================================================
 */

#ifndef VILLANO_H   // Directiva de preprocesador: evita incluir este archivo dos veces
#define VILLANO_H   // Define la etiqueta única de este archivo de cabecera

#include <GL/glut.h> // Incluye las funciones gráficas de OpenGL, GLU y GLUT

// 1. CONSTANTES DEL MODELO FACIAL (FASE 3) Y DEL BOSS

#define N_PTS 65     // Número total de vértices de la malla facial (vertices.txt)
#define T_W 64       // Ancho en píxeles de las texturas procedurales (piel e iris)
#define T_H 64       // Alto en píxeles de las texturas procedurales (piel e iris)

// Identificadores numéricos de las 4 expresiones faciales
#define EXP_NEUTRO  0 // Expresión 0: Neutral
#define EXP_FELIZ   1 // Expresión 1: Feliz
#define EXP_ENOJADO 2 // Expresión 2: Enojado
#define EXP_TRISTE  3 // Expresión 3: Triste


// 2. ESTRUCTURAS DE DATOS

/*
 * Estructura: Vtx (Vértice 3D Texturizado)
 * Propósito: Almacena cada uno de los 65 nodos del grafo facial con su
            posición espacial (X, Y, Z) y su mapeo de textura (U, V).
 */
typedef struct {
    int id;          // Número identificador único del vértice (0 al 64)
    char tag[32];    // Etiqueta anatómica leída del archivo (ej. "PuntaNariz")
    float x, y, z;   // Coordenadas tridimensionales en el espacio local del rostro
    float u, v;      // Coordenadas normalizadas de textura [0.0f a 1.0f]
} Vtx;

/*
 * Estructura: VillanoBoss
 * Propósito: Controla el estado lógico, posición en el laberinto, vida,
             modo de renderizado y animación facial de La Sombrera De Vil.
 */
typedef struct {
    float x, y, z;           // Posición actual del villano dentro del laberinto 3D
    float rotY;              // Ángulo de rotación en el eje Y (hacia dónde mira)
    float escala;            // Factor de escala general del personaje en la escena
    int vida;                // Puntos de vida actuales del jefe 
    int vidaMax;             // Puntos de vida máximos para calcular su barra HUD
    int expresionObjetivo;   // Expresión hacia la cual está deformándose el rostro (0 a 3)
    float velocidadMorph;    // Rapidez con la que cambia de una expresión a otra
    int modoSolido;          // 1 = Renderizado sólido (GL_FILL), 0 = Malla alámbrica (GL_LINE)
    int nodoPatrullaActual;  // Índice del nodo actual en el grafo de patrulla del laberinto
} VillanoBoss;

// Variable global externa para que main.c pueda consultar la vida o posición del villano
extern VillanoBoss boss;


// 3. PROTOTIPOS DE FUNCIONES PÚBLICAS DEL MÓDULO

/*
 * Función: initVillano
 * Propósito: Carga el archivo 'vertices.txt', inicializa los 65 puntos 3D,
              genera las texturas procedurales (piel e iris) y configura al Boss.
 * Parámetros: rutaVertices -> Ruta al archivo de texto vertices.txt.
 * Retorna: 1 si cargó correctamente, 0 si hubo error al abrir el archivo.
 */
int initVillano(const char* rutaVertices);

/*
 * Función: setExpresionVillano
 * Propósito: Establece la expresión facial objetivo (Neutro, Feliz, Enojado, Triste)
              para que el rostro se deforme suavemente hacia ella.
 * Parámetros: exp -> Código de expresión (0 a 3).
 */
void setExpresionVillano(int exp);

/*
 * Función: actualizarVillano
 * Propósito: Actualiza en cada fotograma (60 FPS) el morphing continuo de los
              vértices faciales y el ciclo de color animado de los lunares.
 * Parámetros: dt -> Tiempo transcurrido desde el último frame.
 */
void actualizarVillano(float dt);

/*
 * Función: dibujarVillano
 * Propósito: Renderiza al villano completo en el escenario 3D (rostro texturizado
              con normales suaves, ojos, maquillaje, busto y sombrero de copa).
 */
void dibujarVillano(void);

#endif // Fin de la directiva de protección VILLANO_H