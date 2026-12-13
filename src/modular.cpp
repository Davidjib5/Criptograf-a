// Aquí hacemos las cuentas módulo p para recuperar el secreto

//=============================================================//
//                           IMPORTS                           //
//=============================================================//

#include "modular.h"

//=============================================================//
//                          FUNCIONES                          //
//=============================================================//

long long modulo(long long numero, long long primo) {
    long long resultado = numero % primo;

    // En C el resto puede salir negativo, por ejemplo -1 % 7 da -1
    if (resultado < 0) {
        resultado += primo;
    }

    return resultado;
}

long long potencia_modular(long long base, long long exponente,
                           long long primo) {
    long long resultado = 1;

    base = modulo(base, primo);

    // Vamos partiendo el exponente por la mitad en vez de multiplicar tantas veces
    while (exponente > 0) {
        // Si es impar, guardamos el factor que se perdería al dividir entre dos
        if (exponente % 2 == 1) {
            resultado = (resultado * base) % primo;
        }

        base = (base * base) % primo;
        exponente /= 2;
    }

    return resultado;
}

//-------------------------------------------------------------//
// Con p primo, el inverso de a es a elevado a p - 2
//-------------------------------------------------------------//

long long inverso_modular(long long numero, long long primo) {
    numero = modulo(numero, primo);

    // Si nos queda 0, no hay por qué número multiplicarlo para obtener 1
    if (numero == 0) {
        return -1;
    }

    return potencia_modular(numero, primo - 2, primo);
}

//-------------------------------------------------------------//
// Evaluamos en x = 0 porque ahí está el secreto
//-------------------------------------------------------------//

int interpolar_en_cero(long long primo,
                       const Participacion *participaciones,
                       size_t cantidad, long long *resultado) {
    long long secreto = 0;
    size_t i;
    size_t j;

    for (i = 0; i < cantidad; i++) {
        long long numerador = 1;
        long long denominador = 1;
        long long inverso;
        long long termino;

        // En el peso de este share usamos los ID de todos los demás
        for (j = 0; j < cantidad; j++) {
            if (i != j) {
                // Arriba queda 0 - ID_j y abajo ID_i - ID_j
                numerador = (numerador *
                              modulo(-participaciones[j].id, primo)) % primo;
                denominador = (denominador *
                               modulo(participaciones[i].id -
                                      participaciones[j].id, primo)) % primo;
            }
        }

        // Dividir módulo p es multiplicar por el inverso
        inverso = inverso_modular(denominador, primo);
        if (inverso == -1) {
            // Esto puede pasar si tenemos dos ID iguales
            return 0;
        }

        // Multiplicamos el valor del share por su peso y lo sumamos al total
        termino = (participaciones[i].valor * numerador) % primo;
        termino = (termino * inverso) % primo;
        secreto = (secreto + termino) % primo;
    }

    *resultado = modulo(secreto, primo);
    return 1;
}
