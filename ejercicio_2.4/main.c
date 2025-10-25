/************************************************************************************
 *  RTOS
 *
 *  2025
 *
 *  Práctica 2 - Ejercicio 4
 *  Timer One-Shot con periodo de 3.333 segundos
 ************************************************************************************/


/* Archivos de bibliotecas FreeRTOS */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

/* Archivos de biblioteca para los ejercicios */
#include "supporting_functions.h"

/* Periodo asignado al timer one-shot */
#define ONE_SHOT_TIMER_PERIOD    ( pdMS_TO_TICKS( 3333UL ) )


/* Prototipos de las funciones de callback */
static void prvOneShotTimerCallback(TimerHandle_t xTimer);


int main(void)                                      
{
    /* Variables para manejo de timers */
    TimerHandle_t xOneShotTimer;
    BaseType_t xTimerStarted;


    /* Creación del timer one-shot */
    xOneShotTimer = xTimerCreate("OneShot", /* Nombre para debugging */
        ONE_SHOT_TIMER_PERIOD, /* Periodo en ticks */
        pdFALSE, /* Seteo de uxAutoReload a pdFALSE (one-shot) */
        0, /* Timer id (no usado) */
        prvOneShotTimerCallback); /* Función de callback */


    /* Chequeo de la creación exitosa del timer */
    if (xOneShotTimer != NULL)
    {
        /* Inicio del timer con block time = 0 (sin block time).
         * El scheduler no ha sido iniciado aún, por lo que cualquier tiempo de bloqueo
         * será ignorado de todos modos. */
        xTimerStarted = xTimerStart(xOneShotTimer, 0);


        /* Chequeo de inicio exitoso */
        if (xTimerStarted == pdPASS)
        {
            /* Inicio del scheduler. */
            vTaskStartScheduler();
        }
    }


    /* Si el scheduler inició exitosamente, estas líneas nunca serán ejecutadas */
    for (;;)
    {
    }


    return 0;
}


/* Callback del timer one-shot */
static void prvOneShotTimerCallback(TimerHandle_t xTimer)
{
    static TickType_t xTimeNow;


    /* Obtención del tick count actual */
    xTimeNow = xTaskGetTickCount();


    /* Salida que muestra el tiempo en que el callback se ejecutó */
    vPrintStringAndNumber("One-shot timer callback executing", xTimeNow);
}