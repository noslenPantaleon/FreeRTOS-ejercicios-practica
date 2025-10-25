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
#define mainDELAY_LOOP_COUNT     ( 0xffffff )

/*-----------------------------------------------------------*/


void vTaskFunction(void* pvParameters)
{
    const char* pcTaskName = (const char*)pvParameters;
    volatile uint32_t ul;
 
    /* Como la mayoria, esta tarea esta implementada con un loop infinito. */
    for (; ; )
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




void vTaskFunction2(void* pvParameters)
{
    const char* pcTaskName = (const char*)pvParameters;
    TickType_t xLastWakeTime;
    const TickType_t xFrequency = 20 / portTICK_PERIOD_MS;

  
    xLastWakeTime = xTaskGetTickCount();


    for (;;)
    {
        /* Imprime el nombre de la tarea. */
        vPrintString(pcTaskName);
        vTaskDelayUntil(&xLastWakeTime, xFrequency);

    }
}

int main(void)


{
    static const char* task1Msg = "Tarea 1 ejercicio 2.3 ejecutando \r\n";
    static const char* task2Msg = "Tarea 2 ejercicio 2.3 ejecutando \r\n";
    static const char* task3Msg = "Tarea 3 ejercicio 2.3 ejecutando \r\n";


    /* Creación de la primera tarea. */
    xTaskCreate(vTaskFunction,   /* Puntero a la función que implementa la tarea. */
        "Task 1",                /* Nombre de texto de la tarea, solo se usa en debugging. */
        configMINIMAL_STACK_SIZE * 2,                    /* Profundidad de la pila. */
        (void*)task1Msg,         /* Parámetro de tarea: mensaje para imprimir. */
        1,                       /* Prioridad. */
        NULL);                   /* No usamos handle de tarea. */

    /* Creación de la segunda tarea. */
    xTaskCreate(vTaskFunction,   /* Misma función para ambas tareas. */
        "Task 2",
        configMINIMAL_STACK_SIZE * 2,                    /* Profundidad de la pila. */
        
        (void*)task2Msg,         /* Mensaje diferente para la segunda tarea. */
        1,
        NULL);

    /* Creación de la tercera tarea. */
    xTaskCreate(vTaskFunction2,   /* Nueva funcion. */
        "Task 3",
        configMINIMAL_STACK_SIZE * 2,                    /* Profundidad de la pila. */
        
        (void*)task3Msg,         /* Mensaje diferente para la segunda tarea. */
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