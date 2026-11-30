#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define NUM_ESTADOS 2
#define TAM_ENTRADA 128

static bool en_alfabeto_binario(char c) {
    return c == '0' || c == '1';
}

static bool reconoce_termina_en_uno(const char *cadena) {
    /* Tabla de transiciones delta[estado][simbolo_idx], donde 0 -> '0' y 1 -> '1' */
    const int delta[NUM_ESTADOS][2] = {
        {0, 1}, /* Desde estado 0: con '0' -> 0, con '1' -> 1 */
        {0, 1}  /* Desde estado 1: con '0' -> 0, con '1' -> 1 */
    };

    int estado = 0;
    const bool es_aceptacion[NUM_ESTADOS] = {false, true};

    /* Recorrido caracter a caracter usando puntero hasta el terminador '\0' */
    for (const char *p = cadena; *p != '\0'; p++) {
        if (!en_alfabeto_binario(*p)) {
            return false;
        }
        int simbolo = *p - '0';
        estado = delta[estado][simbolo];
    }

    return es_aceptacion[estado];
}

static void limpiar_salto_linea(char *texto) {
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] == '\n') {
        texto[len - 1] = '\0';
    }
}

int main(void) {
    char entrada[TAM_ENTRADA];

    printf("Ingrese una cadena sobre Sigma = {0, 1}: ");
    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        fprintf(stderr, "Error al leer la entrada.\n");
        return 1;
    }

    limpiar_salto_linea(entrada);

    if (reconoce_termina_en_uno(entrada)) {
        printf("ACEPTADA: \"%s\" pertenece al lenguaje.\n", entrada);
    } else {
        printf("RECHAZADA: \"%s\" no pertenece al lenguaje o contiene simbolos fuera de Sigma.\n", entrada);
    }

    return 0;
}