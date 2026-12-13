// Comprobaciones del primo, del reparto y de los shares

#ifndef VALIDACIONES_H
#define VALIDACIONES_H

#include <stddef.h>

#include "shamir.h"

bool es_primo(long long numero);
int parametros_dealer_validos(long long primo, long long secreto,
                              long long umbral, long long participantes);
int participacion_valida(const Participacion *participacion,
                         long long primo);
int identificador_repetido(const Participacion *participaciones,
                           size_t cantidad, long long id);
int hay_suficientes_participaciones(size_t cantidad, size_t umbral);

#endif
