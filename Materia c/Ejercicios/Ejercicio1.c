#include <stdio.h>
#include <stdbool.h>
#include <string.h>

/**
 * Verifica si 'u' es rotación cíclica de 'w'.
 * Si lo es, escribe en 'prefijo_x' y 'sufijo_y' la descomposición w = xy tal que u = yx.
 */
bool es_rotacion(const char *w, const char *u, char *prefijo_x, char *sufijo_y) {
    size_t n = strlen(w);
    if (n != strlen(u)) {
        return false; // Condición necesaria: |w| == |u|
    }
    if (n == 0) {
        prefijo_x[0] = '\0';
        sufijo_y[0] = '\0';
        return true; // La cadena vacía epsilon es rotación de sí misma
    }

    // Probamos cada punto de corte k (donde x tiene largo k, y tiene largo n - k)
    for (size_t k = 0; k < n; k++) {
        const char *p_u = u;
        size_t j = 0;

        // Comparamos u[0..n-1] contra w desplazado circularmente en k
        while (j < n && *(w + (k + j) % n) == *(p_u + j)) {
            j++;
        }

        // Si coincidieron los n caracteres, encontramos el corte exacto
        if (j == n) {
            // Copiar prefijo x = w[0 .. k-1] usando punteros
            for (size_t i = 0; i < k; i++) {
                *(prefijo_x + i) = *(w + i);
            }
            *(prefijo_x + k) = '\0';

            // Copiar sufijo y = w[k .. n-1] usando punteros
            for (size_t i = 0; i < n - k; i++) {
                *(sufijo_y + i) = *(w + k + i);
            }
            *(sufijo_y + (n - k)) = '\0';

            return true;
        }
    }
    return false;
}

int main(void) {
    const char *w = "automatas";
    const char *u = "matasauto";
    char x[64], y[64];

    if (es_rotacion(w, u, x, y)) {
        printf("'%s' ES rotación de '%s'\n", u, w);
        printf("Descomposición w = xy -> Prefijo x: \"%s\", Sufijo y: \"%s\"\n", x, y);
        printf("Reconstrucción u = yx -> \"%s%s\"\n", y, x);
    } else {
        printf("No es rotación.\n");
    }
    return 0;
}