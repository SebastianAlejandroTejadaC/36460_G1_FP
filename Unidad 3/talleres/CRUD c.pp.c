//RF_SEBASTIANTEJADA_ESPE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <direct.h>
#define CARPETA "ESTUDIANTE_CRUD"
#define ARCHIVO "ESTUDIANTE_CRUD/ESTUDIANTE CRUD.txt"
#define MAX_ESTUDIANTES 100

// ----------------------declaraciones de estructuras---------------------- 
typedef struct{
char id[10];
char apellidos[50];
char nombres[50];
char correo[80];
float notaP1;
float notaP2;
float notaP3;
float promedio;
char estado[15];
} Estudiante;

// ----------------------declaracion de funciones---------------------- 
void crearCarpeta(void);
void limpiarBuffer(void);
int validarID(char id[]);
int validarCorreo(char correo[]);
float ingresarNota(char mensaje[]);
void calcularPromedio(Estudiante *e);
void registrarEstudiante(void);
void listarestudiantes(void);
void mostrarMenu(void);
int cargarEstudiantes(Estudiante lista[], int max);
void modificarestudiantes(void);
void eliminarestudiantes(void);
void guardarEstudiantes(Estudiante lista[], int total);

// ----------------------funcion principal---------------------- 
int main(void){
   int opcion;
   crearCarpeta();
  do{
    mostrarMenu();
    scanf("%d", &opcion);
    limpiarBuffer();
  switch (opcion){
  case 1:
  registrarEstudiante();
  break;
  case 2:
  listarestudiantes();
  break;
  case 3:
  modificarestudiantes();
  break;
  case 4:
  eliminarestudiantes();
  break;
  case 5:
  printf("\nSaliendo del sistema...\n");
  break;
  default:
  printf("\n[ERROR] Opcion no valida. Ingrese un numero del 1 al 5.\n");
  }
  
  if (opcion != 5){
  printf("\nPresione Enter para continuar...");
  getchar();
  }
 } 
 while (opcion != 5);
 return 0;
} 

// ----------------------menu---------------------- 
void mostrarMenu(void){
    printf("\n========================================\n");
    printf(" ESTUDIANTES ESPE\n");
    printf("========================================\n");
    printf("1. Registrar estudiante\n");
    printf("2. Lista de estudiantes\n");
    printf("3. Modificar datos\n");
    printf("4. Eliminar estudiante\n");
    printf("5. Salir\n");
    printf("----------------------------------------\n");
    printf("Seleccione una opcion (1-5): ");
}

// ----------------------modificar estudiantes---------------------- 
void modificarestudiantes(void){

    Estudiante lista[MAX_ESTUDIANTES];
    int total;
    int i;
    int encontrado = 0;
    char id[10];

    printf("\n--- EDITAR ESTUDIANTE ---\n");

    total = cargarEstudiantes(lista, MAX_ESTUDIANTES);

    if (total == 0)
    {
        printf("No hay estudiantes registrados.\n");
        return;
    }

    printf("Ingrese el ID del estudiante: ");
    scanf("%9s", id);
    limpiarBuffer();

    for (i = 0; i < total; i++)
    {
        if (strcmp(lista[i].id, id) == 0)
        {
            encontrado = 1;

            printf("\nEstudiante encontrado.\n");

            printf("Nuevos apellidos: ");
            fgets(lista[i].apellidos, sizeof(lista[i].apellidos), stdin);
            lista[i].apellidos[strcspn(lista[i].apellidos, "\n")] = '\0';

            printf("Nuevos nombres: ");
            fgets(lista[i].nombres, sizeof(lista[i].nombres), stdin);
            lista[i].nombres[strcspn(lista[i].nombres, "\n")] = '\0';

            do
            {
                printf("Nuevo correo institucional: ");
                fgets(lista[i].correo, sizeof(lista[i].correo), stdin);
                lista[i].correo[strcspn(lista[i].correo, "\n")] = '\0';

                if (!validarCorreo(lista[i].correo))
                    printf("ERROR: El correo debe terminar en @espe.edu.ec\n");

            } while (!validarCorreo(lista[i].correo));

            lista[i].notaP1 = ingresarNota("Nueva Nota P1: ");
            lista[i].notaP2 = ingresarNota("Nueva Nota P2: ");
            lista[i].notaP3 = ingresarNota("Nueva Nota P3: ");

            calcularPromedio(&lista[i]);

            guardarEstudiantes(lista, total);

            printf("\nEstudiante actualizado correctamente.\n");
            printf("Nuevo promedio: %.2f\n", lista[i].promedio);
            printf("Nuevo estado: %s\n", lista[i].estado);

            break;
        }
    }

    if (encontrado == 0)
    {
        printf("\nNo se encontro un estudiante con ese ID.\n");
    }
}

// ----------------------eliminar estudiantes---------------------- 
void eliminarestudiantes(void){
    Estudiante lista[MAX_ESTUDIANTES]; 
    int total; 
    int i; 
    int j; 
    int encontrado = 0;  
    char id[10]; 
 
    printf("\n--- ELIMINAR ESTUDIANTE ---\n"); 
 
    total = cargarEstudiantes(lista, MAX_ESTUDIANTES); 
 
    if (total == 0) 
    { 
        printf("No hay estudiantes registrados.\n"); 
        return; 
    } 
 
    printf("Ingrese el ID del estudiante: "); 
    scanf("%9s", id); 
    limpiarBuffer(); 
 
    for (i = 0; i < total; i++) 
    { 
        if (strcmp(lista[i].id, id) == 0) 
        {  
            encontrado = 1; 
 
            printf("\nEstudiante encontrado: %s %s\n", 
                   lista[i].nombres, 
                   lista[i].apellidos); 
 
            for (j = i; j < total - 1; j++) 
            { 
                lista[j] = lista[j + 1]; 
            } 
 
            total--;
 
            guardarEstudiantes(lista, total);
            
            printf("\nEstudiante eliminado correctamente.\n");
    
            break;
        }
        
    }
    
    if (encontrado == 0)
    {
        printf("\nNo se encontro un estudiante con ese ID.\n");
    }
    
}

// ----------------------crear carpeta---------------------- 
void crearCarpeta(void){
_mkdir(CARPETA);

}

// ----------------------limpiar buffer---------------------- 
void limpiarBuffer(void){
int c;
while ((c = getchar()) != '\n' && c != EOF) { }

}

// ----------------------validacion id---------------------- 
int validarID(char id[]){
   int i;
   if (strlen(id) != 9)
   return 0;
   if (id[0] != 'L' && id[0] != 'l')
   return 0;

   for (i = 1; i < 9; i++){
   if (!isdigit(id[i]))
   return 0;
   }
  
  id[0] = 'L';
  return 1;
}

// ----------------------validacion de correo---------------------- 
int validarCorreo(char correo[]){
   char dominio[] = "@espe.edu.ec";
   int lc = strlen(correo);
   int ld = strlen(dominio);
   if (lc <= ld)
   return 0;
   return strcmp(correo + lc - ld, dominio) == 0;
} 
 
// ----------------------ingreso notas----------------------  
float ingresarNota(char mensaje[]){
     float nota;
  do{
    printf("%s", mensaje);
    scanf("%f", &nota);
    limpiarBuffer();
    if (nota < 0 || nota > 20)
    printf("ERROR: La nota debe estar entre 0 y 20.\n");
    } 
   while (nota < 0 || nota > 20);
   return nota;
} 
 
// ----------------------promedio estudiantes---------------------- 
void calcularPromedio(Estudiante *e){
    e->promedio = (e->notaP1 + e->notaP2 + e->notaP3) / 3.0;
    if (e->promedio >= 14)
    strcpy(e->estado, "APROBADO");
   else
   strcpy(e->estado, "NO APROBADO");
} 
 
// ----------------------registro estudiantes---------------------- 
void registrarEstudiante(void){
     FILE *archivo;
     Estudiante e;
     printf("\n--- REGISTRO DE ESTUDIANTE ---\n");
     do{
            
    printf("Ingrese ID (Ej. L00007077): ");
    scanf("%9s", e.id);
    limpiarBuffer();
    if (!validarID(e.id))
    printf("ERROR: Formato de ID incorrecto.\n");
    } 
    while (!validarID(e.id));
    printf("Ingrese apellidos: ");
    fgets(e.apellidos, sizeof(e.apellidos), stdin);
    e.apellidos[strcspn(e.apellidos, "\n")] = '\0';
    printf("Ingrese nombres: ");
    fgets(e.nombres, sizeof(e.nombres), stdin);
    e.nombres[strcspn(e.nombres, "\n")] = '\0';
   do{
        
   printf("Ingrese correo institucional: ");
   fgets(e.correo, sizeof(e.correo), stdin);
   e.correo[strcspn(e.correo, "\n")] = '\0';
   if (!validarCorreo(e.correo))
   printf("ERROR: El correo debe terminar en @espe.edu.ec\n");
   } 
   while (!validarCorreo(e.correo));
   e.notaP1 = ingresarNota("Ingrese Nota P1: ");
   e.notaP2 = ingresarNota("Ingrese Nota P2: ");
   e.notaP3 = ingresarNota("Ingrese Nota P3: ");
   calcularPromedio(&e);
   printf("\nPromedio: %.2f\n", e.promedio);
   printf("Estado : %s\n", e.estado);
   archivo = fopen(ARCHIVO, "a");
   
   if (archivo == NULL){
   printf("ERROR: No se pudo abrir el archivo.\n");
   return;
   }
   
    fprintf(archivo, 
    "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n", 
    e.id, 
    e.apellidos, 
    e.nombres, 
    e.correo, 
    e.notaP1, 
    e.notaP2, 
    e.notaP3, 
    e.promedio,
    e.estado); 
    fclose(archivo); 
     printf("Registro guardado correctamente.\n"); 
} 

void guardarEstudiantes(Estudiante lista[], int total){
    FILE *archivo; 
    int i; 
 
    archivo = fopen(ARCHIVO, "w"); 
 
    if (archivo == NULL) { 
        printf("ERROR: No se pudo guardar el archivo.\n"); 
        return; 
    } 
 
    for (i = 0; i < total; i++) {
        fprintf(archivo, 
        "%s|%s|%s|%s|%.2f|%.2f|%.2f|%.2f|%s\n", 
        lista[i].id, 
        lista[i].apellidos, 
        lista[i].nombres, 
        lista[i].correo, 
        lista[i].notaP1, 
        lista[i].notaP2, 
        lista[i].notaP3, 
        lista[i].promedio, 
        lista[i].estado); 
    } 
 
    fclose(archivo); 
} 
 
 // ----------------------cargar estudiantes---------------------- 
int cargarEstudiantes(Estudiante lista[], int max){
    FILE *archivo;
    int n = 0;
    char linea[300];
    archivo = fopen(ARCHIVO, "r");
    if (archivo == NULL)
    return 0; /* aún no existe el archivo */
    
   while (n < max && fgets(linea, sizeof(linea), archivo) != NULL){
        
   Estudiante e;
   char *tok;
   linea[strcspn(linea, "\n")] = '\0';
   tok = strtok(linea, "|");
   if (tok == NULL) continue;
   strncpy(e.id, tok, sizeof(e.id) - 1);
   e.id[sizeof(e.id) - 1] = '\0';
   tok = strtok(NULL, "|"); if (tok == NULL) continue;
   strncpy(e.apellidos, tok, sizeof(e.apellidos) - 1);
   e.apellidos[sizeof(e.apellidos) - 1] = '\0';
   tok = strtok(NULL, "|"); if (tok == NULL) continue;
   strncpy(e.nombres, tok, sizeof(e.nombres) - 1);
   e.nombres[sizeof(e.nombres) - 1] = '\0';
   tok = strtok(NULL, "|"); if (tok == NULL) continue;
   strncpy(e.correo, tok, sizeof(e.correo) - 1);
   e.correo[sizeof(e.correo) - 1] = '\0';
   tok = strtok(NULL, "|"); if (tok == NULL) continue;
   e.notaP1 = (float)atof(tok);
   tok = strtok(NULL, "|"); if (tok == NULL) continue;
   e.notaP2 = (float)atof(tok);
   tok = strtok(NULL, "|"); if (tok == NULL) continue;
   e.notaP3 = (float)atof(tok);
   tok = strtok(NULL, "|"); if (tok == NULL) continue;
   e.promedio = (float)atof(tok);
   tok = strtok(NULL, "|"); if (tok == NULL) continue;
   strncpy(e.estado, tok, sizeof(e.estado) - 1);
   e.estado[sizeof(e.estado) - 1] = '\0';
   lista[n++] = e;}
   (archivo);
   return n;
}

 
// ----------------------lista de estudiantes---------------------- 
  void listarestudiantes(void){
      
  Estudiante lista[MAX_ESTUDIANTES];
  int total;
  int i;
  printf("\n--- LISTA DE ESTUDIANTES ---\n");
  total = cargarEstudiantes(lista, MAX_ESTUDIANTES);
  if (total == 0){
  printf("No hay estudiantes registrados aun.\n");
  return;
  }
  printf("%-10s %-20s %-20s %-25s %-8s %-8s %-8s %-8s %-12s\n",
  "ID", "APELLIDOS", "NOMBRES", "CORREO",
  "P1", "P2", "P3", "PROM", "ESTADO");
  printf("------------------------------------------------------------------------------------------------------------------------\n");
  for (i = 0; i < total; i++){
  printf("%-10s %-20s %-20s %-25s %-8.2f %-8.2f %-8.2f %-8.2f %-12s\n",
  lista[i].id,
  lista[i].apellidos,
  lista[i].nombres,
  lista[i].correo,
  lista[i].notaP1,
  lista[i].notaP2,
  lista[i].notaP3,
  lista[i].promedio,
  lista[i].estado);
  }
  printf("------------------------------------------------------------------------------------------------------------------------\n");
  printf("Total de estudiantes: %d\n", total);
} 
 
