//DIA DE UNA FECHA
//SEBASTIAN TEJADA

#include <stdio.h>

struct Fecha{     //estructura de la fecha
    int dia;
    int mes;
    int anio;
} Fecha;



int main() {  //funcion principal

    struct Fecha fecha;

    int diasMes[12] = {
        31, 28, 31, 30, 31, 30,
        31, 31, 30, 31, 30, 31
    };


    char *diasSemana[7] = {
        "Lunes", "Martes", "Miercoles",
        "Jueves", "Viernes", "Sabado", "Domingo"
    };


    int i;                //contador del programa
    int totalDias = 0;

    printf("Ingrese el anio: ");  //mensaje de ingreso del año
    scanf("%d", &fecha.anio);

    printf("Ingrese el mes (1-12): ");  //mensaje de ingreso del mes
    scanf("%d", &fecha.mes);

    printf("Ingrese el dia: ");    //mensaje de ingreso del dia
    scanf("%d", &fecha.dia);


    //-------------------------validacion de fecha--------------------------
    if (fecha.anio < 1900 ||fecha.mes < 1 ||fecha.mes > 12 ) {   // Validar el año y mes

        printf("Fecha fuera del rango.\n");   //mensaje de error fecha fuera del rango
        return 0;
    }

    if ((fecha.anio % 4 == 0 && fecha.anio % 100 != 0) ||(fecha.anio % 400 == 0)) {   // validacion del anio bisiesto

        diasMes[1] = 29;   // dias correspondientes al año bisiesto
    }

     if (fecha.dia < 1 || fecha.dia > diasMes[fecha.mes - 1]) { //validacion de dias

        printf("Dia incorrecto.\n");            //mensaje de error fecha fuera del rango
        return 0;
    }



  //-----------------------dias y fechas anteriores al dia que calculamos----------------------------------

    for (i = 1900; i < fecha.anio; i++) {  // Calcular los dias de los anios anteriores

        if ((i % 4 == 0 && i % 100 != 0) ||(i % 400 == 0)) {  //comprobacion de que el año es bisiesto o no

            totalDias += 366;            // dias para año bisiesto

        } else {

            totalDias += 365;          // dias para año no bisiesto
        }
    }


    for (i = 0; i < fecha.mes - 1; i++) {   // Calcular los dias de los meses anteriores
        totalDias += diasMes[i];
    }


    totalDias += fecha.dia - 1;  // Agregar los dias transcurridos del mes

  //-------------------- Determinar el dia de la semana----------------------

    printf("\nLa fecha ingresada es: %d/%d/%d\n",
           fecha.dia, fecha.mes, fecha.anio);

    printf("El dia de la semana es: %s\n",
           diasSemana[totalDias % 7]);

    return 0;
}
