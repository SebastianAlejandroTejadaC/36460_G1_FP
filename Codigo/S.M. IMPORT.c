//Programa de SM. IMPORT//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define MAX_CHOMPAS 5
#define MAX_VENTAS 5
#define MAX_CLIENTES 5
#define CARPETA "S.M_IMPORT"
#define ARCHIVO "S.M_IMPORT.txt"


typedef struct {
    int codigo;
    char modelo[50];
    char talla[10];
    char color[20];
    float precio;
    int stock;
} Chompa;

typedef struct {
    int codigoChompa;
    char modelo[50];
    int cantidad;
    float totalPagado;
} Venta;

typedef struct {
    char cedula[15];
    char nombre[60];
    char telefono[15];
} Cliente;

Chompa inventario[MAX_CHOMPAS];
int totalChompas = 0;

Venta historialVentas[MAX_VENTAS];
int totalVentas = 0;

Cliente listaClientes[MAX_CLIENTES];
int totalClientes = 0;

void crearCarpeta(void); // funcion crear carpeta

void menuInventario(); // funcion inventario
void registrarChompa(); //funcion registro de chompas
void listaChompas();    //funcion lista de chompas
void buscarChompa();   //funcion  busca chompas
void guardarChompa(Chompa c); //funcion guardar chompa

void menuVentas();     // funcion ventas
void registrarVenta(); // funcion registrar ventas
void guardarVenta(Venta v);//funcion guardar venta

void menuClientes();   // funcion clientes
void registrarCliente(); // funcion registrar clientes
void listarClientes();  // funcion lista clientes
void buscarCliente(); // funcion buscar clientes
void guardarCliente(Cliente c);//funcion guardar cliente

void menuReportes();   //funcion reporte




// ----------apartado de guardado t.x.t ----------
void crearCarpeta(void) {
    _mkdir(CARPETA);

}

void rutaArchivo(char *destino, size_t tam) {
    snprintf(destino, tam, "%s/%s", CARPETA, ARCHIVO);
}

void guardarChompa(Chompa c) {
    char ruta[256];
    rutaArchivo(ruta, sizeof(ruta));

    FILE *archivo = fopen(ruta, "a");
    if (archivo == NULL) {
        printf("[ERROR] No se pudo abrir el archivo: %s\n", ruta);
        return;
    }
    fprintf(archivo, "INVENTARIO|%d|%s|%s|%s|%.2f|%d\n",
            c.codigo, c.modelo, c.talla, c.color, c.precio, c.stock);
    fclose(archivo);
}

void guardarVenta(Venta v) {
    char ruta[256];
    rutaArchivo(ruta, sizeof(ruta));

    FILE *archivo = fopen(ruta, "a");
    if (archivo == NULL) {
        printf("[ERROR] No se pudo guardar la venta.\n");
        return;
    }
    fprintf(archivo, "VENTA|%d|%s|%d|%.2f\n",
            v.codigoChompa, v.modelo, v.cantidad, v.totalPagado);
    fclose(archivo);
}

void guardarCliente(Cliente c) {
    char ruta[256];
    rutaArchivo(ruta, sizeof(ruta));

    FILE *archivo = fopen(ruta, "a");
    if (archivo == NULL) {
        printf("[ERROR] No se pudo guardar el cliente.\n");
        return;
    }
    fprintf(archivo, "CLIENTE|%s|%s|%s\n", c.cedula, c.nombre, c.telefono);
    fclose(archivo);
}

//-------------------------------apartado de inventario-------------------------
void menuInventario() {
    int opinv;
    system("cls"); //sistema para borrar pantalla

    do {
        printf("\n         MODULO DE INVENTARIO    \n");
        printf("----------------------------------------\n");
        printf("1. Registrar nueva chompa\n");
        printf("2. Lista de inventario\n");
        printf("3. Buscar Chompa\n");
        printf("4. Volver al menu principal\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        printf("\n"); //salto de linea
        scanf("%d", &opinv);

        switch(opinv) {
            case 1:
                registrarChompa();
                break;
            case 2:
                 listaChompas();
                break;
            case 3:
                 buscarChompa();
                break;
            case 4:
                printf("\nVolviendo al menu principal\n");
                break;

            default:
                printf("\n[ERROR] Opcion no valida.\n");
        }

        if(opinv != 4) {
            printf("\nPresione Enter para continuar...");
            getchar(); // Consume el salto de línea del scanf
            getchar(); // Espera a que presiones Enter
            system("cls"); //sistema para borrar pantalla
        }

    } while(opinv != 4); // El bucle se repite hasta que elijan la opción 3
}



void registrarChompa() {
    printf("\n--- registrarChompa ---\n");
    if (totalChompas >= MAX_CHOMPAS) {
        printf("\n[ERROR] El inventario esta lleno. No se pueden agregar mas chompas.\n");
        return;
    }
    system("cls"); //sistema para borrar pantalla
    printf("\n--- REGISTRAR NUEVA CHOMPA ---\n");

    printf("Ingrese el codigo de la chompa (numero): ");  // Código de la chompa
    scanf("%d", &inventario[totalChompas].codigo);

    getchar();

    printf("Ingrese el modelo : ");// Modelo de la chompa (cuero, rompevientos, etc)
    fgets(inventario[totalChompas].modelo, 50, stdin); // lee el dato ingresado total con espacios incluidos

    inventario[totalChompas].modelo[strcspn(inventario[totalChompas].modelo, "\n")] = 0;

    printf("Ingrese la talla : ");   // s: smol  m: medium l: large
    scanf("%s", inventario[totalChompas].talla);

    printf("Ingrese el color: ");
    scanf("%s", inventario[totalChompas].color);

    printf("Ingrese el precio unitario: ");
    scanf("%f", &inventario[totalChompas].precio);

    printf("Ingrese el stock inicial: ");
    scanf("%d", &inventario[totalChompas].stock);

    totalChompas++; //Contador de chompas

    printf("\n Chompa registrada con exito\n");

}

void listaChompas() {
    printf("\n--- LISTA DE INVENTARIO ---\n");

    if (totalChompas == 0) {
        printf("El inventario esta vacio. Registre una chompa primero.\n");
        return;
    }

    printf("%-10s %-25s %-10s %-15s %-10s %-10s\n", "CODIGO", "MODELO", "TALLA", "COLOR", "PRECIO", "STOCK"); //encabezados de la tabla
    printf("--------------------------------------------------------------------------------\n");

    for (int i = 0; i < totalChompas; i++) {    // Recorremos el arreglo e imprimimos cada chompa
        printf("%-10d %-25s %-10s %-15s %-10.2f %-10d\n",
               inventario[i].codigo,
               inventario[i].modelo,
               inventario[i].talla,
               inventario[i].color,
               inventario[i].precio,
               inventario[i].stock);
    }
    printf("--------------------------------------------------------------------------------\n");
    printf("Total de modelos registrados: %d\n", totalChompas);
}

void buscarChompa() {
    int codigoBuscar;
    int encontrada = 0; // Bandera para saber si la encontramos

    system("cls"); //sistema para borrar pantalla
    printf("\n--- BUSCAR CHOMPA ---\n");

    if (totalChompas == 0) {
        printf("El inventario esta vacio.\n");
        return;
    }

    printf("Ingrese el codigo de la chompa a buscar: ");
    scanf("%d", &codigoBuscar);

    for (int i = 0; i < totalChompas; i++) {  // Recorremos el arreglo buscando el código
        if (inventario[i].codigo == codigoBuscar) {
            printf("\n--Chompa encontrad--\n");
            printf("Codigo: %d\n", inventario[i].codigo);
            printf("Modelo: %s\n", inventario[i].modelo);
            printf("Talla: %s\n", inventario[i].talla);
            printf("Color: %s\n", inventario[i].color);
            printf("Precio: %.2f\n", inventario[i].precio);
            printf("Stock disponible: %d\n", inventario[i].stock);
            encontrada = 1;  // Marcamos que sí la encontramos
            break; // Rompemos el ciclo porque ya la encontramos
        }
    }

    if (encontrada == 0) {
        printf("\n[AVISO] No se encontro ninguna chompa con el codigo %d.\n", codigoBuscar);
    }
}


//------------------------------------------ apartado de ventas-------------------------------
void menuVentas() {
    getchar();
    getchar();
    system("cls"); //sistema para borrar pantalla

     int opVentas;

    do {
        printf("----------------------------------------\n");
        printf("\n--- MODULO DE VENTAS ---\n");
        printf("----------------------------------------\n");
        printf("1. Registrar nueva venta\n");
        printf("2. Volver al menu principal\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        printf("\n"); //salto de linea
        scanf("%d", &opVentas);

        switch(opVentas) {
            case 1:
                registrarVenta();
                break;
            case 2:
                printf("\nVolviendo al menu principal...\n");
                break;
            default:
                printf("\n[ERROR] Opcion no valida.\n");
        }

        if(opVentas != 2) {
            printf("\nPresione Enter para continuar...");
            getchar(); getchar();
        }
    } while(opVentas != 2);
}

void registrarVenta() {
    int codigoBuscar;
    int cantidad;
    int encontrada = -1; // Guardaremos la posición de la chompa
    system("cls"); //sistema para borrar pantalla

    printf("\n--- REGISTRAR NUEVA VENTA ---\n");

    if (totalChompas == 0) {
        printf("[ERROR] No hay chompas en el inventario. Registre productos primero.\n");
        return;
    }

    printf("Ingrese el codigo de la chompa a vender: ");
    scanf("%d", &codigoBuscar);

    for (int i = 0; i < totalChompas; i++) {  // Buscamos la chompa en el inventario
        if (inventario[i].codigo == codigoBuscar) {
            encontrada = i; // Guardamos la posición en el arreglo
            break;
        }
    }


    if (encontrada == -1) { //Si no la encontramos, mensaaje de error
        printf("\n[ERROR] No existe una chompa con el codigo %d.\n", codigoBuscar);
        return;
    }


    printf("\nChompa seleccionada: %s (Talla %s)\n", inventario[encontrada].modelo, inventario[encontrada].talla);  //datos de la chompa encontrada
    printf("Precio unitario: %.2f\n", inventario[encontrada].precio);
    printf("Stock disponible: %d\n", inventario[encontrada].stock);

    printf("\nIngrese la cantidad a vender: "); //Cantidad a vender
    scanf("%d", &cantidad);

    if (cantidad <= 0) {    // Validación de datos no vender cantidades negativas o cero
        printf("\n[ERROR] La cantidad debe ser mayor a 0\n");
        return;
    }

    if (cantidad > inventario[encontrada].stock) {  //Verificamos si hay stock suficiente
        printf("\n[ERROR] Stock insuficiente. Solo hay %d unidades disponibles.\n", inventario[encontrada].stock);
        return;
    }

    float totalPagar = cantidad * inventario[encontrada].precio; //Calculo del total

    inventario[encontrada].stock -= cantidad;  //Descontamos el stock y guardamos la venta en el historial

    historialVentas[totalVentas].codigoChompa = inventario[encontrada].codigo;
    strcpy(historialVentas[totalVentas].modelo, inventario[encontrada].modelo);
    historialVentas[totalVentas].cantidad = cantidad;
    historialVentas[totalVentas].totalPagado = totalPagar;
    totalVentas++;
    printf("\n"); //salto de linea


    // tabla resumen de la venta
    printf("       VENTA REALIZADA CON EXITO\n");
    printf("-----------------------------------------\n");
    printf("Producto: %s\n", inventario[encontrada].modelo);
    printf("Cantidad: %d\n", cantidad);
    printf("Total a pagar: %.2f\n", totalPagar);
    printf("Stock restante: %d\n", inventario[encontrada].stock);
    printf("----------------------------------------\n");

}



//----------------------------------------apartado clientes---------------------------------
void menuClientes() {
    int opcli;

    do {
        printf("----------------------------------------\n");
        printf("\n--- MODULO DE CLIENTES ---\n");
        printf("----------------------------------------\n");
        printf("1. Registro nuevo cliente\n");
        printf("2. Lista de clientes\n");
        printf("3. Buscar cliente\n");
        printf("4. Volver al menu principal\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        printf("\n"); //salto de linea
        scanf("%d", &opcli);

        switch(opcli) {
            case 1:
                registrarCliente();
                break;
            case 2:
                listarClientes();
                break;
            case 3:
                buscarCliente();
                break;
            case 4:
                printf("\nRegresando al menu principal...\n");
                break;
            default:
                printf("\nOpcion no valida.\n");
        }

        if(opcli != 4) {
            printf("\nPresione Enter para continuar...");
            getchar();
            getchar();
            system("cls"); //sistema para borrar pantalla
        }
    } while(opcli != 4);
}


void registrarCliente() {  //funcion registrar cliente
    if (totalClientes >= MAX_CLIENTES) {
        printf("\n[ERROR] La lista esta llena.\n");
        return;
    }

    printf("\n--- REGISTRAR NUEVO CLIENTE ---\n");

    printf("Ingrese la cedula: ");
    scanf("%s", listaClientes[totalClientes].cedula);

    getchar(); // Limpiamos el buffer

    printf("Ingrese el nombre completo: ");
    fgets(listaClientes[totalClientes].nombre, 60, stdin);
    listaClientes[totalClientes].nombre[strcspn(listaClientes[totalClientes].nombre, "\n")] = 0;

    printf("Ingrese el telefono: ");
    scanf("%s", listaClientes[totalClientes].telefono);

    totalClientes++;
    printf("\nCliente registrado con exito\n");
}

void listarClientes() { //funcion lista de clientes
    printf("\n--- LISTA DE CLIENTES ---\n");

    if (totalClientes == 0) {
        printf("No hay clientes registrados aun.\n");
        return;
    }

    printf("%-15s %-30s %-15s\n", "CEDULA", "NOMBRE", "TELEFONO");
    printf("------------------------------------------------------\n");

    for (int i = 0; i < totalClientes; i++) {
        printf("%-15s %-30s %-15s\n",
               listaClientes[i].cedula,
               listaClientes[i].nombre,
               listaClientes[i].telefono);
    }
    printf("------------------------------------------------------\n");
    printf("Total de clientes: %d\n", totalClientes);
}


void buscarCliente() { //funcion buscar cliente
    char cedulaBuscar[15];
    int encontrado = 0;

    printf("\n--- BUSCAR CLIENTE ---\n");

    if (totalClientes == 0) {
        printf("No hay clientes registrados.\n");
        return;
    }

    printf("Ingrese la cedula a buscar: ");
    scanf("%s", cedulaBuscar);

    for (int i = 0; i < totalClientes; i++) {
        // strcmp compara dos textos. Devuelve 0 si son iguales
        if (strcmp(listaClientes[i].cedula, cedulaBuscar) == 0) {
            printf("\n¡Cliente encontrado!\n");
            printf("Cedula: %s\n", listaClientes[i].cedula);
            printf("Nombre: %s\n", listaClientes[i].nombre);
            printf("Telefono: %s\n", listaClientes[i].telefono);
            encontrado = 1;
            break;
        }
    }

    if (encontrado == 0) {
        printf("\n[AVISO] No se encontro ningun cliente con la cedula %s.\n", cedulaBuscar);
    }
}


//--------------------------------------apartado reporte---------------------------------
void menuReportes() {

    printf("----------------------------------------\n");
    printf("\n--- MODULO DE REPORTES ---\n");
    printf("----------------------------------------\n");
    printf("Total chompas registradas : %d\n", totalChompas);
    printf("Total ventas realizadas   : %d\n", totalVentas);
    printf("Total clientes registrados: %d\n", totalClientes);

    float ingresos = 0;
    for (int i = 0; i < totalVentas; i++) {
        ingresos += historialVentas[i].totalPagado;
    }
    printf("Ingresos totales          : %.2f\n", ingresos);
    printf("Archivo de datos: %s/%s\n", CARPETA, ARCHIVO);
}



// -----------------------------------------apartado de funcion principal---------------------------
int main() { //funcion principal
    int op;
    crearCarpeta();


    do {


        printf("----------------------------------------\n");
        printf("    SISTEMA DE GESTION S.M. IMPORT\n");          //Menu de inicio
        printf("----------------------------------------\n");
        printf("1. Modulo de Inventario (Chompas)\n");
        printf("2. Modulo de Clientes\n");
        printf("3. Modulo de Ventas\n");
        printf("4. Modulo de Reportes\n");
        printf("5. Salir\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion (1-5): ");
        printf("\n"); //salto de linea

        scanf("%d", &op);  // Leer la opción del usuario

        switch(op) {      // Obsiones del programa
            case 1:
                menuInventario();
                break;
            case 2:
                menuClientes();
                break;
            case 3:
                menuVentas();
                break;
            case 4:
                menuReportes();
                break;
            case 5:
                printf("\nSaliendo del sistema...\n");
                break;

            default:
                printf("\n[ERROR] Opcion no valida. Por favor, ingrese un numero del 1 al 5.\n");   //Validación de opción incorrecta
        }


        if(op != 5) {  // Pausa para que el usuario pueda leer el mensaje antes de volver al menú
            printf("\nPresione Enter para continuar...");
            getchar(); // Consume el salto de línea del scanf
            getchar(); // Espera a que presiones Enter
            system("cls"); //sistema para borrar pantalla

        }

    } while(op != 5); // El bucle se repite hasta que elijan la opción 5

    return 0;
}
