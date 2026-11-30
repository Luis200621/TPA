#include <stdbool.h>
#include <stdio.h>
#include <string.h>

#define MAX_PILA 128
#define TAM_ENTRADA 128

typedef struct {
    char datos[MAX_PILA];
    int tope;
} Pila;

static void pila_iniciar(Pila *p) {
    p->tope = -1;
}

static bool pila_vacia(const Pila *p) {
    return p->tope < 0;
}

static bool pila_push(Pila *p, char c) {
    if (p->tope + 1 >= MAX_PILA) {
        return false;
    }
    p->datos[++(p->tope)] = c;
    return true;
}

static bool pila_pop(Pila *p, char *salida) {
    if (pila_vacia(p)) {
        return false;
    }
    if (salida != NULL) {
        *salida = p->datos[(p->tope)--];
    } else {
        (p->tope)--;
    }
    return true;
}

/* APD para L = { 0^n 1^n | n >= 1 } */
static bool reconoce_0n_1n(const char *w) {
    Pila pila;
    pila_iniciar(&pila);
    pila_push(&pila, 'Z'); /* Simbolo de fondo de pila */

    /* Estados: 0 = leyendo 0s, 1 = leyendo 1s */
    int estado = 0;

    for (const char *c = w; *c != '\0'; c++) {
        if (*c != '0' && *c != '1') {
            return false;
        }

        if (estado == 0) {
            if (*c == '0') {
                if (!pila_push(&pila, 'X')) {
                    return false;
                }
            } else { /* *c == '1' */
                char tope;
                if (!pila_pop(&pila, &tope) || tope != 'X') {
                    return false; /* No hubo al menos un '0' previo */
                }
                estado = 1;
            }
        } else { /* estado == 1 */
            if (*c == '1') {
                char tope;
                if (!pila_pop(&pila, &tope) || tope != 'X') {
                    return false; /* Hay mas '1's que '0's */
                }
            } else {
                return false; /* Aparecio un '0' despues de un '1' */
            }
        }
    }

    /* Acepta solo si leyo al menos un par y en la pila solo queda el fondo 'Z' */
    char fondo;
    return estado == 1 && pila_pop(&pila, &fondo) && fondo == 'Z' && pila_vacia(&pila);
}

static void limpiar_salto_linea(char *texto) {
    size_t len = strlen(texto);
    if (len > 0 && texto[len - 1] == '\n') {
        texto[len - 1] = '\0';
    }
}

int main(void) {
    char entrada[TAM_ENTRADA];

    printf("Ingrese cadena para APD L = {0^n 1^n | n >= 1}: ");
    if (fgets(entrada, sizeof(entrada), stdin) == NULL) {
        return 1;
    }
    limpiar_salto_linea(entrada);

    if (reconoce_0n_1n(entrada)) {
        printf("ACEPTADA: \"%s\" pertenece a {0^n 1^n | n >= 1}.\n", entrada);
    } else {
        printf("RECHAZADA: \"%s\" no pertenece al lenguaje.\n", entrada);
    }

    return 0;
}