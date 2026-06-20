#include <stdio.h>
#include "funciones.h"

int main() {

    int opc, opc2;

    do {

        opc = menu();

        switch(opc) {

        case 1:
            crearVehiculo(-1);
            break;

        case 2:
            imprimirVehiculos();
            break;

        case 3:
            buscarPreferencias();
            break;

        case 4:
            venderVehiculo();
            break;

        default:
            printf("No existe la opcion\n");
        }

        printf("\nDesea seleccionar otra opcion?\n");
        printf("1. Si\n");
        printf("2. No\n");
        printf(">> ");
        opc2 = validarFloatRango(1,2);

    } while(opc2 == 1);

    return 0;
}