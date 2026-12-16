#include "reactor.h"
#include <stdio.h>
int main(void) {
	struct Reactor r1={0};
	int opcion = 0;
	int temp = 0, offset = 0, lectura=0, resultado=0;
	
    resultado=crear_reactor(&r1, 101, 5);
    if(resultado=!SUCCESS){
        printf("error al crear el reactor");
        return resultado;
    }else{
        printf("el reactor fue creado con exito\n");
    }
	do {
		printf("\n=== REACTOR #%d (Lecturas: %d/%d) ===\n", r1.id_sensor, r1.cantidad_lecturas, r1.capacidad_maxima);
		printf("1. Registrar Lectura Directa\n");
		printf("2. Registrar Lectura Calibrada\n");
		printf("3. Evaluar Estabilidad Termica\n");
		printf("0. Salir\n");
		printf("Opcion: "); 
		scanf("%d", &opcion);
		
		switch (opcion){
        case 0:
        break;
        case 1:
           printf("Ingrese temperatura: ");
            if (scanf("%d", &temp) == 1) {
                resultado = registrar_lectura_directa(&r1, temp, &lectura);
                if (resultado == SUCCESS) {
                    printf("Lectura directa guardada: %d C\n", lectura);
                } else {
                    printf("Error al registrar lectura: %d\n", resultado);
                }
            }       
         break;
        case 2:
        printf("Ingrese temperatura cruda: ");
            scanf("%d", &temp);
            printf("Ingrese offset de calibracion: ");
            scanf("%d", &offset);

            resultado = registrar_lectura_calibrada(&r1, temp, offset, &lectura);
            if (resultado == SUCCESS) {
                printf("Lectura calibrada guardada: %d C\n", lectura);
            } else {
                printf("Error al registrar lectura: %d\n", resultado);
            }        
        break;
        case 3:
            printf("Ingrese temperatura Celsius: ");
            if (scanf("%d", &temp) == 1) {
                resultado = evaluar_estabilidad_termica(temp);

                if (resultado == -1) {
                    printf("Error: temperatura por debajo del cero absoluto.\n");
                } else if (resultado == 1) {
                    printf("Estabilidad termica: estable\n");
                } else if (temp < TEMP_MINIMA_SEGURA) {
                    printf("Estabilidad termica: sobreenfriamiento\n");
                } else {
                    printf("Estabilidad termica: sobrecalentamiento\n");
                }
            }
            break;
        default:
        printf("ingrese un valor valido");
        }
	} while (opcion != 0);
	
   resultado = destruir_reactor(&r1);
    if (resultado != SUCCESS) {
        return resultado;
    }

    return SUCCESS;
}
