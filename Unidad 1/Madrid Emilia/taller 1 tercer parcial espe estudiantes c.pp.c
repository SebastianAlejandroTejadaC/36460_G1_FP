#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>

#define CARPETA "ESTUDIANTE_CRUD"
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"
#define CANTIDAD_ESTUDIANTES 3
typedef struct {
    char id[10];
    char apellidos[50];
    char nombres[50];
    char correo[80];
    float notaP1, notaP2, notaP3, promedio;
    char estado[15];
 }Estudiante;

void mostrarMenu(void);
void crearCarpeta(void);
void limpiarBuffer(void);
int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
void registrarEstudiante(void);
void registrarTresEstudiantes(void);

int main(void)
{
    int opcion;

    crearCarpeta();

    do
    {
        mostrarMenu();
        printf("Seleccione una opcion: ");

        if (scanf("%d", &opcion) != 1)
        {
            printf("\nERROR: Ingrese una opcion numerica.\n");
            limpiarBuffer();
            opcion = 0;
        }
        else
        {
            limpiarBuffer();
        }

        switch (opcion)
        {
            case 1:
                registrarTresEstudiantes();
                printf("\nSe proceso el registro de tres estudiantes.\n");
                printf("Regresando al menu principal...\n");
                break;

            case 2:
                printf("\nGracias por utilizar el sistema.\n");
                printf("Programa finalizado.\n");
                break;

            default:
                printf("\nOpcion incorrecta. Seleccione 1 o 2.\n");
        }

    } while (opcion != 2);

    return 0;
}

void mostrarMenu(void)
{
    printf("\n SISTEMA DE REGISTRO ESPE\n");
    printf(" ESTUDIANTES ESPE\n");
    printf(" ESTRUCTURAS Y FUNCIONES PARA ARCHIVOS\n");
    printf(" MENU PRINCIPAL\n");
    printf(" 1. Registrar tres estudiantes\n");
    printf("2. Salir del programa\n");

}
void crearCarpeta(void)
{
    _mkdir(CARPETA);
}

void limpiarBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {

    }
}

int validarID(char id[])
{
    int i;

    if (strlen(id) != 9)
        return 0;

    if (id[0] != 'L' && id[0] != 'l')
        return 0;

    for (i = 1; i < 9; i++)
    {
        if (!isdigit((unsigned char)id[i]))
            return 0;
    }

    id[0] = 'L';
    return 1;
}

int validarCorreo(char correo[])
{
    char dominio[] = "@espe.edu.ec";
    int lc = strlen(correo);
    int ld = strlen(dominio);

    if (lc <= ld)
        return 0;

    return strcmp(correo + lc - ld, dominio) == 0;
}

float ingresarNota(char mensaje[])
{
    float nota;
    int resultado;

    do
    {
        printf("%s", mensaje);
        resultado = scanf("%f", &nota);

        if (resultado != 1)
        {
            printf("ERROR: Ingrese un valor numerico.\n");
            limpiarBuffer();
            nota = -1;
        }
        else
        {
            limpiarBuffer();
            if (nota < 0 || nota > 20)
                printf("ERROR: La nota debe estar entre 0 y 20.\n");
        }

    } while (nota < 0 || nota > 20);

    return nota;
}

void calcularPromedio(Estudiante *e)
{
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0;

    if (e->promedio >= 14)
        strcpy(e->estado, "APROBADO");
    else
        strcpy(e->estado, "NO APROBADO");
}

void registrarEstudiante(void)
{
    FILE *archivo;
    Estudiante e;
    char idIngresado[100];

    printf("\nREGISTRO DE ESTUDIANTE\n");

    do
    {
        printf("Ingrese ID (Ejemplo L00007077): ");
        scanf("%99s", idIngresado);
        limpiarBuffer();

        if (!validarID(idIngresado))
            printf("ERROR: Use una L seguida de ocho digitos.\n");

    } while (!validarID(idIngresado));

    strcpy(e.id, idIngresado);

    printf("Ingrese apellidos: ");
    fgets(e.apellidos, sizeof(e.apellidos), stdin);
    e.apellidos[strcspn(e.apellidos, "\n")] = '\0';

    printf("Ingrese nombres: ");
    fgets(e.nombres, sizeof(e.nombres), stdin);
    e.nombres[strcspn(e.nombres, "\n")] = '\0';

    do
    {
        printf("Ingrese correo institucional: ");
        fgets(e.correo, sizeof(e.correo), stdin);
        e.correo[strcspn(e.correo, "\n")] = '\0';

        if (!validarCorreo(e.correo))
            printf("ERROR: Debe terminar en @espe.edu.ec\n");

    } while (!validarCorreo(e.correo));

    e.notaP1 = ingresarNota("Ingrese Nota P1: ");
    e.notaP2 = ingresarNota("Ingrese Nota P2: ");
    e.notaP3 = ingresarNota("Ingrese Nota P3: ");

    calcularPromedio(&e);

    printf("\n------RESULTADOS ------\n");
    printf("Estudiante: %s %s\n", e.apellidos, e.nombres);
    printf("Promedio: %.2f\n", e.promedio);
    printf("Estado: %s\n", e.estado);

    archivo = fopen(ARCHIVO, "a");

    if (archivo == NULL)
    {
        printf("ERROR: No se pudo abrir el archivo.\n");
        return;
    }

    fprintf(archivo,
            "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n",
            e.id, e.apellidos, e.nombres, e.correo,
            e.notaP1, e.notaP2, e.notaP3, e.promedio, e.estado);

    fclose(archivo);
    printf("Registro guardado correctamente.\n");
}

void registrarTresEstudiantes(void)
{
    int i;

    printf("\nSe registraran exactamente %d estudiantes.\n",
           CANTIDAD_ESTUDIANTES);

    for (i = 1; i <= CANTIDAD_ESTUDIANTES; i++)

 {
        printf("\n******** ESTUDIANTE %d DE %d ********\n",
               i, CANTIDAD_ESTUDIANTES);
        registrarEstudiante();
    }
}

