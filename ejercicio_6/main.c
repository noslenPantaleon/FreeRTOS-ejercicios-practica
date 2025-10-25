/************************************************************************************
 *  RTOS
 *
 *  2025
 *
 *  Ejercicio 6
 *
 ************************************************************************************/

 /* FreeRTOS.org includes. */
#include "FreeRTOS.h"
#include "task.h"

/* Demo includes. */
#include "supporting_functions.h"


/* Parámetro global para seleccionar el modo de ejecución de las tareas */
#define TASK_RATIO_MODE 1
/*
    1: Tarea 1 > 80%, Tarea 2 > 20%
    2: Tarea 1 > 50%, Tarea 2 > 50%
    3: Tarea 1 > 30%, Tarea 2 > 70%
*/

/* Definición de delays según el modo seleccionado */
#if TASK_RATIO_MODE == 1
#define TASK1_DELAY_MS 200
#define TASK2_DELAY_MS 800
#elif TASK_RATIO_MODE == 2
#define TASK1_DELAY_MS 500
#define TASK2_DELAY_MS 500
#elif TASK_RATIO_MODE == 3
#define TASK1_DELAY_MS 700
#define TASK2_DELAY_MS 300
#else
#define TASK1_DELAY_MS 500
#define TASK2_DELAY_MS 500
#endif

const TickType_t xTask1Delay = TASK1_DELAY_MS / portTICK_PERIOD_MS;
const TickType_t xTask2Delay = TASK2_DELAY_MS / portTICK_PERIOD_MS;

/* Número de ejecuciones para la tarea 2 */
#define TASK2_EXEC_COUNT 5

typedef struct {
    const char* msg;
    int execCount; // Solo usado por tarea 2
} TaskParams_t;

/*-----------------------------------------------------------*/

void vTaskFunction(void* pvParameters)
{
    TaskParams_t* params = (TaskParams_t*)pvParameters;
    const char* pcTaskName = params->msg;
    TickType_t xDelay;
    if (pcTaskName == NULL) xDelay = 500 / portTICK_PERIOD_MS;
    else if (strcmp(pcTaskName, "Tarea 1 ejercicio 6 ejecutando \r\n") == 0)
        xDelay = xTask1Delay;
    else
        xDelay = xTask2Delay;

    if (params->execCount > 0) {
        // Tarea 2: ejecutar N veces y borrar
        for (int i = 0; i < params->execCount; i++) {
            vPrintString(pcTaskName);
            vTaskDelay(xDelay);
        }
        vPrintString("Task deleted: ");
        vPrintString(pcTaskName);
        vPrintString("\r\n");

        vTaskDelete(NULL);
      



    }
    else {
        // Tarea 1: bucle infinito
        for (;;)
        {
            vPrintString(pcTaskName);
            vTaskDelay(xDelay);
        }
    }
}

int main(void)
{
    static TaskParams_t task1Params = { "Tarea 1 ejercicio 6 ejecutando \r\n", 0 };
    static TaskParams_t task2Params = { "Tarea 2 ejercicio 6 ejecutando \r\n", TASK2_EXEC_COUNT };
    TaskHandle_t xHandle = NULL;

    xTaskCreate(vTaskFunction,
        "Task 1",
        1000,
        (void*)&task1Params,
        1,
        NULL);

    xTaskCreate(vTaskFunction,
        "Task 2",
        1000,
        (void*)&task2Params,
        2,
        &xHandle);

    vTaskStartScheduler();

    for (;;)
    {
    }

    return 0;
}
/*-----------------------------------------------------------*/