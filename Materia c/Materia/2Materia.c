#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define TAM_ENTRADA 128

static bool en_alfabeto_binario(char c) {
    return c == '0' || c == '1';
}

static bool cadena_en_sigma_estrella(const char *w) {
    for (const char *p = w; *p != '\0'; p++) {
        if (!en_alfabeto_binario(*p)) {
            return false;
        }
    }
    return true;
}

/* Reconoce (0 + 1)* 1: pertenece a Sigma* y su ultimo caracter es '1' */
static bool reconoce_er_termina_uno(const char *w) {
    if (!cadena_en_sigma_estrella(w)) {
        return false;
    }
    size_t len = strlen(w);
    return len > 0 && w[len - 1] == '1';
}

/* Reconoce 0* + 1*: todos los caracteres iguales (acepta cadena vacia "") */
static bool reconoce_er_homogenea(const char *w) {
    if (!cadena_en_sigma_estrella(w)) {
        return false;
    }
    if (w[0] == '\0') {
        return true; /* epsilon pertenece a 0* y a 1* */
    }
    char primero = w[0];
    for (const char *p = w + 1; *p != '\0'; p++) {
        if (*p != primero) {
            return false;
        }
    }
    return true;
}

static void limpiar_salto_linea(char *texto) {
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] == '\n') {
        texto[len - 1] = '\0';
    }
}

int main(void) {
    char entrada[TAM_ENTRADA];

    printf("Ingrese cadena sobre Sigma = {0, 1} (vacia = epsilon): ");
    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        fprintf(stderr, "Error al leer la entrada.\n");
        return 1;
    }

    limpiar_salto_linea(entrada);

    bool valida_sigma = cadena_en_sigma_estrella(entrada);
    size_t longitud = strlen(entrada);

    printf("\n--- Analisis de cadena ---\n");
    printf("Cadena: \"%s\" | Longitud |w|: %zu\n", entrada, longitud);
    printf("Pertenece a Sigma*: %s\n", valida_sigma ? "Si" : "No (hay simbolos fuera de {0, 1})");

    if (valida_sigma) {
        printf("ER (0 + 1)* 1 (termina en 1): %s\n",
               reconoce_er_termina_uno(entrada) ? "ACEPTADA" : "RECHAZADA");
        printf("ER 0* + 1* (homogenea / epsilon): %s\n",
               reconoce_er_homogenea(entrada) ? "ACEPTADA" : "RECHAZADA");
    }

    return 0;
}