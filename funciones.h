typedef struct{
    int id;
    char marca[20];
    char modelo[20];
    char tipo[20];
    int anio;
    float precio;
    char estado[15];
    char condicion[15];
}Vehiculo;

typedef struct{
    char cliente[30];
    int edad;
    int idVehiculo;
    float precioVenta;
}Venta;

int menu();

void crearVehiculo(int pos);
void guardarVehiculo(Vehiculo *vehiculo, int pos);
int leerVehiculo(Vehiculo vehiculos[], int n);
void imprimirVehiculos();

void buscarPreferencias();

int buscarVehiculo();

void venderVehiculo();

void leerCadena(char *cadena, int n);

float validarFloatRango(float a, float b);