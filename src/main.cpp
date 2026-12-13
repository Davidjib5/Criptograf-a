// Aquí elegimos el modo y recogemos los datos
// Si tenéis que tocar las cuentas, están en shamir.cpp y modular.cpp

//=============================================================//
//                           IMPORTS                           //
//=============================================================//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

#include "interfaz.h"
#include "shamir.h"
#include "validaciones.h"

//=============================================================//
//                          FUNCIONES                          //
//=============================================================//

//-------------------------------------------------------------//
// Reparto
//-------------------------------------------------------------//

static int ejecutar_dealer(void) {
    long long primo;
    long long secreto;
    long long umbral_leido;
    long long participantes_leidos;
    size_t umbral;
    size_t cantidad;
    Participacion *participaciones;

    mostrar_cabecera("DEALER");
    primo = pedir_primo();
    secreto = pedir_entero("  Introduce el secreto K: ", 0, primo - 1);
    umbral_leido = pedir_entero("  Mínimo de personas (t): ", 2, primo - 1);
    participantes_leidos = pedir_entero("  Número de personas (n): ",
                                        umbral_leido, primo - 1);

    if (!parametros_dealer_validos(primo, secreto, umbral_leido,
                                   participantes_leidos)) {
        printf("Revisa los datos del reparto\n");
        return EXIT_FAILURE;
    }

    umbral = (size_t)umbral_leido;
    cantidad = (size_t)participantes_leidos;
    participaciones = new (std::nothrow) Participacion[cantidad];

    if (participaciones == NULL) {
        fprintf(stderr, "No hay memoria para guardar los shares\n");
        return EXIT_FAILURE;
    }

    if (!generar_participaciones(primo, secreto, umbral, cantidad,
                                 participaciones)) {
        fprintf(stderr, "No se pudieron generar los shares\n");
        delete[] participaciones;
        return EXIT_FAILURE;
    }

    mostrar_participaciones(participaciones, cantidad);
    delete[] participaciones;
    return EXIT_SUCCESS;
}

//-------------------------------------------------------------//
// Reconstrucción
//-------------------------------------------------------------//

static int ejecutar_reconstruct(void) {
    long long primo;
    long long umbral_leido;
    long long cantidad_leida;
    size_t umbral;
    size_t cantidad;
    Participacion *participaciones;
    long long secreto;
    size_t i;

    mostrar_cabecera("RECONSTRUCT");
    primo = pedir_primo();
    umbral_leido = pedir_entero("  Mínimo de personas del reparto (t): ", 2, primo - 1);
    cantidad_leida = pedir_entero("  ¿Cuántos shares vais a usar? ",
                                  1, primo - 1);
    umbral = (size_t)umbral_leido;
    cantidad = (size_t)cantidad_leida;

    participaciones = new (std::nothrow) Participacion[cantidad];
    if (participaciones == NULL) {
        fprintf(stderr, "No hay memoria para guardar los shares\n");
        return EXIT_FAILURE;
    }

    for (i = 0; i < cantidad; i++) {
        char mensaje[80];

        for (;;) {
            snprintf(mensaje, sizeof(mensaje), "\n  ID del share %zu: ", i + 1);
            participaciones[i].id = pedir_entero(mensaje, 1, primo - 1);

            if (!identificador_repetido(participaciones, i,
                                        participaciones[i].id)) {
                break;
            }

            printf("  Ese ID ya está usado\n");
        }

        snprintf(mensaje, sizeof(mensaje), "  Valor del share %zu: ", i + 1);
        participaciones[i].valor = pedir_entero(mensaje, 0, primo - 1);

        if (!participacion_valida(&participaciones[i], primo)) {
            fprintf(stderr, "Ese share no es válido\n");
            delete[] participaciones;
            return EXIT_FAILURE;
        }
    }

    // Con menos de t shares no podemos dar un único secreto
    if (!hay_suficientes_participaciones(cantidad, umbral)) {
        mostrar_faltan_participaciones(cantidad, umbral);
        delete[] participaciones;
        return EXIT_SUCCESS;
    }

    if (!reconstruir_secreto(primo, participaciones, cantidad, &secreto)) {
        fprintf(stderr, "No se pudo reconstruir el secreto con esos shares\n");
        delete[] participaciones;
        return EXIT_FAILURE;
    }

    mostrar_secreto(secreto);
    delete[] participaciones;
    return EXIT_SUCCESS;
}

//-------------------------------------------------------------//
// Menú interactivo
//-------------------------------------------------------------//

static int ejecutar_menu(void) {
    int opcion;

    for (;;) {
        opcion = mostrar_menu_principal();
        printf("\n");

        if (opcion == 1) {
            ejecutar_dealer();
        } else if (opcion == 2) {
            ejecutar_reconstruct();
        } else if (opcion == 3) {
            mostrar_informacion();
        } else {
            return EXIT_SUCCESS;
        }

        printf("\n");
    }
}

//=============================================================//
//                             MAIN                            //
//=============================================================//

int main(int argc, char *argv[]) {
    configurar_interfaz();

    if (argc == 1) {
        return ejecutar_menu();
    }

    if (argc == 2 && strcmp(argv[1], "dealer") == 0) {
        return ejecutar_dealer();
    }

    if (argc == 2 && strcmp(argv[1], "reconstruct") == 0) {
        return ejecutar_reconstruct();
    }

    if (argc == 2) {
        printf("Modo desconocido: %s\n\n", argv[1]);
    }

    mostrar_uso(argv[0]);
    return EXIT_FAILURE;
}
