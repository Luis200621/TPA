#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define TAM_CINTA 256
#define BLANCO '_'

/* Simula MT que decide L = { a^n b^n c^n | n >= 1 } */
static bool simular_mt_an_bn_cn(const char *entrada, int max_pasos) {
    char cinta[TAM_CINTA];
    memset(cinta, BLANCO, sizeof(cinta));

    size_t len = strlen(entrada);
    if (len == 0 || len >= TAM_CINTA - 2) {
        return false;
    }

    /* Copiamos la entrada en la cinta dejando celda 0 como blanco izquierdo */
    int cabezal = 1;
    for (size_t i = 0; i < len; i++) {
        cinta[cabezal + (int)i] = entrada[i];
    }

    /* Estados de la MT:
       0: buscar siguiente 'a' sin marcar
       1: buscar 'b' sin marcar hacia la derecha
       2: buscar 'c' sin marcar hacia la derecha
       3: retroceder hasta 'X' para reiniciar ciclo
       4: verificar que no queden 'b' ni 'c' sin marcar
       5: q_accept
       6: q_reject
    */
    int estado = 0;
    int pasos = 0;

    while (estado != 5 && estado != 6 && pasos < max_pasos) {
        if (cabezal < 0 || cabezal >= TAM_CINTA) {
            return false;
        }
        char s = cinta[cabezal];
        pasos++;

        switch (estado) {
            case 0:
                if (s == 'a') {
                    cinta[cabezal] = 'X';
                    cabezal++;
                    estado = 1;
                } else if (s == 'Y') {
                    cabezal++;
                    estado = 4;
                } else {
                    estado = 6;
                }
                break;

            case 1:
                if (s == 'a' || s == 'Y') {
                    cabezal++;
                } else if (s == 'b') {
                    cinta[cabezal] = 'Y';
                    cabezal++;
                    estado = 2;
                } else {
                    estado = 6;
                }
                break;

            case 2:
                if (s == 'b' || s == 'Z') {
                    cabezal++;
                } else if (s == 'c') {
                    cinta[cabezal] = 'Z';
                    cabezal--;
                    estado = 3;
                } else {
                    estado = 6;
                }
                break;

            case 3:
                if (s == 'a' || s == 'b' || s == 'Y' || s == 'Z') {
                    cabezal--;
                } else if (s == 'X') {
                    cabezal++;
                    estado = 0;
                } else {
                    estado = 6;
                }
                break;

            case 4:
                if (s == 'Y' || s == 'Z') {
                    cabezal++;
                } else if (s == BLANCO) {
                    estado = 5;
                } else {
                    estado = 6;
                }
                break;
        }
    }

    return estado == 5;
}

static void limpiar_salto_linea(char *texto) {
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] == '\n') {
        texto[len - 1] = '\0';
    }
}

int main(void) {
    char entrada[TAM_CINTA];

    printf("Ingrese cadena para MT L = {a^n b^n c^n | n >= 1}: ");
    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 1;
    }
    limpiar_salto_linea(entrada);

    if (simular_mt_an_bn_cn(entrada, 10000)) {
        printf("ACEPTADA (q_accept): \"%s\" pertenece a {a^n b^n c^n | n >= 1}.\n", entrada);
    } else {
        printf("RECHAZADA (q_reject): \"%s\" no pertenece al lenguaje.\n", entrada);
    }

    return 0;
}