//Programa de SM. IMPORT//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define MAX_CHOMPAS 10
#define MAX_VENTAS 10
#define MAX_CLIENTES 10
#define CARPETA "S.M_IMPORT"
#define ARCHIVO "registro.txt"
#define ARCHIVO_INV  "S.M_IMPORT/inventario.txt"
#define ARCHIVO_CLI  "S.M_IMPORT/clientes.txt"
#define ARCHIVO_VEN "S.M_IMPORT/ventas.txt"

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
void reporteVentasTotales(); //funcion report de ventas totales
void alertaStockBajo(); //funcion report de stock

int leerEntero();//funcion validacion de datos

void guardarInventario(); //funcion guardar inventario
void cargarInventario();  //funcion cargar inventario
void guardarClientes();  //funcion guardar cleintes
void cargarClientes();  //funcion cargar clientes
void guardarVentas();  //funcion guardar ventas
void cargarVentas();  //funcion cargar ventas

// ----------apartado de guardado t.x.t ----------
void guardarInventario() {
    FILE *archivo = fopen("S.M_IMPORT/inventario.txt", "w");
    if (!archivo) {
    printf("\n[ERROR] No se pudo crear inventario.txt\n");
    return;
    }
    fprintf(archivo, "%d\n", totalChompas);
    for (int i = 0; i < totalChompas; i++) {
        fprintf(archivo, "%d\n%s\n%s\n%s\n%.2f\n%d\n",
            inventario[i].codigo, inventario[i].modelo,
            inventario[i].talla, inventario[i].color,
            inventario[i].precio, inventario[i].stock);
    }
    fclose(archivo);
    printf("\n[OK] Inventario guardado.\n");
}

void cargarInventario() {
    FILE *archivo = fopen(ARCHIVO_INV, "r");
    if (!archivo)
    return;
    if (fscanf(archivo, "%d\n", &totalChompas) != 1) {
    totalChompas = 0; fclose(archivo);
    return;
    }
    for (int i = 0; i < totalChompas; i++) {
        fscanf(archivo, "%d\n", &inventario[i].codigo);
        fgets(inventario[i].modelo, 50, archivo);
        inventario[i].modelo[strcspn(inventario[i].modelo, "\n")] = 0;
        fscanf(archivo, "%s\n", inventario[i].talla);
        fscanf(archivo, "%s\n", inventario[i].color);
        fscanf(archivo, "%f\n", &inventario[i].precio);
        fscanf(archivo, "%d\n", &inventario[i].stock);
    }
    fclose(archivo);
}


void guardarClientes() {
    FILE *archivo = fopen(ARCHIVO_CLI, "w");
    if (!archivo) {
    printf("\n[ERROR] No se pudo crear clientes.txt\n");
    return;
    }
    fprintf(archivo, "%d\n", totalClientes);
    for (int i = 0; i < totalClientes; i++) {
        fprintf(archivo, "%s\n%s\n%s\n",
            listaClientes[i].cedula, listaClientes[i].nombre, listaClientes[i].telefono);
    }
    fclose(archivo);
    printf("\n[OK] Clientes guardados.\n");
}

void cargarClientes() {
    FILE *archivo = fopen(ARCHIVO_CLI, "r");
    if (!archivo) return;
    if (fscanf(archivo, "%d\n", &totalClientes) != 1) {
    totalClientes = 0; fclose(archivo);
    return;
    }
    for (int i = 0; i < totalClientes; i++) {
        fscanf(archivo, "%s\n", listaClientes[i].cedula);
        fgets(listaClientes[i].nombre, 60, archivo);
        listaClientes[i].nombre[strcspn(listaClientes[i].nombre, "\n")] = 0;
        fscanf(archivo, "%s\n", listaClientes[i].telefono);
    }
    fclose(archivo);
}

void guardarVentas() {
    FILE *archivo = fopen(ARCHIVO_VEN, "w");

    if (archivo == NULL) {
        printf("\n[ERROR] No se pudo crear el archivo de ventas.\n");
        return;
    }


    fprintf(archivo, "%d\n", totalVentas); // Primero escribimos cuántas ventas hay

    // Luego cada venta, un dato por línea
    for (int i = 0; i < totalVentas; i++) {
        fprintf(archivo, "%d\n", historialVentas[i].codigoChompa);
        fprintf(archivo, "%s\n", historialVentas[i].modelo);
        fprintf(archivo, "%d\n", historialVentas[i].cantidad);
        fprintf(archivo, "%.2f\n", historialVentas[i].totalPagado);
    }

    fclose(archivo);
}

void cargarVentas() {
    FILE *archivo = fopen(ARCHIVO_VEN, "r");

    if (archivo == NULL) {
        return; // No existe todavía, no hay ventas guardadas
    }

    if (fscanf(archivo, "%d\n", &totalVentas) != 1) {
        totalVentas = 0;
        fclose(archivo);
        return;
    }

    for (int i = 0; i < totalVentas; i++) {
        fscanf(archivo, "%d\n", &historialVentas[i].codigoChompa);
        fgets(historialVentas[i].modelo, 50, archivo);
        historialVentas[i].modelo[strcspn(historialVentas[i].modelo, "\n")] = 0;
        fscanf(archivo, "%d\n", &historialVentas[i].cantidad);
        fscanf(archivo, "%f\n", &historialVentas[i].totalPagado);
    }

    fclose(archivo);
}

//---------apartado de validacion de datos-----------
int leerEntero() {
    int numero;
    char extra; // Variable para detectar si sobraron caracteres (letras)

    while (scanf("%d%c", &numero, &extra) != 2 || extra != '\n') {
        printf("[ERROR] Ingrese solo numeros. Intente de nuevo: ");

        while (getchar() != '\n');
    }
    return numero;
}

//-------------------------------apartado de inventario-------------------------
void menuInventario() {
    int opinv;
    system("cls"); //sistema para borrar pantalla

    do {
        printf("----------------------------------------");
        printf("\n         MODULO DE INVENTARIO    \n");
        printf("----------------------------------------\n");
        printf("1. Registrar nueva chompa\n");
        printf("2. Lista de inventario\n");
        printf("3. Buscar Chompa\n");
        printf("4. Volver al menu principal\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        printf("\n"); //salto de linea
        opinv = leerEntero();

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
            getchar(); // Espera a que presiones Enter
            system("cls"); //sistema para borrar pantalla
        }

    } while(opinv != 4); // El bucle se repite hasta que elijan la opción 3
}



void registrarChompa() {
    FILE *archivo;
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
    guardarInventario();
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
    system("cls"); //sistema para borrar pantalla

     int opven;

    do {
        printf("----------------------------------------");
        printf("\n--- MODULO DE VENTAS ---\n");
        printf("----------------------------------------\n");
        printf("1. Registrar nueva venta\n");
        printf("2. Volver al menu principal\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        printf("\n"); //salto de linea
        opven = leerEntero();

        switch(opven) {
            case 1:
                registrarVenta();
                break;
            case 2:
                printf("\nVolviendo al menu principal...\n");
                break;
            default:
                printf("\n[ERROR] Opcion no valida.\n");
        }

        if(opven != 2) {
            printf("\nPresione Enter para continuar...");
            getchar(); // Espera a que presiones Enter
            system("cls"); //sistema para borrar pantalla
        }
    } while(opven != 2);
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
    guardarVentas();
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
    system("cls"); //sistema para borrar pantalla

    do {
        printf("----------------------------------------");
        printf("\n         MODULO DE CLIENTES          \n");
        printf("----------------------------------------\n");
        printf("1. Registro nuevo cliente\n");
        printf("2. Lista de clientes\n");
        printf("3. Buscar cliente\n");
        printf("4. Volver al menu principal\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        printf("\n"); //salto de linea
        opcli = leerEntero();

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
    guardarClientes();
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
  system("cls"); //sistema para borrar pantalla
  int oprep;

    do {
        printf("----------------------------------------");
        printf("\n        MODULO DE REPORTES               \n");
        printf("1. Reporte total de ventas \n");
        printf("2. Reporte de stock bajo (menos de 5 unidades)\n");
        printf("3. Volver al menu principal\n");
        printf("----------------------------------------\n");
        printf("Seleccione una opcion: ");
        oprep = leerEntero();

        switch(oprep) {
            case 1:
                reporteVentasTotales();
                break;
            case 2:
                alertaStockBajo();
                break;
            case 3:
                printf("\nVolviendo al menu principal...\n");
                break;
            default:
                printf("\n[ERROR] Opcion no valida.\n");
        }

        if(oprep != 3) {
            printf("\nPresione Enter para continuar...");
            getchar(); // Espera a que presiones Enter
            system("cls"); //sistema para borrar pantalla
        }
    } while(oprep != 3);
}

void reporteVentasTotales() {
    float ingresoTotal = 0;
    int chompasVendidas = 0;

    printf("\n--- REPORTE GENERAL DE VENTAS ---\n");

    if (totalVentas == 0) {
        printf("No se han registrado ventas todavia.\n");
        return;
    }

    // Encabezados de la tabla
    printf("%-10s %-25s %-10s %-15s\n", "CODIGO", "MODELO", "CANT.", "TOTAL PAGADO");
    printf("------------------------------------------------------------\n");

    // Recorremos el historial de ventas
    for (int i = 0; i < totalVentas; i++) {
        printf("%-10d %-25s %-10d S/ %-12.2f\n",
               historialVentas[i].codigoChompa,
               historialVentas[i].modelo,
               historialVentas[i].cantidad,
               historialVentas[i].totalPagado);

        ingresoTotal += historialVentas[i].totalPagado; // Sumamos el dinero
        chompasVendidas += historialVentas[i].cantidad; // Sumamos las unidades
    }

    printf("------------------------------------------------------------\n");
    printf("TOTAL DE TRANSACCIONES: %d\n", totalVentas);
    printf("TOTAL DE CHOMPAS VENDIDAS: %d unidades\n", chompasVendidas);
    printf("INGRESOS TOTALES: S/ %.2f\n", ingresoTotal);
    printf("-------------------------------------------------------------\n");
}


void alertaStockBajo() { //funcion de stokc bajo
    int hayAlerta = 0; // Bandera para saber si hay productos con poco stock

    printf("\n--- ALERTA DE STOCK BAJO (Menos de 5 unidades) ---\n");

    if (totalChompas == 0) {
        printf("El inventario esta vacio.\n");
        return;
    }

    printf("%-10s %-25s %-10s %-10s\n", "CODIGO", "MODELO", "TALLA", "STOCK");
    printf("------------------------------------------------------\n");

    for (int i = 0; i < totalChompas; i++) {
        // Evaluamos si el stock es menor a 5
        if (inventario[i].stock < 5) {
            printf("%-10d %-25s %-10s %-10d\n",
                   inventario[i].codigo,
                   inventario[i].modelo,
                   inventario[i].talla,
                   inventario[i].stock);
            hayAlerta = 1;
        }
    }

    if (hayAlerta == 0) {
        printf("No hay chompas con stock bajo.\n");
    } else {
        printf("\nConsidere reabastecer estos modelos pronto.\n");
    }
    printf("------------------------------------------------------\n");
}


// -----------------------------------------apartado de funcion principal---------------------------
int main() { //funcion principal

    mkdir(CARPETA);
    cargarInventario();
    cargarClientes();
    cargarVentas();
    int op;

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

        op = leerEntero(); // Leer la opción del usuario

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
                printf("\nGuardando datos...\n");
                guardarInventario();
                guardarClientes();
                guardarVentas();
                printf("\nSaliendo del sistema...\n");
                break;

            default:
                printf("\n[ERROR] Opcion no valida. Por favor, ingrese un numero del 1 al 5.\n");   //Validación de opción incorrecta
        }


        if(op != 5) {  // Pausa para que el usuario pueda leer el mensaje antes de volver al menú
            printf("\nPresione Enter para continuar...");
            getchar(); // Espera a que presiones Enter
            system("cls"); //sistema para borrar pantalla

        }

    } while(op != 5); // El bucle se repite hasta que elijan la opción 5

    return 0;
}
