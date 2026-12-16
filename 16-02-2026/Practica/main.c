#include "reactor.h"
int main(void) {
	struct Reactor r1;
	int opcion = 0;
	int temp = 0, offset = 0;
	
	int estado=crear_reactor(Reactor *const reac, const int id_sensor, const int capacidad_maxima);
    if(estado=!SUCCESS){
        printf("error al crear el reactor");
        return 1;
    }else{
        printf("el reactor fue creado con exito");
    }
	do {
		printf("\n=== REACTOR #%d (Lecturas: %d/%d) ===\n", r1.id, r1.cant, r1.max);
		printf("1. Registrar Lectura Directa\n");
		printf("2. Registrar Lectura Calibrada\n");
		printf("3. Evaluar Estabilidad Termica\n");
		printf("0. Salir\n");
		printf("Opcion: "); 
		scanf("%d", &opcion);
		
		switch (opcion){
        case 0:
        int destruir_reactor(Reactor *const reac);
        break;
        case 1:
        int registrar_lectura_directa(Reactor *const reac, const int temperatura, int *const lectura_guardada);
        break;
        case 2:
        int registrar_lectura_calibrada(Reactor *const reac, const int temperatura_cruda, const int offset_calibracion, int *const lectura_calibrada);
        break;
        case 3:
        int evaluar_estabilidad_termica(const int temp_celsius);
        break;
        default:
        return ERR_INVALID_RANGE;
        }
	} while (opcion != 0);
	
	return 0;
}
