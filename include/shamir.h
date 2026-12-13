// Tipo de share y funciones para repartir y reconstruir

#ifndef SHAMIR_H
#define SHAMIR_H

#include <stddef.h>

typedef struct {
    long long id;
    long long valor;
} Participacion;

/**
 * @brief Genera un share para cada persona
 * @param primo Primo p
 * @param secreto Secreto que vamos a repartir
 * @param umbral Cuántos shares hacen falta para recuperarlo
 * @param cantidad Cuántos shares vamos a crear
 * @param participaciones Array donde guardamos los shares
 * @return 1 si salen los shares, 0 si falla la memoria o la lectura aleatoria
 */
int generar_participaciones(long long primo, long long secreto,
                            size_t umbral, size_t cantidad,
                            Participacion *participaciones);

/**
 * @brief Recupera el secreto con shares que ya alcanzan el umbral
 * @param primo El mismo p que se usó al repartir
 * @param participaciones Shares del mismo reparto
 * @param cantidad Cuántos shares usamos
 * @param secreto Aquí se guarda el secreto
 * @return 1 si se pudo reconstruir, 0 si falla Lagrange
 */
int reconstruir_secreto(long long primo,
                        const Participacion *participaciones,
                        size_t cantidad, long long *secreto);

#endif
