/************************************************************************************
 *  RTOS
 *
 *  2025
 *
 *  Ejercicio 3
 *
 ************************************************************************************/

 /* FreeRTOS.org includes. */
#include "FreeRTOS.h"
#include "task.h"

/* Demo includes. */
#include "supporting_functions.h"

/* Usado como contador de loop para implementar un delay bloqueante */
#define mainDELAY_LOOP_COUNT    ( 0xffffff )

/*-----------------------------------------------------------*/

void vTaskFunction(void* pvParameters)
{
    const char* pcTaskName = (const char*)pvParameters;
    volatile uint32_t ul;

    /* Como la mayoria, esta tarea esta implementada con un loop infinito. */
    for (;;)
    {
        /* Imprime el nombre de la tarea. */
        vPrintString(pcTaskName);

        /* Delay bloqueante. */
        for (ul = 0; ul < mainDELAY_LOOP_COUNT; ul++)
        {
            /* Este delay no hace nada. Más adelante se utilizará
             * una función apropiada para hacer delay/ sleep. */
        }
    }
}

int main(void)
{
    static const char* task1Msg = "Tarea 1 ejercicio 3 ejecutando \r\n";
    static const char* task2Msg = "Tarea 2  ejercicio 3 ejecutando  \r\n";

    /* Creación de la primera tarea. */
    xTaskCreate(vTaskFunction,   /* Puntero a la función que implementa la tarea. */
        "Task 1",                /* Nombre de texto de la tarea, solo se usa en debugging. */
        1000,                    /* Profundidad de la pila. */
        (void*)task1Msg,         /* Parámetro de tarea: mensaje para imprimir. */
        1,                       /* Prioridad. */
        NULL);                   /* No usamos handle de tarea. */

    /* Creación de la segunda tarea. */
    xTaskCreate(vTaskFunction,   /* Misma función para ambas tareas. */
        "Task 2",
        1000,
        (void*)task2Msg,         /* Mensaje diferente para la segunda tarea. */
        0,
        NULL);

    /* Arranque del scheduler. */
    vTaskStartScheduler();

    /* Esta línea no debería ser alcanzada. */
    for (;;)
    {
    }

    return 0;
}
/*-----------------------------------------------------------*/