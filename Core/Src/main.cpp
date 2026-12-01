// Incluye las declaraciones principales del STM32
// y las funciones necesarias para utilizar HAL.
#include "main.h"

// Incluye la clase encargada de controlar
// los estados del proceso de generación del ticket.
#include "StateMachine.h"

// Crea un objeto de la clase StateMachine.
// Este objeto permite controlar el proceso
// mediante una máquina de estados.
StateMachine objeto_maquina_estados;

// Declara una estructura que almacena
// la configuración y el estado de USART2.
UART_HandleTypeDef huart2;

// Declara las estructuras utilizadas por el DMA.
// rx: recepción de datos.
// tx: transmisión de datos.
// El DMA permite transferir información sin que
// el procesador intervenga en cada dato.
DMA_HandleTypeDef hdma_usart2_rx, hdma_usart2_tx;

// Declaración anterior del objeto PuertoSerie.
// Permanece deshabilitada porque la comunicación
// se integra mediante la máquina de estados.
// PuertoSerie puerto;


// CONFIGURACIÓN DEL RELOJ DEL MICROCONTROLADOR

// Configura la frecuencia de funcionamiento
// y los relojes internos del STM32.
void SystemClock_Config()
{
    // Crea una estructura para configurar el oscilador.
    // Las llaves {} inicializan sus campos en cero.
    RCC_OscInitTypeDef o = {};

    // Crea una estructura para configurar
    // los diferentes relojes del microcontrolador.
    RCC_ClkInitTypeDef c = {};

    // Habilita el reloj del módulo de alimentación.
    __HAL_RCC_PWR_CLK_ENABLE();

    // Configura la escala de voltaje necesaria
    // para trabajar a frecuencias elevadas.
    __HAL_PWR_VOLTAGESCALING_CONFIG(
        PWR_REGULATOR_VOLTAGE_SCALE1);

    // Selecciona el oscilador interno HSI.
    o.OscillatorType = RCC_OSCILLATORTYPE_HSI;

    // Enciende el oscilador interno HSI.
    o.HSIState = RCC_HSI_ON;

    // Establece el valor predeterminado
    // de calibración del oscilador.
    o.HSICalibrationValue =
        RCC_HSICALIBRATION_DEFAULT;

    // Configura el PLL para obtener una frecuencia
    // principal de funcionamiento de 180 MHz.
    o.PLL = {
        RCC_PLL_ON,         // Activa el PLL.
        RCC_PLLSOURCE_HSI,  // Selecciona el HSI.
        8,                  // Divisor PLLM.
        180,                // Multiplicador PLLN.
        RCC_PLLP_DIV2,      // Divisor PLLP.
        2,                  // Divisor PLLQ.
        2                   // Divisor PLLR.
    };

    // Aplica la configuración del oscilador
    // y habilita el modo OverDrive.
    // &o obtiene la dirección de la estructura.
    // || significa "o".
    // Si alguna operación falla, se ejecuta
    // la función Error_Handler().
    if (HAL_RCC_OscConfig(&o) ||
        HAL_PWREx_EnableOverDrive())
    {
        Error_Handler();
    }

    // Configura los relojes internos del STM32.
    c = {
        15,                     // Selecciona los cuatro tipos de reloj.
        RCC_SYSCLKSOURCE_PLLCLK, // PLL como reloj principal.
        RCC_SYSCLK_DIV1,        // AHB sin división.
        RCC_HCLK_DIV4,          // APB1 dividido entre 4.
        RCC_HCLK_DIV2          // APB2 dividido entre 2.
    };

    // Aplica la configuración de los relojes.
    // FLASH_LATENCY_5 establece cinco ciclos
    // de espera para acceder a la memoria Flash.
    if (HAL_RCC_ClockConfig(&c, FLASH_LATENCY_5))
    {
        Error_Handler();
    }
}


// FUNCIÓN PRINCIPAL DEL PROGRAMA

// Aquí comienza la ejecución del programa principal.
// int indica que la función devuelve un número entero.
int main()
{
    // Inicializa la librería HAL.
    // Prepara los recursos básicos del STM32.
    HAL_Init();

    // Configura la frecuencia de funcionamiento
    // del microcontrolador.
    SystemClock_Config();

    // Habilita el reloj del puerto GPIOH.
    __HAL_RCC_GPIOH_CLK_ENABLE();

    // Habilita el reloj del puerto GPIOA.
    // Permite utilizar los pines de este puerto.
    __HAL_RCC_GPIOA_CLK_ENABLE();

    // Habilita el reloj del controlador DMA1.
    __HAL_RCC_DMA1_CLK_ENABLE();

    // Establece la prioridad de la interrupción
    // del DMA utilizado para recibir información.
    HAL_NVIC_SetPriority(DMA1_Stream5_IRQn, 0, 0);

    // Habilita la interrupción del DMA de recepción.
    HAL_NVIC_EnableIRQ(DMA1_Stream5_IRQn);

    // Establece la prioridad de la interrupción
    // del DMA utilizado para transmitir información.
    HAL_NVIC_SetPriority(DMA1_Stream6_IRQn, 0, 0);

    // Habilita la interrupción del DMA de transmisión.
    HAL_NVIC_EnableIRQ(DMA1_Stream6_IRQn);

    // Asigna el periférico USART2 a la estructura huart2.
    huart2.Instance = USART2;

    // Configura los parámetros de comunicación serial.
    huart2.Init = {
        2400,                    // Velocidad de comunicación.
        UART_WORDLENGTH_8B,      // 8 bits de datos.
        UART_STOPBITS_1,         // 1 bit de parada.
        UART_PARITY_NONE,        // Sin paridad.
        UART_MODE_TX_RX,         // Transmisión y recepción.
        UART_HWCONTROL_NONE,     // Sin control de flujo.
        UART_OVERSAMPLING_16     // Sobremuestreo de 16.
    };

    // Inicializa USART2 con la configuración anterior.
    //
    // HAL_OK indica que la operación fue exitosa.
    // != significa "diferente de".
    //
    // !huart2.hdmarx verifica si falta la referencia
    // al DMA de recepción.
    //
    // !huart2.hdmatx verifica si falta la referencia
    // al DMA de transmisión.
    //
    // Si alguna condición indica un error,
    // se detiene la ejecución normal del programa.
    if (HAL_UART_Init(&huart2) != HAL_OK ||
        !huart2.hdmarx ||
        !huart2.hdmatx)
    {
        Error_Handler();
    }

    // Configura la prioridad de la interrupción
    // correspondiente a USART2.
    HAL_NVIC_SetPriority(USART2_IRQn, 0, 0);

    // Habilita las interrupciones de USART2.
    HAL_NVIC_EnableIRQ(USART2_IRQn);

    // Inicialización anterior del puerto serie.
    // Esta instrucción permanece deshabilitada.
    // puerto.init(&huart2);

    // Asigna el periférico USART2 al objeto
    // encargado de controlar la máquina de estados.
    //
    // &huart2 obtiene la dirección de memoria
    // de la estructura que controla USART2.
    //
    // Esto permite que la máquina de estados
    // tenga acceso al periférico de comunicación.
    objeto_maquina_estados.Asigna_perifericos(&huart2);

    // Ciclo infinito del programa.
    // while significa "mientras".
    // El número 1 representa una condición verdadera.
    // Por lo tanto, el ciclo se ejecuta continuamente.
    while (1)
    {
        // Ejecuta el método actualizar() de la
        // máquina de estados.
        //
        // Este método permite revisar el estado actual
        // y ejecutar las acciones correspondientes.
        //
        // La máquina de estados controla el avance
        // del proceso durante cada vuelta del ciclo.
        objeto_maquina_estados.actualizar();
    }
}


// INTERRUPCIÓN DE TRANSMISIÓN UART

// Función callback que HAL ejecuta automáticamente
// cuando finaliza una transmisión UART.
//
// UART_HandleTypeDef* h es un puntero que permite
// identificar la UART que terminó de transmitir.
void HAL_UART_TxCpltCallback(UART_HandleTypeDef* h)
{
    // Notifica a la máquina de estados que ocurrió
    // un evento de finalización de transmisión.
    //
    // El parámetro h proporciona la referencia
    // al periférico UART correspondiente.
    objeto_maquina_estados.Metodo_de_atencion_Interrupcion_X_DMA_para_Transmicion_enviar_Datos(h);
}


// INTERRUPCIÓN DE RECEPCIÓN UART

// Función callback que HAL ejecuta cuando ocurre
// un evento de recepción de información.
//
// UART_HandleTypeDef* h identifica la UART.
//
// uint16_t s representa un número entero sin signo
// de 16 bits que indica la posición reportada
// por el evento de recepción.
void HAL_UARTEx_RxEventCallback(UART_HandleTypeDef* h,
                               uint16_t s)
{
    // Notifica a la máquina de estados que ocurrió
    // un evento de recepción de datos.
    //
    // h: referencia al periférico UART.
    // s: posición reportada por la recepción.
    //
    // La información se entrega al método encargado
    // de atender el evento de recepción mediante DMA.
    objeto_maquina_estados.Metodo_de_atencion_Interrupcion_X_DMA_para_Recepcion_enviar_Datos(h, s);
}


// MANEJO DE ERRORES

// Función encargada de detener la ejecución normal
// cuando ocurre un error de configuración.
void Error_Handler()
{
    // Deshabilita las interrupciones enmascarables
    // del microcontrolador.
    __disable_irq();

    // Mantiene al microcontrolador en un ciclo
    // infinito cuando se presenta un error.
    while (1)
    {
    }
}
