#include "reactor.h"
#include <stdlib.h>
int crear_reactor(Reactor *const reac, const int id_sensor, const int capacidad_maxima)
{
    
    if(reac == NULL){
        return ERR_NULL_POINTER;
    }
    if(capacidad_maxima <= 0){
        return ERR_INVALID_RANGE;
    }
    reac->registro_temperaturas = (int *)malloc((size_t)capacidad_maxima * sizeof(int));
    if(reac->registro_temperaturas == NULL){
        return ERR_NO_MEMORY;
    }
    reac->id_sensor = id_sensor;
    reac->cantidad_lecturas = 0;
    reac->capacidad_maxima = capacidad_maxima;

    return SUCCESS;
}

int registrar_lectura_directa(Reactor *const reac, const int temperatura, int *const lectura_guardada);{
    if (reac->cantidad_lecturas >= reac->capacidad_maxima) {
    return ERR_INVALID_RANGE;
}
if(reac==NULL){
        return ERR_NULL_POINTER;
    }
    if(lectura_guardada==NULL){
        return ERR_NULL_POINTER;
    }
    if(temperatura<TEMP_CERO_ABSOLUTO){
        return ERR_SENSOR_FAULT;
    }

    reac->registro_temperaturas[reac->cantidad_lecturas] = temperatura;
    *lectura_guardada = temperatura;
    reac->cantidad_lecturas++;
    return SUCCESS;
}
int registrar_lectura_calibrada(Reactor *const reac, const int temperatura_cruda, const int offset_calibracion, int *const lectura_calibrada){
    if (reac->cantidad_lecturas >= reac->capacidad_maxima) {
    return ERR_INVALID_RANGE;
}   
    if(reac==NULL){
        return ERR_NULL_POINTER;
    }
    if(lectura_calibrada==NULL){
        return ERR_NULL_POINTER;
    }
    int temperatura_calibrada = temperatura_cruda + offset_calibracion;
    if(temperatura_calibrada < TEMP_CERO_ABSOLUTO){
        return ERR_SENSOR_FAULT;
    }
    reac->registro_temperaturas[reac->cantidad_lecturas] = temperatura_calibrada;
    *lectura_calibrada = temperatura_calibrada;
    reac->cantidad_lecturas++;
    return SUCCESS;
}

int evaluar_estabilidad_termica(const int temp_celsius){
    if(temp_celsius < TEMP_CERO_ABSOLUTO){
        return -1;
    }
    if (temp_celsius >= TEMP_MINIMA_SEGURA && temp_celsius <= TEMP_MAXIMA_SEGURA) {
        return 1;
    }

    return 0;
}
int destruir_reactor(Reactor *const reac){
    if(reac == NULL){
        return ERR_NULL_POINTER;
    }
    free(reac->registro_temperaturas);
    reac->registro_temperaturas = NULL;
    reac->cantidad_lecturas = 0;
    reac->capacidad_maxima = 0;
    return SUCCESS;
}
