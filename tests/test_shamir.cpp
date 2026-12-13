// Aquí probamos el ejemplo de clase y unos cuantos datos que deberían fallar
// Si metéis otro caso, llamadlo abajo en main

//=============================================================//
//                           IMPORTS                           //
//=============================================================//

#include <stdio.h>
#include <stdlib.h>

#include "modular.h"
#include "shamir.h"
#include "validaciones.h"

static int pruebas_fallidas = 0;

//=============================================================//
//                          FUNCIONES                          //
//=============================================================//

static void comprobar(int condicion, const char *nombre) {
    if (condicion) {
        printf("[OK]    %s\n", nombre);
    } else {
        printf("[FALLO] %s\n", nombre);
        pruebas_fallidas++;
    }
}

//-------------------------------------------------------------//
// Primero probamos las cuentas pequeñas
//-------------------------------------------------------------//

static void probar_modular(void) {
    comprobar(modulo(-1, 2089) == 2088, "-1 da 2088 módulo 2089");
    comprobar((5 * inverso_modular(5, 2089)) % 2089 == 1,
              "5 por su inverso da 1");
    comprobar(es_primo(2089), "2089 sí es primo");
    comprobar(!es_primo(2088), "2088 no es primo");
}

//-------------------------------------------------------------//
// Ejemplo de clase, 3 de 5
//-------------------------------------------------------------//

static void probar_reparto_tres_de_cinco(void) {
    const long long primo = 2089;
    const long long secreto_original = 1234;
    Participacion shares[5];
    Participacion grupo[3];
    long long reconstruido;
    long long diferencia_segunda;
    size_t i;
    size_t j;
    size_t k;
    int generadas;
    int todas_validas = 1;
    int combinaciones_correctas = 1;
    int combinaciones = 0;

    generadas = generar_participaciones(primo, secreto_original, 3, 5, shares);
    comprobar(generadas, "Salen cinco shares");
    if (!generadas) {
        return;
    }

    for (i = 0; i < 5; i++) {
        if (!participacion_valida(&shares[i], primo) ||
            shares[i].id != (long long)i + 1) {
            todas_validas = 0;
        }
    }
    comprobar(todas_validas, "Los ID van del 1 al 5 y los valores son menores que p");

    // Esta resta da 2*a2, así vemos si el término x² salió distinto de 0
    diferencia_segunda = modulo(shares[2].valor - 2 * shares[1].valor +
                                shares[0].valor, primo);
    comprobar(diferencia_segunda != 0, "El polinomio es de grado 2");

    // Probamos cada grupo una vez, por ejemplo 1, 2, 3 y luego 1, 2, 4
    for (i = 0; i < 3; i++) {
        for (j = i + 1; j < 4; j++) {
            for (k = j + 1; k < 5; k++) {
                grupo[0] = shares[i];
                grupo[1] = shares[j];
                grupo[2] = shares[k];
                combinaciones++;

                if (!reconstruir_secreto(primo, grupo, 3, &reconstruido) ||
                    reconstruido != secreto_original) {
                    combinaciones_correctas = 0;
                }
            }
        }
    }

    comprobar(combinaciones == 10 && combinaciones_correctas,
              "Los diez grupos de tres sacan 1234");

    comprobar(reconstruir_secreto(primo, shares, 5, &reconstruido) &&
              reconstruido == secreto_original,
              "Con los cinco también sale 1234");
}

//-------------------------------------------------------------//
// Esta vez hacen falta los tres
//-------------------------------------------------------------//

static void probar_todos_necesarios(void) {
    Participacion shares[3];
    long long secreto;
    int generadas;

    generadas = generar_participaciones(2089, 1234, 3, 3, shares);
    comprobar(generadas, "Funciona el reparto con t y n iguales");

    if (generadas) {
        comprobar(reconstruir_secreto(2089, shares, 3, &secreto) &&
                    secreto == 1234,
                    "Con los tres shares sale 1234");
    }
}

//-------------------------------------------------------------//
// Probamos lo que puede meter mal alguien por teclado
//-------------------------------------------------------------//

static void probar_validaciones(void) {
    Participacion shares[2] = {{1, 100}, {2, 200}};
    Participacion fuera_de_rango = {3, 2089};

    comprobar(!parametros_dealer_validos(2088, 1234, 3, 5),
              "El reparto rechaza p = 2088");
    comprobar(!parametros_dealer_validos(2089, 2089, 3, 5),
              "El secreto tiene que ser menor que p");
    comprobar(!parametros_dealer_validos(2089, 1234, 6, 5),
              "No podemos pedir 6 personas si solo hay 5");
    comprobar(parametros_dealer_validos(2089, 1234, 5, 5),
              "Podemos pedir que estén los cinco");
    comprobar(identificador_repetido(shares, 2, 2),
              "El ID 2 ya estaba en la lista");
    comprobar(!participacion_valida(&fuera_de_rango, 2089),
              "El valor del share tampoco puede ser p");
    comprobar(!hay_suficientes_participaciones(2, 3),
              "Con dos shares nos falta uno");
    comprobar(hay_suficientes_participaciones(3, 3),
              "Con tres shares ya llegamos al mínimo");
}

//=============================================================//
//                             MAIN                            //
//=============================================================//

int main(void) {
    printf("Pruebas de Shamir\n\n");

    probar_modular();
    probar_reparto_tres_de_cinco();
    probar_todos_necesarios();
    probar_validaciones();

    if (pruebas_fallidas == 0) {
        printf("\nHan pasado todas\n");
        return EXIT_SUCCESS;
    }

    printf("\nHan fallado %d pruebas\n", pruebas_fallidas);
    return EXIT_FAILURE;
}
