/************************************************************************************
 *  RTOS
 *
 *  2025
 *
 *  Pr�ctica 2 - Ejercicio 4
 *  Timer One-Shot con periodo de 3.333 segundos
 ************************************************************************************/

/* Archivos de bibliotecas FreeRTOS */
#include "FreeRTOS.h"
#include "task.h"
#include "timers.h"

/* Archivos de biblioteca para los ejercicios */
#include "supporting_functions.h"

/* Periodo asignado al timer one-shot */
#define ONE_SHOT_TIMER_PERIOD (pdMS_TO_TICKS(3333UL))

/* Prototipos de las funciones de callback */
static void prvOneShotTimerCallback(TimerHandle_t xTimer);

TimerHandle_t xOneShotTimer;

int main(void)
{
    /* Variables para manejo de timers */
    BaseType_t xTimerStarted;

    /* Creaci�n del timer one-shot */
    xOneShotTimer = xTimerCreate("OneShot",                /* Nombre para debugging */
                                 ONE_SHOT_TIMER_PERIOD,    /* Periodo en ticks */
                                 pdFALSE,                  /* Seteo de uxAutoReload a pdFALSE (one-shot) */
                                 0,                        /* Timer id (no usado) */
                                 prvOneShotTimerCallback); /* Funci�n de callback */

    /* Chequeo de la creaci�n exitosa del timer */
    if (xOneShotTimer != NULL)
    {
        /* Inicio del timer con block time = 0 (sin block time).
         * El scheduler no ha sido iniciado a�n, por lo que cualquier tiempo de bloqueo
         * ser� ignorado de todos modos. */
        xTimerStarted = xTimerStart(xOneShotTimer, 0);

        /* Chequeo de inicio exitoso */
        if (xTimerStarted == pdPASS)
        {
            /* Inicio del scheduler. */
            vTaskStartScheduler();
        }
    }

    /* Si el scheduler inici� exitosamente, estas l�neas nunca ser�n ejecutadas */
    for (;;)
    {
    }

    return 0;
}

/* Callback del timer one-shot */
static void prvOneShotTimerCallback(TimerHandle_t xTimer)
{
    static TickType_t xTimeNow;

    /* Obtenci�n del tick count actual */
    xTimeNow = xTaskGetTickCount();

    /* Salida que muestra el tiempo en que el callback se ejecut� */
    vPrintStringAndNumber("One-shot timer callback executing", xTimeNow);

    /* Reinicio del timer one-shot */
    if (xTimerReset(xOneShotTimer, 0) == pdPASS)
    {
        vPrintString("One-shot timer reset successfully.");
    }
    else
    {
        vPrintString("Failed to reset one-shot timer.");
    }
}