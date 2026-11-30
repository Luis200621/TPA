#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define ESTADOS_M1 2
#define ESTADOS_M2 2
#define TAM_ENTRADA 128

static bool en_alfabeto_binario(char c) {
    return c == '0' || c == '1';
}

/* M1: cantidad par de '0's (q0 = par [aceptacion], q1 = impar) */
static const int delta_m1[ESTADOS_M1][2] = {
    {1, 0},
    {0, 1}
};
static const bool acept_m1[ESTADOS_M1] = {true, false};

/* M2: termina en '1' (q0 = no termina en 1, q1 = termina en 1 [aceptacion]) */
static const int delta_m2[ESTADOS_M2][2] = {
    {0, 1},
    {0, 1}
};
static const bool acept_m2[ESTADOS_M2] = {false, true};

/* Simula M1, su complemento ~L1, M2 y la interseccion L1 n L2 */
static void evaluar_clausuras(const char *w) {
    for (const char *p = w; *p != '\0'; p++) {
        if (!en_alfabeto_binario(*p)) {
            printf("RECHAZADA: contiene simbolos fuera de Sigma = {0, 1}.\n");
            return;
        }
    }

    int q1 = 0;
    int q2 = 0;

    for (const char *p = w; *p != '\0'; p++) {
        int sim = *p - '0';
        q1 = delta_m1[q1][sim];
        q2 = delta_m2[q2][sim];
    }

    bool en_l1 = acept_m1[q1];
    bool en_complemento_l1 = !acept_m1[q1]; /* Invertir estados finales */
    bool en_l2 = acept_m2[q2];
    bool en_interseccion = acept_m1[q1] && acept_m2[q2]; /* Producto cartesiano */

    printf("L1 (par de 0s):                 %s\n", en_l1 ? "ACEPTADA" : "RECHAZADA");
    printf("~L1 (complemento: impar de 0s): %s\n", en_complemento_l1 ? "ACEPTADA" : "RECHAZADA");
    printf("L2 (termina en 1):              %s\n", en_l2 ? "ACEPTADA" : "RECHAZADA");
    printf("L1 n L2 (interseccion):         %s\n", en_interseccion ? "ACEPTADA" : "RECHAZADA");
}

static void limpiar_salto_linea(char *texto) {
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] == '\n') {
        texto[len - 1] = '\0';
    }
}

int main(void) {
    char entrada[TAM_ENTRADA];

    printf("Ingrese cadena sobre Sigma = {0, 1}: ");
    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 1;
    }
    limpiar_salto_linea(entrada);
    evaluar_clausuras(entrada);
    return 0;
}