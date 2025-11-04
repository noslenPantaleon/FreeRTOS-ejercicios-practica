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
#include "queue.h"

/* Demo includes. */
#include "supporting_functions.h"

/* Usado como contador de loop para implementar un delay bloqueante */


QueueHandle_t xQueue;


void vSenderTask(void* pvParameters)
{
    int32_t lValueToSend;
    BaseType_t xStatus;
    lValueToSend = (int32_t)pvParameters;
    /*Lazo infinito */
    for (;; )
    {
        /* Envío del valor a la cola.*/
        xStatus = xQueueSendToBack(xQueue, &lValueToSend, 0);
        if (xStatus != pdPASS)
        {
            vPrintString("Could not send to the queue.\r\n");
        }
    }
}

void recieverTask(void* pvParameters) {
    int32_t lReceivedValue;
    BaseType_t xStatus;
    /*Lazo infinito */
    for (;; )
    {
        /* Intento de recepción de un valor de la cola. */
        xStatus = xQueueReceive(xQueue, &lReceivedValue, pdMS_TO_TICKS(100));
        //printf("%d", xStatus);
       

        if (xStatus == pdPASS)
        {
            /* Se ha recibido un valor. */
            vPrintString("Received = ");
            // Imprimir el valor recibido
			printf("%d\r\n", lReceivedValue)
          
	;
//printf( "%d\r\n", lReceivedValue);

        }
        else
        {
            vPrintString("Could not receive from the queue.\r\n");
        }
    }
}




int main(void){

        /* Create a queue capable of containing 10 unsigned long values. */


        xQueue = xQueueCreate(10, sizeof( int32_t));



    /* Creación de la primera tarea. */
    xTaskCreate(vSenderTask,   /* Puntero a la función que implementa la tarea. */
        "Task 1",                /* Nombre de texto de la tarea, solo se usa en debugging. */
        1000,                    /* Profundidad de la pila. */
        100,         /* Parámetro de tarea: mensaje para imprimir. */
        1,                       /* Prioridad. */
        NULL);                   /* No usamos handle de tarea. */


    /* Creación de la primera tarea. */
    xTaskCreate(vSenderTask,   /* Puntero a la función que implementa la tarea. */
        "Task 2",                /* Nombre de texto de la tarea, solo se usa en debugging. */
        1000,                    /* Profundidad de la pila. */
        200,         /* Parámetro de tarea: mensaje para imprimir. */
        1,                       /* Prioridad. */
        NULL);                   /* No usamos handle de tarea. */


    /* Creación de la primera tarea. */
    xTaskCreate(recieverTask,   /* Puntero a la función que implementa la tarea. */
        "Reciever task",                /* Nombre de texto de la tarea, solo se usa en debugging. */
        1000,                    /* Profundidad de la pila. */
        NULL,         /* Parámetro de tarea: mensaje para imprimir. */
        2,                       /* Prioridad. */
        NULL);                   /* No usamos handle de tarea. */



    /* Arranque del scheduler. */
    vTaskStartScheduler();

    /* Esta línea no debería ser alcanzada. */
    for (;;)
    {
    }

    return 0;
}
/*-----------------------------------------------------------*/