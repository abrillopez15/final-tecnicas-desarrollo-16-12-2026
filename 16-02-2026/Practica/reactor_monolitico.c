	/*
	* EXAMEN FINAL - CÁTEDRA TÉCNICAS DE DESARROLLO DE SOFTWARE
	* Código Monolítico Base para Refactorizar
	*/
	
#include <stdio.h>
#include <stdlib.h>
	
	struct Reactor {
	int id;
	int* reg;
	int cant;
	int max;
};

void ProcesarSensor(struct Reactor* r, int op, int a, int b) {
	if (op == 1) {
		r->id = a;
		r->cant = 0;
		r->max = b;
		r->reg = (int*)malloc(r->max * sizeof(int));
		if (r->reg == NULL) {
			printf("Error fatal de memoria!\n");
			exit(1);
		}
		printf("Sensor %d iniciado.\n", r->id);
	} else if (op == 2) {
		if (r->cant < r->max) {
			r->reg[r->cant] = a;
			r->cant++;
			printf("Lectura directa: %d C\n", a);
		} else {
			printf("Error: Buffer lleno!\n");
		}
	} else if (op == 3) {
		if (r->cant < r->max) {
			int cal = a + b;
			r->reg[r->cant] = cal;
			r->cant++;
			printf("Lectura calibrada: %d C\n", cal);
		} else {
			printf("Error: Buffer lleno!\n");
		}
	} else if (op == 4) {
		int est = 0;
		if (a < -273) {
			est = -1;
		} else if (a >= 15) {
			if (a <= 95) {
				est = 1;
			}
		}
		printf("Estabilidad termica: %d\n", est);
	}
}

int main() {
	struct Reactor r1;
	int opcion = 0;
	int temp = 0, offset = 0;
	
	ProcesarSensor(&r1, 1, 302, 4);
	
	do {
		printf("\n=== REACTOR #%d (Lecturas: %d/%d) ===\n", r1.id, r1.cant, r1.max);
		printf("1. Registrar Lectura Directa\n");
		printf("2. Registrar Lectura Calibrada\n");
		printf("3. Evaluar Estabilidad Termica\n");
		printf("0. Salir\n");
		printf("Opcion: ");
		scanf("%d", &opcion);
		
		if (opcion == 1) {
			printf("Ingrese temperatura (C): ");
			scanf("%d", &temp);
			ProcesarSensor(&r1, 2, temp, 0);
		} else if (opcion == 2) {
			printf("Ingrese temperatura cruda (C): ");
			scanf("%d", &temp);
			printf("Ingrese offset calibracion: ");
			scanf("%d", &offset);
			ProcesarSensor(&r1, 3, temp, offset);
		} else if (opcion == 3) {
			printf("Ingrese temperatura a evaluar (C): ");
			scanf("%d", &temp);
			ProcesarSensor(&r1, 4, temp, 0);
		} else if (opcion != 0) {
			printf("Opcion invalida.\n");
		}
	} while (opcion != 0);
	
	return 0;
}
