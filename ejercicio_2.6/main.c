/************************************************************************************
 *  RTOS
 *
 *  2025
 *
 *  Práctica 2 - Ejercicio 6
 *  Heartbeat y Watchdog
 ************************************************************************************/


/* Archivos de bibliotecas FreeRTOS */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

/* Archivos de biblioteca para los ejercicios */
#include "supporting_functions.h"

/* Periodos asignados */
#define HEARTBEAT_PERIOD         ( pdMS_TO_TICKS( 1000UL ) ) /* 1 segundo */
#define WATCHDOG_TIMEOUT         ( pdMS_TO_TICKS( 4000UL ) ) /* 4 segundos */


/* Prototipos de las funciones de callback */
static void prvHeartbeatTimerCallback(TimerHandle_t xTimer);
static void prvWatchdogTimerCallback(TimerHandle_t xTimer);


/* Declaración de los timers */
TimerHandle_t xHeartbeatTimer;
TimerHandle_t xWatchdogTimer;

int main(void)                                      
{
    BaseType_t xHeartbeatStarted, xWatchdogStarted;


    /* Creación del timer de heartbeat (periódico) */
    xHeartbeatTimer = xTimerCreate("Heartbeat", 
        HEARTBEAT_PERIOD, 
        pdTRUE, 
        0, 
        prvHeartbeatTimerCallback);


    /* Creación del timer de watchdog (one-shot) */
    xWatchdogTimer = xTimerCreate("Watchdog", 
        WATCHDOG_TIMEOUT, /* Tiempo de espera en ticks */
        pdFALSE, /* Timer one-shot */
        0, /* Timer id (no usado) */
        prvWatchdogTimerCallback); /* Función de callback */


    /* Chequeo de la creación exitosa de los timers */
    if ((xHeartbeatTimer != NULL) && (xWatchdogTimer != NULL))
    {
        /* Inicio de los timers */
        xHeartbeatStarted = xTimerStart(xHeartbeatTimer, 0);
        xWatchdogStarted = xTimerStart(xWatchdogTimer, 0);


        /* Chequeo de inicio exitoso */
        if ((xHeartbeatStarted == pdPASS) && (xWatchdogStarted == pdPASS))
        {
            /* Inicio del scheduler */
            vTaskStartScheduler();
        }
    }


    /* Si el scheduler inició exitosamente, estas líneas nunca serán ejecutadas */
    for (;;)
    {
    }


    return 0;
}


/* Callback del timer de heartbeat */
static void prvHeartbeatTimerCallback(TimerHandle_t xTimer)
{
    static TickType_t xTimeNow;


    /* Obtención del tick count actual */
    xTimeNow = xTaskGetTickCount();


    /* Envío de la señal de vida */
    vPrintStringAndNumber("Heartbeat signal sent at time", xTimeNow);
    vPrintString("\r\n"); // Agrega un salto de línea


    /* Reinicio del watchdog */
    //if (xTimerReset(xWatchdogTimer, 0) == pdPASS)
    //{
    //    vPrintString("Watchdog timer reset successfully.\r\n"); // Agrega un salto de línea
    //}
    //else
    //{
    //    vPrintString("Failed to reset watchdog timer.\r\n"); // Agrega un salto de línea
    //}
}


/* Callback del timer de watchdog */
static void prvWatchdogTimerCallback(TimerHandle_t xTimer)
{
    static TickType_t xTimeNow;


    /* Obtención del tick count actual */
    xTimeNow = xTaskGetTickCount();


    /* Activación del watchdog */
    vPrintStringAndNumber("Watchdog activated at time", xTimeNow);
    vPrintString("\r\n"); // Agrega un salto de línea
}