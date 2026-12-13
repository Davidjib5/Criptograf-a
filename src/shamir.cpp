// Aquí creamos los shares y llamamos a Lagrange para recuperar el secreto

//=============================================================//
//                           IMPORTS                           //
//=============================================================//

#include "shamir.h"

#ifdef _WIN32
#define _CRT_RAND_S
#endif

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <new>

#include "modular.h"

//=============================================================//
//                          FUNCIONES                          //
//=============================================================//

//-------------------------------------------------------------//
// Coeficientes aleatorios
//-------------------------------------------------------------//

static int leer_aleatorio_sistema(FILE *fuente, unsigned long long *valor) {
#ifdef _WIN32
    unsigned int parte_alta;
    unsigned int parte_baja;

    (void)fuente;
    if (rand_s(&parte_alta) != 0 || rand_s(&parte_baja) != 0) {
        return 0;
    }

    *valor = ((unsigned long long)parte_alta << 32) | parte_baja;
    return 1;
#else
    return fread(valor, sizeof(*valor), 1, fuente) == 1;
#endif
}

static int aleatorio_modular(FILE *fuente, long long primo,
                             long long *resultado) {
    unsigned long long valor;
    unsigned long long limite;

    // Tiramos los valores del final para que ningún resto salga más que otro
    limite = ULLONG_MAX - (ULLONG_MAX % (unsigned long long)primo);

    do {
        if (!leer_aleatorio_sistema(fuente, &valor)) {
            return 0;
        }
    } while (valor >= limite);

    *resultado = (long long)(valor % (unsigned long long)primo);
    return 1;
}

//-------------------------------------------------------------//
// Evaluamos el polinomio con Horner
//-------------------------------------------------------------//

static long long evaluar_polinomio(const long long *coeficientes,
                                   size_t cantidad, long long x,
                                   long long primo) {
    long long resultado = 0;
    size_t i = cantidad;

    // Empezamos por la x de mayor grado, así no calculamos las potencias una a una
    while (i > 0) {
        i--;
        resultado = (resultado * x + coeficientes[i]) % primo;
    }

    return resultado;
}

//-------------------------------------------------------------//
// Generación de shares
//-------------------------------------------------------------//

int generar_participaciones(long long primo, long long secreto,
                            size_t umbral, size_t cantidad,
                            Participacion *participaciones) {
    long long *coeficientes;
    FILE *fuente_aleatoria;
    size_t i;

    // Hay t coeficientes contando el secreto
    coeficientes = new (std::nothrow) long long[umbral];
    if (coeficientes == NULL) {
        return 0;
    }

    fuente_aleatoria = NULL;
#ifndef _WIN32
    fuente_aleatoria = fopen("/dev/urandom", "rb");
    if (fuente_aleatoria == NULL) {
        delete[] coeficientes;
        return 0;
    }
#endif

    // El secreto se queda en el término que va sin x
    coeficientes[0] = secreto;

    for (i = 1; i < umbral; i++) {
        if (!aleatorio_modular(fuente_aleatoria, primo, &coeficientes[i])) {
            if (fuente_aleatoria != NULL) {
                fclose(fuente_aleatoria);
            }
            delete[] coeficientes;
            return 0;
        }
    }

    // Si aquí sale 0 lo sacamos otra vez, si no baja el grado del polinomio
    while (coeficientes[umbral - 1] == 0) {
        if (!aleatorio_modular(fuente_aleatoria, primo,
                               &coeficientes[umbral - 1])) {
            if (fuente_aleatoria != NULL) {
                fclose(fuente_aleatoria);
            }
            delete[] coeficientes;
            return 0;
        }
    }

    // Los ID empiezan en 1 porque con x = 0 daríamos el secreto directamente
    for (i = 0; i < cantidad; i++) {
        participaciones[i].id = (long long)i + 1;
        participaciones[i].valor = evaluar_polinomio(
            coeficientes, umbral, participaciones[i].id, primo);
    }

    if (fuente_aleatoria != NULL) {
        fclose(fuente_aleatoria);
    }
    delete[] coeficientes;
    return 1;
}

int reconstruir_secreto(long long primo,
                        const Participacion *participaciones,
                        size_t cantidad, long long *secreto) {
    return interpolar_en_cero(primo, participaciones, cantidad, secreto);
}
