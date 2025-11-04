/************************************************************************************
 *  RTOS
 *
 *  2025
 *
 *  Ejercicio 4
 *
 ************************************************************************************/

 /* FreeRTOS.org includes. */
#include "FreeRTOS.h"
#include "task.h"

/* Demo includes. */
#include "supporting_functions.h"

/* Usado como contador de loop para implementar un delay bloqueante */

unsigned long counter;

/*-----------------------------------------------------------*/


void vApplicationIdleHook(void) {

	counter++;
}


void vTaskFunction(void* pvParameters)
{
    const char* pcTaskName = (const char*)pvParameters;
    const TickType_t xDelay = 500 / portTICK_PERIOD_MS;

    volatile uint32_t ul;

    /* Como la mayoria, esta tarea esta implementada con un loop infinito. */
    for (;;)
    {
        /* Imprime el nombre de la tarea. */
        vPrintString(pcTaskName);
        vTaskDelay(xDelay);
		printf("Idle counter: %uld", counter);


    }
}

int main(void)


{
    static const char* task1Msg = "Tarea 1 ejercicio 2.1 ejecutando \r\n";
    static const char* task2Msg = "Tarea 2 ejercicio 2.1 ejecutando \r\n";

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
        2,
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