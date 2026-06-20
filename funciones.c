#include <stdio.h>
#include <string.h>
#include "funciones.h"

int menu(){

    printf("\n===== CONCESIONARIA RUEDAS DE ORO =====\n");
    printf("1. Registrar vehiculo\n");
    printf("2. Listar vehiculos\n");
    printf("3. Buscar vehiculos por preferencias\n");
    printf("4. Registrar venta\n");
    printf(">> ");

    return validarFloatRango(1,4);
}

void crearVehiculo(int pos){

    Vehiculo vehiculo;

    printf("Ingrese ID del vehiculo: ");
    vehiculo.id = validarFloatRango(1,10000);

    printf("Marca: ");
    leerCadena(vehiculo.marca,20);

    printf("Modelo: ");
    leerCadena(vehiculo.modelo,20);

    printf("Tipo (Camioneta, Sedan, SUV): ");
    leerCadena(vehiculo.tipo,20);

    printf("Anio: ");
    vehiculo.anio = validarFloatRango(1900,2026);

    printf("Precio: ");
    scanf("%f",&vehiculo.precio);
    while(getchar()!='\n');

    printf("Condicion (Nuevo/Usado): ");
    leerCadena(vehiculo.condicion,15);

    strcpy(vehiculo.estado,"Disponible");

    guardarVehiculo(&vehiculo,pos);

    printf("Vehiculo registrado correctamente\n");
}

void guardarVehiculo(Vehiculo *vehiculo, int pos){

    FILE *f;

    if(pos != -1)
        f = fopen("vehiculos.dat","rb+");
    else
        f = fopen("vehiculos.dat","ab+");

    if(f == NULL)
        return;

    if(pos != -1)
        fseek(f,pos,SEEK_SET);

    fwrite(vehiculo,sizeof(Vehiculo),1,f);

    fclose(f);
}

int leerVehiculo(Vehiculo vehiculos[], int n){

    FILE *f = fopen("vehiculos.dat","rb");

    if(f == NULL)
        return 0;

    int numVehiculos;

    numVehiculos = fread(vehiculos,sizeof(Vehiculo),n,f);

    fclose(f);

    return numVehiculos;
}

void imprimirVehiculos(){

    Vehiculo vehiculos[100];

    int numVehiculos = leerVehiculo(vehiculos,100);

    printf("\nID\tMarca\tModelo\tTipo\tAnio\tPrecio\tEstado\n");

    for(int i=0;i<numVehiculos;i++){

        printf("%d\t%s\t%s\t%s\t%d\t%.2f\t%s\n",
               vehiculos[i].id,
               vehiculos[i].marca,
               vehiculos[i].modelo,
               vehiculos[i].tipo,
               vehiculos[i].anio,
               vehiculos[i].precio,
               vehiculos[i].estado);
    }
}

void buscarPreferencias(){

    char marca[20];
    char tipo[20];
    char condicion[15];
    float presupuesto;

    Vehiculo vehiculo;

    printf("Marca: ");
    leerCadena(marca,20);

    printf("Tipo: ");
    leerCadena(tipo,20);

    printf("Condicion (Nuevo/Usado): ");
    leerCadena(condicion,15);

    printf("Presupuesto: ");
    scanf("%f",&presupuesto);
    while(getchar()!='\n');

    FILE *f = fopen("vehiculos.dat","rb");

    if(f == NULL){
        printf("No existen vehiculos registrados\n");
        return;
    }

    printf("\nVehiculos encontrados:\n");

    while(fread(&vehiculo,sizeof(Vehiculo),1,f)){

        if(strcmp(vehiculo.marca,marca)==0 &&
           strcmp(vehiculo.tipo,tipo)==0 &&
           strcmp(vehiculo.condicion,condicion)==0 &&
           vehiculo.precio <= presupuesto &&
           strcmp(vehiculo.estado,"Disponible")==0){

            printf("\nID: %d",vehiculo.id);
            printf("\nMarca: %s",vehiculo.marca);
            printf("\nModelo: %s",vehiculo.modelo);
            printf("\nTipo: %s",vehiculo.tipo);
            printf("\nPrecio: %.2f\n",vehiculo.precio);
        }
    }

    fclose(f);
}

int buscarVehiculo(){

    int id;
    int pos = 0;
    int flag = 0;

    Vehiculo vehiculo;

    printf("Ingrese el ID del vehiculo: ");
    id = validarFloatRango(1,10000);

    FILE *f = fopen("vehiculos.dat","rb+");

    if(f == NULL)
        return -1;

    while(fread(&vehiculo,sizeof(Vehiculo),1,f)){

        if(vehiculo.id == id){
            flag = 1;
            break;
        }

        pos = ftell(f);
    }

    fclose(f);

    if(flag == 0)
        pos = -1;

    return pos;
}

void venderVehiculo(){

    Venta venta;

    printf("Nombre del cliente: ");
    leerCadena(venta.cliente,30);

    printf("Edad del cliente: ");
    venta.edad = validarFloatRango(18,100);

    printf("ID del vehiculo comprado: ");
    venta.idVehiculo = validarFloatRango(1,10000);

    printf("Precio de venta: ");
    scanf("%f",&venta.precioVenta);
    while(getchar()!='\n');

    FILE *f = fopen("ventas.dat","ab");

    if(f == NULL){
        printf("Error al abrir archivo\n");
        return;
    }

    fwrite(&venta,sizeof(Venta),1,f);

    fclose(f);

    printf("Venta registrada correctamente\n");
}

void leerCadena(char *cadena, int n){

    int len;

    fgets(cadena,n,stdin);

    len = strlen(cadena)-1;

    cadena[len] = '\0';
}

float validarFloatRango(float a, float b){

    float n, aux;

    do{

        aux = scanf("%f",&n);

        while(getchar()!='\n');

        if(aux != 1 || n < a || n > b){

            printf("Error: valor incorrecto\n");
            printf(">> ");

        }

    }while(aux != 1 || n < a || n > b);

    return n;
}