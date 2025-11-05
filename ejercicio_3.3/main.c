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

/* Definición de la cola */
QueueHandle_t xQueue;

/* Estructura para los datos enviados a la cola */
typedef struct {
    int eDataID;          // Identificador del tipo de dato (1: sensor, 2: setpoint)
    int32_t iDataValue;   // Valor del dato
} Data_t;

/*-----------------------------------------------------------*/

/* Tarea del sensor de velocidad */
void vSpeedSensorTask(void* pvParameters)
{
    Data_t xDataToSend;
    BaseType_t xStatus;

    xDataToSend.eDataID = 1; // Identificador para el sensor de velocidad

    for (;;)
    {
        // Generar un valor simulado para la velocidad
        xDataToSend.iDataValue = (rand() % 100); // Velocidad entre 0 y 99

        // Enviar el dato a la cola
        xStatus = xQueueSendToBack(xQueue, &xDataToSend, 0);
        if (xStatus != pdPASS)
        {
            vPrintString("Could not send speed sensor data to the queue.\r\n");
        }

        vTaskDelay(pdMS_TO_TICKS(500)); // Enviar cada 500 ms
    }
}

/* Tarea del setpoint */
void vSetpointTask(void* pvParameters)
{
    Data_t xDataToSend;
    BaseType_t xStatus;

    xDataToSend.eDataID = 2; // Identificador para el setpoint

    for (;;)
    {
        // Generar un valor simulado para el setpoint
        xDataToSend.iDataValue = 50; // Setpoint fijo en 50

        // Enviar el dato a la cola
        xStatus = xQueueSendToBack(xQueue, &xDataToSend, 0);
        if (xStatus != pdPASS)
        {
            vPrintString("Could not send setpoint data to the queue.\r\n");
        }

        vTaskDelay(pdMS_TO_TICKS(2000)); // Enviar cada 2 segundos
    }
}

/* Tarea adicional */
void vExtraTask(void* pvParameters)
{
    Data_t xDataToSend;
    BaseType_t xStatus;

    xDataToSend.eDataID = 3; // Identificador para la tarea adicional

    for (;;)
    {
        // Generar un valor simulado para la tarea adicional
        xDataToSend.iDataValue = 0; // Valor fijo

        // Enviar el dato a la cola
        xStatus = xQueueSendToBack(xQueue, &xDataToSend, 0);
        if (xStatus != pdPASS)
        {
            vPrintString("Could not send extra task data to the queue.\r\n");
        }

        vTaskDelay(pdMS_TO_TICKS(1000)); // Enviar cada 1 segundo
    }
}

/* Tarea receptora */
void vReceiverTask(void* pvParameters)
{
    Data_t xReceivedData;
    BaseType_t xStatus;
    int32_t Setpoint = 50; 

    for (;;)
    {
        // Intentar recibir un dato de la cola
        xStatus = xQueueReceive(xQueue, &xReceivedData, pdMS_TO_TICKS(100));
        if (xStatus == pdPASS)
        {
            // Procesar el dato recibido
            if (xReceivedData.eDataID == 1) // Dato del sensor de velocidad
            {
                vPrintString("Sensor data received: ");
                vPrintStringAndNumber("", xReceivedData.iDataValue);

                // Comparar con el último setpoint
                if (xReceivedData.iDataValue < Setpoint)
                {
                    vPrintString("Increase speed.\r\n");
                }
                else if (xReceivedData.iDataValue > Setpoint)
                {
                    vPrintString("Decrease speed.\r\n");
                }
                else
                {
                    vPrintString("Speed is on target.\r\n");
                }
            }
            else if (xReceivedData.eDataID == 2) // Dato del setpoint
            {
                vPrintString("Setpoint data received: ");
                vPrintStringAndNumber("", xReceivedData.iDataValue);

                // Actualizar el último setpoint si quieres usarlo con valores dinamicos
               // lastSetpoint = xReceivedData.iDataValue;
            }
            else
            {
                vPrintString("Extra task data received.\r\n");
            }
        }
        else
        {
            vPrintString("Could not receive from the queue.\r\n");
        }
    }
}

/*-----------------------------------------------------------*/

int main(void)
{
    /* Crear una cola capaz de contener 10 elementos de tipo Data_t */
    xQueue = xQueueCreate(10, sizeof(Data_t));

    if (xQueue != NULL)
    {
        /* Crear las tareas */
        xTaskCreate(vSpeedSensorTask, "SpeedSensor", 1000, NULL, 1, NULL);
        xTaskCreate(vSetpointTask, "Setpoint", 1000, NULL, 1, NULL);
        xTaskCreate(vExtraTask, "ExtraTask", 1000, NULL, 1, NULL);
        xTaskCreate(vReceiverTask, "Receiver", 1000, NULL, 2, NULL);

        /* Iniciar el scheduler */
        vTaskStartScheduler();
    }

    /* Si el scheduler se inicia correctamente, este punto no se alcanzará */
    for (;;)
    {
    }

    return 0;
}
/*-----------------------------------------------------------*/