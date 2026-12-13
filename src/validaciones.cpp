// Las comprobaciones de los datos van aquí para tenerlas juntas

//=============================================================//
//                           IMPORTS                           //
//=============================================================//

#include "validaciones.h"

//=============================================================//
//                          FUNCIONES                          //
//=============================================================//

bool es_primo(long long numero) {
    long long divisor;

    // El 1 tampoco cuenta como primo
    if (numero <= 1) {
        return false;
    }

    // Miramos el 2 y el 3 antes de descartar sus múltiplos
    if (numero == 2 || numero == 3) {
        return true;
    }

    if (numero % 2 == 0 || numero % 3 == 0) {
        return false;
    }

    // Probamos 5 y 7, luego 11 y 13, y así hasta la raíz
    for (divisor = 5; divisor <= numero / divisor; divisor += 6) {
        if (numero % divisor == 0 || numero % (divisor + 2) == 0) {
            return false;
        }
    }

    return true;
}

int parametros_dealer_validos(long long primo, long long secreto,
                              long long umbral, long long participantes) {
    // Ojo, t y n pueden ser iguales si tienen que participar todos
    return es_primo(primo) && secreto >= 0 && secreto < primo &&
           umbral >= 2 && umbral <= participantes &&
           participantes < primo;
}

int participacion_valida(const Participacion *participacion,
                         long long primo) {
    // El ID no puede ser 0 pero el valor del share sí
    return participacion->id > 0 && participacion->id < primo &&
           participacion->valor >= 0 && participacion->valor < primo;
}

int identificador_repetido(const Participacion *participaciones,
                           size_t cantidad, long long id) {
    size_t i;

    // Miramos solo los shares que ya hemos leído
    for (i = 0; i < cantidad; i++) {
        if (participaciones[i].id == id) {
            return 1;
        }
    }

    return 0;
}

int hay_suficientes_participaciones(size_t cantidad, size_t umbral) {
    return cantidad >= umbral;
}
