
int crear_reactor(Reactor *const reac, const int id_sensor, const int capacidad_maxima){
    if(reac == NULL){
        return ERR_NULL_POINTER;
    }
    if(capacidad_maxima > 0){
        ERR_INVALID_RANGE;
    }
    reac->registro_temperaturas = (double *)malloc((size_t)capacidad_maxima * sizeof(double));
    if(reac->registro_temperaturas == NULL){
        return ERR_NO_MEMORY;
    }
    reac->id_sensor = id_sensor;
    reac->registro_temperaturas = registro_temperaturas;
    reac->cantidad_lecturas = 0;
    reac->capacidad_maxima = capacidad_maxima;

    return SUCCESS;
}

int registrar_lectura_directa(Reactor *const reac, const int temperatura, int *const lectura_guardada);{
    if(reac==NULL){
        return ERR_NULL_POINTER;
    }
    if(lectura_guardada==NULL){
        return ERR_NULL_POINTER;
    }
    if(temperatura>=TEMP_CERO_ABSOLUTO){
        return ERR_SENSOR_FAULT;
    }

    reac->registrar_lectura_directa
    reac->cantidad_lecturas ++;
    return SUCCESS;
}
int registrar_lectura_calibrada(Reactor *const reac, const int temperatura_cruda, const int offset_calibracion, int *const lectura_calibrada);{
        if(reac==NULL){
        return ERR_NULL_POINTER;
    }
    if(lectura_calibrada==NULL){
        return ERR_NULL_POINTER;
    }
    if((temperatura_cruda + offset_calibracion) >= TEMP_CERO_ABSOLUTO){
        return ERR_SENSOR_FAULT;
    }
}

int evaluar_estabilidad_termica(const int temp_celsius){
    if(temp_celsius < -273){
        return -1;
    }
    if(temp_celsius >= -273 && temp_celsius >= 14){
        printf("hay sobreenfriamiento");
        return 0;
    }
    if(temp_celsius>95){
        printf("hay sobrecalentamiento");
        return 0;
    }
}
int destruir_reactor(Reactor *const reac){
    if(reac == NULL){
        return ERR_NULL_POINTER;
    }
    free(reac->registro_temperaturas);
    reac->registro_temperaturas = NULL;
    return SUCCESS;
}
