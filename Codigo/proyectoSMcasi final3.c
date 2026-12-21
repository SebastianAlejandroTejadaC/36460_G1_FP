//Programa de SM. IMPORT//
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define MAX_CHOMPAS 50
#define MAX_VENTAS 50
#define MAX_CLIENTES 50
#define CARPETA "S.M_IMPORT"
#define ARCHIVO "registro.txt"
#define ARCHIVO_INV  "S.M_IMPORT/inventario.txt"
#define ARCHIVO_CLI  "S.M_IMPORT/clientes.txt"
#define ARCHIVO_VEN "S.M_IMPORT/ventas.txt"

typedef struct {
    char codigo[20];
    char modelo[50];
    char talla[10];
    char color[20];
    float precio;
    int stock;
} Chompa;

typedef struct {
    char codigoChompa[20];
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
float leerPrecio(); //funcion validacion de precio

void guardarInventario(); //funcion guardar inventario
void cargarInventario();  //funcion cargar inventario
void guardarClientes();  //funcion guardar cleintes
void cargarClientes();  //funcion cargar clientes
void guardarVentas();  //funcion guardar ventas
void cargarVentas();  //funcion cargar ventas

void pausarPantalla(); //funcion para pausar sin que se borre la pantalla

// ----------apartado de guardado t.x.t ----------
void guardarInventario() {
    FILE *archivo = fopen(ARCHIVO_INV, "w");
    if (!archivo) {
        printf("\n[ERROR] No se pudo crear inventario.txt\n");
        return;
    }
    fprintf(archivo, "%d\n", totalChompas);
    for (int i = 0; i < totalChompas; i++) {
        fprintf(archivo,  "%s|%s|%s|%s|%.2f|%d\n",
            inventario[i].codigo, inventario[i].modelo,
            inventario[i].talla, inventario[i].color,
            inventario[i].precio, inventario[i].stock);
    }
    fclose(archivo);
    printf("\nInventario guardado.\n");
}


void cargarInventario() {
    FILE *archivo = fopen(ARCHIVO_INV, "r");
    int cantidadLeida;

    if (archivo == NULL) return;

    if (fscanf(archivo, "%d", &cantidadLeida) != 1 ||
        cantidadLeida < 0 || cantidadLeida > MAX_CHOMPAS) {
        totalChompas = 0;
        fclose(archivo);
        return;
    }

    totalChompas = cantidadLeida;

    for (int i = 0; i < totalChompas; i++) {
        if (fscanf(archivo, " %19[^|]|%49[^|]|%9[^|]|%19[^|]|%f|%d",
            inventario[i].codigo,
            inventario[i].modelo,
            inventario[i].talla,
            inventario[i].color,
            &inventario[i].precio,
            &inventario[i].stock) != 6) {
            totalChompas = i;
            break;
        }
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
        fprintf(archivo, "%s|%s|%s\n",
            listaClientes[i].cedula, listaClientes[i].nombre, listaClientes[i].telefono);
    }
    fclose(archivo);
    printf("\nClientes guardado.\n");
}

void cargarClientes() {
    FILE *archivo = fopen(ARCHIVO_CLI, "r");
    int cantidadLeida;

    if (archivo == NULL) return;

    if (fscanf(archivo, "%d", &cantidadLeida) != 1 ||
        cantidadLeida < 0 || cantidadLeida > MAX_CLIENTES) {
        totalClientes = 0;
        fclose(archivo);
        return;
    }

    totalClientes = cantidadLeida;

    for (int i = 0; i < totalClientes; i++) {
        if (fscanf(archivo, " %14[^|]|%59[^|]|%14[^\n]",
            listaClientes[i].cedula,
            listaClientes[i].nombre,
            listaClientes[i].telefono) != 3) {
            totalClientes = i;
            break;
        }
    }

    fclose(archivo);
}

void guardarVentas() {
    FILE *archivo = fopen(ARCHIVO_VEN, "w");

    if (archivo == NULL) {
        printf("\n[ERROR] No se pudo crear el archivo de ventas.\n");
        return;
    }

    fprintf(archivo, "%d\n", totalVentas);

    for (int i = 0; i < totalVentas; i++) {
        fprintf(archivo, "%s|%s|%d|%.2f\n",
            historialVentas[i].codigoChompa,
            historialVentas[i].modelo,
            historialVentas[i].cantidad,
            historialVentas[i].totalPagado);
    }

    fclose(archivo);
}

void cargarVentas() {
    FILE *archivo = fopen(ARCHIVO_VEN, "r");
    int cantidadLeida;

    if (archivo == NULL) return;

    if (fscanf(archivo, "%d", &cantidadLeida) != 1 ||
        cantidadLeida < 0 || cantidadLeida > MAX_VENTAS) {
        totalVentas = 0;
        fclose(archivo);
        return;
    }

    totalVentas = cantidadLeida;

    for (int i = 0; i < totalVentas; i++) {
        if (fscanf(archivo, " %19[^|]|%49[^|]|%d|%f",
            historialVentas[i].codigoChompa,
            historialVentas[i].modelo,
            &historialVentas[i].cantidad,
            &historialVentas[i].totalPagado) != 4) {
            totalVentas = i;
            break;
        }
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

float leerPrecio() {
    float precio;
    char extra;

    while (scanf("%f%c", &precio, &extra) != 2 ||
           extra != '\n' || !(precio > 0)) {
        printf("[ERROR] Ingrese un precio mayor a 0: ");
        while (getchar() != '\n' && !feof(stdin));
    }

    return precio;
}

// ---------- FUNCION PARA PAUSAR SIN BORRAR LA PANTALLA ----------
void pausarPantalla() {
    printf("\nPresione Enter para continuar...");
    // Limpiamos el buffer por si quedaron sobrantes del scanf anterior
    int c;
    while ((c = getchar()) != '\n' && c != EOF); // descarta todo hasta el salto de linea
    getchar(); // ahora si espera al Enter del usuario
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
            pausarPantalla(); // <-- pausa corregida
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

    printf("Ingrese el codigo de la chompa (letras y numeros): ");
    scanf("%19s", inventario[totalChompas].codigo);
    getchar();

    printf("Ingrese el modelo : ");// Modelo de la chompa (cuero, rompevientos, etc)
    fgets(inventario[totalChompas].modelo, 50, stdin); // lee el dato ingresado total con espacios incluidos

    inventario[totalChompas].modelo[strcspn(inventario[totalChompas].modelo, "\n")] = 0;

    printf("Ingrese la talla : ");   // s: smol  m: medium l: large
    scanf("%s", inventario[totalChompas].talla);

    printf("Ingrese el color: ");
    scanf("%s", inventario[totalChompas].color);

    printf("Ingrese el precio unitario: ");
    inventario[totalChompas].precio = leerPrecio();

    printf("Ingrese el stock inicial: ");
    inventario[totalChompas].stock = leerEntero();
    while (inventario[totalChompas].stock <= 0) {
        printf("[ERROR] El stock debe ser un numero entero mayor a 0. Intente de nuevo: ");
        inventario[totalChompas].stock = leerEntero();
    }

    totalChompas++; //Contador de chompas
    guardarInventario();
}

void listaChompas() {
    printf("\n--- LISTA DE INVENTARIO ---\n");

    if (totalChompas == 0) {
        printf("El inventario esta vacio. Registre una chompa primero.\n");
        return;
    }

    printf("%-15s %-25s %-10s %-15s %-10s %-10s\n",
       "CODIGO", "MODELO", "TALLA", "COLOR", "PRECIO", "STOCK");
    printf("------------------------------------------------------------------------------------\n");

    for (int i = 0; i < totalChompas; i++) {
        printf("%-15s %-25s %-10s %-15s %-10.2f %-10d\n",
               inventario[i].codigo,
               inventario[i].modelo,
               inventario[i].talla,
               inventario[i].color,
               inventario[i].precio,
               inventario[i].stock);
    }
    printf("------------------------------------------------------------------------------------\n");
    printf("Total de modelos registrados: %d\n", totalChompas);
}

void buscarChompa() {
    char codigoBuscar[20];
    int encontrada = 0;

    system("cls");
    printf("\n--- BUSCAR CHOMPA ---\n");

    if (totalChompas == 0) {
        printf("El inventario esta vacio.\n");
        return;
    }

    printf("Ingrese el codigo de la chompa a buscar: ");
    scanf("%19s", codigoBuscar);

    for (int i = 0; i < totalChompas; i++) {
        if (strcmp(inventario[i].codigo, codigoBuscar) == 0) {   // strcmp en vez de ==
            printf("\n--Chompa encontrada--\n");
            printf("Codigo: %s\n", inventario[i].codigo);         // %s
            printf("Modelo: %s\n", inventario[i].modelo);
            printf("Talla: %s\n", inventario[i].talla);
            printf("Color: %s\n", inventario[i].color);
            printf("Precio: %.2f\n", inventario[i].precio);
            printf("Stock disponible: %d\n", inventario[i].stock);
            encontrada = 1;
            break;
        }
    }

    if (encontrada == 0) {
        printf("\n[AVISO] No se encontro ninguna chompa con el codigo %s.\n", codigoBuscar);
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
            pausarPantalla(); // <-- pausa corregida
            system("cls"); //sistema para borrar pantalla
        }
    } while(opven != 2);
}

void registrarVenta() {
    char codigoBuscar[20];
    int cantidad;
    int encontrada = -1; // Guardaremos la posición de la chompa

    printf("\n--- REGISTRAR NUEVA VENTA ---\n");

    if (totalVentas >= MAX_VENTAS) {
        printf("[ERROR] El historial de ventas esta lleno.\n");
        return;
    }

    if (totalChompas == 0) {
        printf("[ERROR] No hay chompas en el inventario. Registre productos primero.\n");
        return;
    }

    printf("Ingrese el codigo de la chompa a vender: ");
    scanf("%19s", codigoBuscar);

   for (int i = 0; i < totalChompas; i++) {
        if (strcmp(inventario[i].codigo, codigoBuscar) == 0) {   // strcmp
            encontrada = i;
        }
    }


     if (encontrada == -1) {
        printf("\n[ERROR] No existe una chompa con el codigo %s.\n", codigoBuscar);
        return;
    }


    printf("\nChompa seleccionada: %s (Talla %s)\n", inventario[encontrada].modelo, inventario[encontrada].talla);  //datos de la chompa encontrada
    printf("Precio unitario: %.2f\n", inventario[encontrada].precio);
    printf("Stock disponible: %d\n", inventario[encontrada].stock);

    printf("\nIngrese la cantidad a vender: "); //Cantidad a vender
    cantidad = leerEntero();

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

    strcpy(historialVentas[totalVentas].codigoChompa, inventario[encontrada].codigo);
    strcpy(historialVentas[totalVentas].modelo, inventario[encontrada].modelo);
    historialVentas[totalVentas].cantidad = cantidad;
    historialVentas[totalVentas].totalPagado = totalPagar;
    totalVentas++;
    guardarVentas();
    guardarInventario();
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
            pausarPantalla(); // <-- pausa corregida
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
            printf("\nCliente encontrado\n");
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
  system("cls");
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
            pausarPantalla();
            system("cls");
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
    printf("%-15s %-25s %-10s %-15s\n", "CODIGO", "MODELO", "CANT.", "TOTAL PAGADO");
    printf("----------------------------------------------------------------\n");

    for (int i = 0; i < totalVentas; i++) {
        printf("%-15s %-25s %-10d S/ %-12.2f\n",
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

    printf("%-15s %-25s %-10s %-10s\n", "CODIGO", "MODELO", "TALLA", "STOCK");
    printf("----------------------------------------------------------\n");

    for (int i = 0; i < totalChompas; i++) {
        if (inventario[i].stock < 5) {
            printf("%-15s %-25s %-10s %-10d\n",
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


        if(op != 5) {
            pausarPantalla();
            system("cls"); //sistema para borrar pantalla

        }

    } while(op != 5); // El bucle se repite hasta que elijan la opción 5

    return 0;
}
