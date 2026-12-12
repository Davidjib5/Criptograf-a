#include<iostream>

using namespace std;

int main(){
    int p, k, n, t; // la t no se yo si ponerla aqui o es algo que se calcula luego pero bueno 
    /*
    las variables son:
    P ---> numero primo 
    k ---> secreto 
    n ---> numero total de participantes
    t ---> minimo necesario de personas
    */


    /*
    =========================================================================
    ESTA PARTE ES PARA CUANDO SE HACE EL DEALER(ES CUANDO SE DICE EL SECRETO)
    =========================================================================
    */
    cout<<"Introduce un numero primo: ";
    cin>>p;
    //comprobacion de que p es primo
    if(!esPrimo(p)){
        while(!esPrimo(p)){
            cout<<"ERROR: Tiene que ser un numero primo: ";
            cin>>p;
        }
    }
    
    cout<<"Introduce el secreto: ";
    cin>>k;
    
    //esto no se si realmente se debe pedir o lo tenemos que dejar prestablecido
    cout<<"Elige el MINIMO de personas necesario: ";
    cin>>t;
    
    cout<<"Introduce el numero de personas: ";
    cin>>n;
    //comprabacion de t
    if(n <= t){
        while(n <= t){
            cout<<"ERROR: No puede ser menor que el numero minimo: ";
            cin>>n;
        }
    }


    /*
    ===============================================================================================
    ESTA PARTE ES PARA EL RECONSTRUCT(CUANDO SE QUIERE RECUPERAR LAS CONTRASEÑAS TENIENDO EL SHARE)
    ===============================================================================================
    */
    int nshares; //demento pongo esta pero seguro que luego es otra cosa

    cout<<"Poned el numero primo de antes: ";
    cin>>p;

    cout<<"Poner el numero de shares que vais a usar: ";
    cin>>nshares;
}


/*
voy a crear un funcion auxiliar para ver si el numero es primo
*/
bool esPrimo(int n){
    if(n <= 1){
        return false; // esto me sirve para en el mensaje que el numero tiene que ser primo y positivo y estoy contando como que el 1 no es primo 
    }
    if(n == 2 || n == 3){
        return true;
    }
    if(n % 2 == 0 || n % 3 == 0){// esta me ayudo la ia jejej 
        return false; 
    }

    for(int i = 4; i <= n/2; i++){  //tengo que revisar programas pq creo que borja dijo que podia ser hasta la raiz de n 
    if(n % i == 0){
        return false;
    }
    }
    // y si depues de todo llega hasta aqui es porq es primo
    return true;
}