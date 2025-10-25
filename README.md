# FreeRTOS - Ejercicios de practica

## Resumen

Este proyecto contiene una serie de ejercicios diseñados para demostrar el uso básico de FreeRTOS, un sistema operativo en tiempo real para sistemas embebidos. Cada ejercicio se centra en diferentes aspectos de la gestión de tareas, los temporizadores y la comunicación entre tareas.

### ¿Qué es FreeRTOS?

FreeRTOS es un sistema operativo ligero en tiempo real diseñado para microcontroladores y pequeños sistemas embebidos. Ofrece funciones como:

- Programación de tareas
- Temporizadores (únicos y periódicos)
- Colas para la comunicación entre tareas
- Mutexes y semáforos para la sincronización

### Características principales de FreeRTOS:

1. **Multitarea preventiva:** Permite que varias tareas se ejecuten aparentemente en paralelo.
2. **Prioridades de tareas:** Se pueden asignar diferentes prioridades a las tareas para controlar el orden de ejecución.
3. **Temporizadores:** Admite temporizadores de un solo uso y periódicos para operaciones basadas en tiempo.
4. **Ligero:** Diseñado para ejecutarse en dispositivos con recursos limitados.

## Estructura del proyecto:

La solución contiene varios ejercicios, cada uno de los cuales demuestra una función específica de FreeRTOS. A continuación, se presenta una breve descripción de cada ejercicio:

### Ejercicio 1:

- **Descripcion:** crear nueva tarea (desde main):

- **Salida en Terminal:**
  ![Creaci�n de tareas Output](images/captura_pantalla_ejercicio1_freeRTOS.png)

  Durante este ejercicio se crearon 2 funciones distintas, donde cada una ejecuta una tarea diferente, para luego ser creada con la api **xTaskCreate()** y llamada por el Scheduler usando la api **vTaskStartScheduler();**

### Ejercicio 2:

- **Descripcion:** crear nueva tarea desde tarea:

- **Salida en Terminal:**
  ![crear nueva tarea desde tarea](images/captura_pantalla_ejercicio2_freeRTOS.png)

  ### Ejercicio 3:

- **Descripcion:** uso de los parametros de las tareas:

- **Salida en Terminal:**
  ![uso de los parametros de las tareas](images/captura_pantalla_ejercicio3_freeRTOS.png)

  ### Ejercicio 4:

- **Descripcion:** Experimentando con prioridades:

- **Salida en Terminal:**
  ![Experimentando con prioridades](images/captura_pantalla_ejercicio4_freeRTOS.png)

* 1. Descripción breve del funcionamiento del programa:

  - - Se crean dos tareas que ejecutan la misma función vTaskFunction.

  - - Cada tarea imprime su mensaje y realiza un bucle de espera activo (busy-wait).
  - - La tarea "Task 2" fue creada con prioridad 2 y "Task 1" con prioridad 1.
  - - Al arrancar el scheduler la tarea de mayor prioridad se ejecuta continuamente.

* 2.  Causas del comportamiento observado:

  - - Ambas tareas nunca bloquean ni llaman a funciones de delay del kernel; usan busy-wait.
  - - FreeRTOS es preemptivo: siempre elegirá la tarea lista de mayor prioridad.
  - - Por tanto la tarea de mayor prioridad monopoliza la CPU y la de menor prioridad queda indefinidamente sin ejecutarse (inanición/starvation).

* 3.  ¿Podría tener utilidad esta forma de funcionar?

  - - Sí, en escenarios donde una tarea crítica debe tener acceso exclusivo y permanente a la CPU.
  - - No obstante, el uso de busy-wait es ineficiente: desperdicia CPU y energía.

  - - Mejor práctica: usar vTaskDelay, vTaskDelayUntil o sincronización (semaphores/queues), para permitir que tareas de menor prioridad se ejecuten cuando corresponda.

### Ejercicio 5:

- **Descripcion:** Cambiando prioridades:

- **Salida en Terminal:**
  ![Cambiando prioridades](images/captura_pantalla_ejercicio5_freeRTOS.png)

  ### Ejercicio 6:

- **Descripcion:** Borrando tareas:

- **Salida en Terminal:**
  ![Borrando tareas](images/captura_pantalla_ejercicio6_freeRTOS.png)

  ### Ejercicio 2.1:

- **Descripcion:** Delays - Uso del estado blocked para generar una demora (delay):

- **Salida en Terminal:**
  ![Delays - Uso del estado blocked para generar una demora (delay)](images/captura_pantalla_ejercicio2.1_freeRTOS.png)

  La diferencia principal es que un for loop bloquea la ejecución del microcontrolador por completo, mientras que vTaskDelay en FreeRTOS pone la tarea específica en un estado de espera, permitiendo que otras tareas se ejecuten. Un for loop de larga duración impide que el procesador haga cualquier otra cosa, mientras que vTaskDelay es una función de un sistema operativo en tiempo real (RTOS) que permite que el sistema sea multitarea, gestionando eficientemente el tiempo del procesador.

  ### Ejercicio 2.2:

- **Descripcion:** Delays - Uso de vTaskDelayUntil:

-**Salida en Terminal:**
![Delays - Uso de vTaskDelayUntil](images/captura_pantalla_ejercicio2.2_freeRTOS.png)

### Ejercicio 2.3:

- **Descripcion:** Delays - Tareas continuas y tareas periódicas:

- **Salida en Terminal:**
  ![Delays - Tareas continuas y tareas periódicas](images/captura_pantalla_ejercicio2.3_freeRTOS.png)

  ### Ejercicio 2.4:

- **Descripcion:** Software Timers - Creación de timers (“one-shot” y periódico):

- **Salida en Terminal:**
  ![Software Timers - Creación de timers (“one-shot” y periódico)](images/captura_pantalla_ejercicio2.4_freeRTOS.png)

  ### Ejercicio 2.5:

- **Descripcion:** Software timers - Timer Reset:

- **Salida en Terminal:**
  ![Software timers - Timer Reset](images/captura_pantalla_ejercicio2.5_freeRTOS.png)

  xTimerReset() reinicia un temporizador creado previamente con la función API xTimerCreate(). Si el temporizador ya se había iniciado y estaba activo, xTimerReset() hará que reevalúe su tiempo de expiración para que sea relativo al momento en que se llamó a xTimerReset(). Si el temporizador estaba inactivo, xTimerReset() tiene una funcionalidad equivalente a la función API xTimerStart().

### Ejercicio 2.6:

- **Descripcion:** Software timers - Simulación de un watchdog:

- **Salida en Terminal:**
  ![ Software timers - Simulación de un watchdog](images/captura_pantalla_ejercicio2.6.1_freeRTOS.png)

  ![ Software timers - Simulación de un watchdog](images/captura_pantalla_ejercicio2.6.2_freeRTOS.png)

## Cómo ejecutar

1. Abra la solución en Visual Studio.
2. Compile el proyecto para asegurarse de que se resuelvan todas las dependencias.
3. Ejecute el proyecto para observar la salida de la terminal de cada ejercicio.

## Notas

- Asegúrese de que los archivos fuente de FreeRTOS (p. ej., `timers.c`, `tasks.c`) estén incluidos en el proyecto.
- Modifique el archivo `FreeRTOSConfig.h` para habilitar o deshabilitar funciones específicas según sea necesario.

## Ejemplo configuracion timers FreeRTOSConfig.h:

configUSE_TIMERS 1
configTIMER_TASK_PRIORITY ( configMAX_PRIORITIES - 1 )
configTIMER_QUEUE_LENGTH 20
configTIMER_TASK_STACK_DEPTH ( configMINIMAL_STACK_SIZE \* 2 )

## Referencias

- [FreeRTOS Official Documentation](https://www.freertos.org/)
- [FreeRTOS API Reference](https://www.freertos.org/a00106.html)
