#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <regex.h>

/**
 * Compila y evalúa una ER Extendida (REG_EXTENDED) sobre toda la cadena.
 */
bool coincide_er(const char *patron, const char *cadena) {
    regex_t regex;
    // REG_EXTENDED permite usar |, +, ?, () sin escapar
    // REG_NOSUB optimiza la compilación al no necesitar posiciones de sub-matches
    int err = regcomp(&regex, patron, REG_EXTENDED | REG_NOSUB);
    if (err != 0) {
        char msg[128];
        regerror(err, &regex, msg, sizeof(msg));
        fprintf(stderr, "Error compilando ER: %s\n", msg);
        exit(EXIT_FAILURE);
    }

    int resultado = regexec(&regex, cadena, 0, NULL, 0);
    regfree(&regex); // Obligatorio liberar memoria dinámica interna de regex_t

    return (resultado == 0);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Uso: %s <cadena_sobre_ab>\n", argv[0]);
        return 1;
    }

    const char *w = argv[1];

    // ER para Pref(L): cadenas sobre {a,b} sin 'bbb'
    const char *er_pref_L = "^(a|ba|bba)*(b|bb)?$";

    // ER para cantidad impar de 'b' sobre {a,b}
    const char *er_impar_b = "^a*(ba*ba*)*ba*$";

    // w pertenece a L sii no tiene 'bbb' Y tiene cantidad impar de 'b'
    bool en_pref_L = coincide_er(er_pref_L, w);
    bool en_L = en_pref_L && coincide_er(er_impar_b, w);

    printf("Cadena analizada w = \"%s\"\n", w);
    printf("¿w ∈ L?      : %s\n", en_L ? "SÍ (Aceptada)" : "NO");
    printf("¿w ∈ Pref(L)?: %s\n", en_pref_L ? "SÍ (Prefijo viable)" : "NO (Estado sumidero)");

    return 0;
}