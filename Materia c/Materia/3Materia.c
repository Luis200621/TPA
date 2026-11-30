#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define NUM_ESTADOS 4
#define TAM_ENTRADA 128

static bool en_alfabeto_binario(char c) {
    return c == '0' || c == '1';
}

/* Calcula la epsilon-clausura de un conjunto de estados representado como mascara de bits */
static uint32_t epsilon_clausura(uint32_t conjunto, const uint32_t eps[NUM_ESTADOS]) {
    uint32_t clausura = conjunto;
    bool hubo_cambios = true;

    while (hubo_cambios) {
        hubo_cambios = false;
        for (int q = 0; q < NUM_ESTADOS; q++) {
            if ((clausura & (1U << q)) != 0) {
                uint32_t nuevos = eps[q] & ~clausura;
                if (nuevos != 0) {
                    clausura |= nuevos;
                    hubo_cambios = true;
                }
            }
        }
    }
    return clausura;
}

/* Simula el AFND para (0 + 1)* 01 */
static bool simular_afnd_termina_01(const char *cadena) {
    /* Transiciones por simbolo: delta[estado][0 -> '0', 1 -> '1'] como mascara de bits */
    const uint32_t delta[NUM_ESTADOS][2] = {
        {(1U << 0) | (1U << 1), (1U << 0)}, /* q0: con '0' -> {q0, q1}, con '1' -> {q0} */
        {0U,                    0U},        /* q1: solo sale por epsilon hacia q2 */
        {0U,                    (1U << 3)}, /* q2: con '1' -> {q3} */
        {0U,                    0U}         /* q3: estado de aceptacion */
    };

    /* Transiciones epsilon: eps[estado] */
    const uint32_t eps[NUM_ESTADOS] = {
        0U,         /* q0 */
        (1U << 2),  /* q1 -> {q2} */
        0U,         /* q2 */
        0U          /* q3 */
    };

    const uint32_t aceptacion = (1U << 3);

    /* Estado inicial activo tras aplicar epsilon-clausura({q0}) */
    uint32_t estados_activos = epsilon_clausura(1U << 0, eps);

    for (const char *p = cadena; *p != '\0'; p++) {
        if (!en_alfabeto_binario(*p)) {
            return false;
        }
        int simbolo = *p - '0';
        uint32_t siguientes = 0U;

        /* Unimos todos los destinos alcanzables desde los estados activos */
        for (int q = 0; q < NUM_ESTADOS; q++) {
            if ((estados_activos & (1U << q)) != 0) {
                siguientes |= delta[q][simbolo];
            }
        }

        estados_activos = epsilon_clausura(siguientes, eps);
    }

    return (estados_activos & aceptacion) != 0;
}

static void limpiar_salto_linea(char *texto) {
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] == '\n') {
        texto[len - 1] = '\0';
    }
}

int main(void) {
    char entrada[TAM_ENTRADA];

    printf("Ingrese cadena sobre Sigma = {0, 1} (AFND para (0+1)*01): ");
    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        fprintf(stderr, "Error al leer la entrada.\n");
        return 1;
    }

    limpiar_salto_linea(entrada);

    if (simular_afnd_termina_01(entrada)) {
        printf("ACEPTADA: \"%s\" termina en 01.\n", entrada);
    } else {
        printf("RECHAZADA: \"%s\" no cumple el patron o tiene simbolos invalidos.\n", entrada);
    }

    return 0;
}