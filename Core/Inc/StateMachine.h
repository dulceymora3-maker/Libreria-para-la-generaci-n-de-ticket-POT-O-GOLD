// Verifica si STATEMACHINE_H no ha sido definido.
// Evita que el archivo se incluya más de una vez
// durante la compilación.
#ifndef STATEMACHINE_H

// Define el identificador de protección del archivo.
#define STATEMACHINE_H

// Incluye la clase PuertoSerie, encargada
// de gestionar la comunicación serial.
#include "PuertoSerie.h"

// Incluye la clase PotOGold, encargada
// de generar y enviar el contenido del ticket.
#include "potogold.h"

// Incluye las declaraciones principales del STM32
// y los recursos necesarios para utilizar HAL.
#include "main.h"


// ESTADOS DE LA MÁQUINA

// enum permite definir un conjunto de valores
// identificados mediante nombres.
//
// Cada valor representa una etapa diferente
// del funcionamiento del programa.
enum Estado
{
    // Estado inicial del programa.
    // Se utiliza para preparar la comunicación serial.
    Estado_INCIALIZACION,

    // Estado encargado de generar
    // y enviar el ticket.
    Estado_GENERAR_TICKET,

    // Estado reservado para finalizar el proceso.
    Estado_FINALIZAR,

    // Estado reservado para el manejo de errores.
    // Actualmente se encuentra deshabilitado.
    // ERROR
};


// DECLARACIÓN DE LA CLASE STATEMACHINE

// Define la clase encargada de controlar
// las diferentes etapas del programa.
class StateMachine
{
private:

    // Los atributos privados únicamente pueden
    // utilizarse directamente dentro de la clase.

    // Puntero a la estructura que contiene
    // la configuración del periférico UART.
    //
    // Permite acceder a USART2 para realizar
    // operaciones de comunicación serial.
    UART_HandleTypeDef* huart2;

    // Variable que almacena el estado actual
    // de la máquina de estados.
    //
    // Su tipo es Estado, definido anteriormente
    // mediante la enumeración enum.
    Estado estado;

    // Puntero a un objeto de la clase PuertoSerie.
    //
    // Permite acceder a los métodos encargados
    // de transmitir y recibir información.
    PuertoSerie* puerto;

    // Puntero a un objeto de la clase PotOGold.
    //
    // Permite utilizar los métodos encargados
    // de calcular créditos, generar y enviar tickets.
    PotOGold* ticket;


public:

    // Los métodos públicos pueden utilizarse
    // desde otros archivos del programa.


    // CONSTRUCTOR

    // Se ejecuta automáticamente cuando se crea
    // un objeto de la clase StateMachine.
    //
    // Inicializa el estado de la máquina y crea
    // los objetos PuertoSerie y PotOGold.
    //
    // Este constructor no recibe parámetros.
    StateMachine();


    // ACTUALIZACIÓN DE ESTADOS

    // Método encargado de revisar el estado actual
    // y ejecutar las acciones correspondientes.
    //
    // Se llama continuamente desde el ciclo
    // while(1) del archivo main.cpp.
    //
    // void indica que no devuelve ningún valor.
    void actualizar();


    // ASIGNACIÓN DE PERIFÉRICOS

    // Recibe la dirección de memoria de la estructura
    // que contiene la configuración de la UART.
    //
    // Permite asignar el periférico de comunicación
    // a la máquina de estados.
    //
    // El símbolo * indica que el parámetro
    // es un puntero.
    void Asigna_perifericos(
        UART_HandleTypeDef* Unidad_asincrona_tranmision_de_Datos_serial);


    // ATENCIÓN DE TRANSMISIÓN MEDIANTE DMA

    // Método encargado de atender el evento
    // de finalización de una transmisión UART.
    //
    // El parámetro h es un puntero que permite
    // identificar el periférico que generó el evento.
    //
    // Este método recibe la notificación desde
    // HAL_UART_TxCpltCallback() en main.cpp.
    void Metodo_de_atencion_Interrupcion_X_DMA_para_Transmicion_enviar_Datos(
        UART_HandleTypeDef* h);


    // ATENCIÓN DE RECEPCIÓN MEDIANTE DMA

    // Método encargado de atender los eventos
    // de recepción de información mediante UART.
    //
    // h: puntero que identifica el periférico UART.
    //
    // s: entero sin signo de 16 bits que indica
    // la posición reportada en el buffer de recepción.
    //
    // Este método recibe la notificación desde
    // HAL_UARTEx_RxEventCallback() en main.cpp.
    void Metodo_de_atencion_Interrupcion_X_DMA_para_Recepcion_enviar_Datos(
        UART_HandleTypeDef* h,
        uint16_t s);

};

// Finaliza la directiva de protección del archivo.
#endif
