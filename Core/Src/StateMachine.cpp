// Incluye las declaraciones de la clase StateMachine
// y los recursos necesarios para controlar sus estados.
#include "StateMachine.h"


// CONSTRUCTOR DE LA MÁQUINA DE ESTADOS

// El constructor se ejecuta automáticamente
// cuando se crea un objeto de la clase StateMachine.
StateMachine::StateMachine():

// Establece el estado inicial de la máquina.
estado(Estado::Estado_INCIALIZACION),

// Crea dinámicamente un objeto de la clase PuertoSerie.
// new reserva espacio en memoria para el objeto.
puerto(new PuertoSerie),

// Crea un objeto de la clase PotOGold
// con un monto inicial de cero.
ticket(new PotOGold(2220))
{
    // Los atributos se inicializan antes
    // de entrar al cuerpo del constructor.
}


// ASIGNACIÓN DE PERIFÉRICOS

// Recibe un puntero a la estructura que contiene
// la configuración del periférico UART.
void StateMachine::Asigna_perifericos(
    UART_HandleTypeDef* Unidad_asincrona_tranmision_de_Datos_serial)
{
    // Guarda la dirección del periférico UART
    // para utilizarlo durante la comunicación serial.
    huart2 = Unidad_asincrona_tranmision_de_Datos_serial;
}


// CONTROL DE LA MÁQUINA DE ESTADOS

// Revisa el estado actual del programa
// y ejecuta las instrucciones correspondientes.
void StateMachine::actualizar()
{
    // switch permite seleccionar las instrucciones
    // que se ejecutarán según el valor de estado.
    switch (estado)
    {
        // ESTADO 1: INICIALIZACIÓN

        case Estado_INCIALIZACION:

            // Comprueba que el puntero puerto
            // no sea nulo.
            // nullptr representa un puntero nulo.
            if (puerto != nullptr)
            {
                // Inicializa la comunicación serial
                // utilizando el periférico UART asignado.
                //
                // El operador -> permite acceder
                // a los métodos de un objeto
                // mediante un puntero.
                puerto->init(huart2);

                // Cambia al estado encargado
                // de generar y enviar el ticket.
                estado = Estado_GENERAR_TICKET;
            }
            else
            {
                // Si el puntero no es válido,
                // permanece en el estado de inicialización.
                estado = Estado_INCIALIZACION;
            }

            // Finaliza la ejecución de este case
            // y sale de la estructura switch.
            break;


        // ESTADO 2: GENERACIÓN DEL TICKET

        case Estado_GENERAR_TICKET:

            // Comprueba que los punteros puerto
            // y ticket no sean nulos.
            //
            // && significa "y".
            // Ambas condiciones deben cumplirse.
            if (puerto != nullptr && ticket != nullptr)
            {
                // Llama al método creditos()
                // utilizando el valor 2220.
                //
                // El método calcula los créditos,
                // pero aquí no se almacena su resultado.
                ticket->creditos(2220);

                // Llama al método enviar() para
                // transmitir el ticket por el puerto serie.
                //
                // *puerto permite acceder al objeto
                // al que apunta el puntero puerto.
                ticket->enviar(*puerto);

                // Mantiene la máquina en el estado
                // de generación del ticket.
                estado = Estado_GENERAR_TICKET;
            }
            else
            {
                // Si alguno de los punteros es nulo,
                // permanece en el mismo estado.
                estado = Estado_GENERAR_TICKET;
            }

            // Finaliza la ejecución de este case.
            break;


        // ESTADO 3: FINALIZACIÓN

        case Estado_FINALIZAR:

            // Estado reservado para finalizar el proceso.
            // Actualmente no ejecuta ninguna acción.
            break;


        // ESTADO PREDETERMINADO

        default:

            // Se ejecuta cuando el valor de estado
            // no coincide con ninguno de los casos.
            break;
    }
}


// ATENCIÓN DEL EVENTO DE TRANSMISIÓN DMA

// Método encargado de atender la notificación
// de finalización de una transmisión UART.
//
// h es un puntero que identifica el periférico
// que generó el evento.
void StateMachine::Metodo_de_atencion_Interrupcion_X_DMA_para_Transmicion_enviar_Datos(
    UART_HandleTypeDef* h)
{
    // Comprueba que el periférico que generó
    // el evento sea el mismo que fue asignado
    // a la máquina de estados.
    //
    // == significa "igual a".
    if (h == huart2)
    {
        // Notifica al objeto PuertoSerie
        // que terminó una transmisión.
        //
        // Permite gestionar la finalización
        // del envío y continuar con los datos
        // pendientes del buffer de transmisión.
        puerto->handleTxComplete();
    }
}


// ATENCIÓN DEL EVENTO DE RECEPCIÓN DMA

// Método encargado de atender los eventos
// de recepción de información mediante UART y DMA.
//
// h: puntero que identifica el periférico UART.
//
// s: entero sin signo de 16 bits que indica
// la posición reportada en el buffer de recepción.
void StateMachine::Metodo_de_atencion_Interrupcion_X_DMA_para_Recepcion_enviar_Datos(
    UART_HandleTypeDef* h,
    uint16_t s)
{
    // Verifica que el evento de recepción
    // corresponda al periférico UART asignado.
    if (h == huart2)
    {
        // Entrega la posición reportada por el evento
        // al método handleIdleIRQ().
        //
        // Permite que PuertoSerie gestione
        // los datos recibidos mediante DMA
        // y actualice el buffer de recepción.
        puerto->handleIdleIRQ(s);
    }
}
