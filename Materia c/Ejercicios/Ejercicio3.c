#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <regex.h>

/**
 * Construye en memoria dinámica la k-ésima rotación de w: r_k = w[k..n-1]w[0..k-1].
 * El llamador es responsable de liberar el puntero retornado con free().
 */
char *crear_rotacion(const char *w, size_t k) {
    size_t n = strlen(w);
    char *rot = malloc((n + 1) * sizeof(char));
    if (rot == NULL) {
        perror("Error en malloc");
        exit(EXIT_FAILURE);
    }

    if (n > 0) {
        k = k % n;
        // Copiar sufijo y = w[k .. n-1] al inicio de rot
        memcpy(rot, w + k, n - k);
        // Copiar prefijo x = w[0 .. k-1] a continuación
        memcpy(rot + (n - k), w, k);
    }
    rot[n] = '\0';
    return rot;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s <cadena_w> <expresion_regular>\n", argv[0]);
        fprintf(stderr, "Ejemplo: %s \"ababa\" \"^(ab)+a?$\"\n", argv[0]);
        return 1;
    }

    const char *w = argv[1];
    const char *patron = argv[2];
    size_t n = strlen(w);

    // 1. Compilar la ER una sola vez antes de los ciclos (eficiencia)
    regex_t regex;
    if (regcomp(&regex, patron, REG_EXTENDED | REG_NOSUB) != 0) {
        fprintf(stderr, "Expresión regular inválida: %s\n", patron);
        return 1;
    }

    printf("Analizando rotaciones y prefijos de w = \"%s\" con ER = \"%s\"\n", w, patron);
    printf("-------------------------------------------------------------------\n");

    int total_coincidencias = 0;

    // 2. Iterar sobre todas las rotaciones r_k (0 <= k < n)
    for (size_t k = 0; k < n; k++) {
        char *rot = crear_rotacion(w, k);
        printf("Rotación k=%zu: \"%s\"\n", k, rot);

        // 3. Evaluar cada prefijo no vacío de largo m (1 <= m <= n)
        for (size_t m = 1; m <= n; m++) {
            char respaldo = rot[m]; // Guardamos el carácter original
            rot[m] = '\0';          // Truncamos in-place para aislar el prefijo

            if (regexec(&regex, rot, 0, NULL, 0) == 0) {
                printf("   [MATCH] Prefijo de largo %zu: \"%s\"\n", m, rot);
                total_coincidencias++;
            }

            rot[m] = respaldo;      // Restauramos la cadena original
        }

        free(rot); // Liberar memoria de la rotación actual
    }

    printf("-------------------------------------------------------------------\n");
    printf("Total de prefijos coincidentes encontrados: %d\n", total_coincidencias);

    regfree(&regex);
    return 0;
}