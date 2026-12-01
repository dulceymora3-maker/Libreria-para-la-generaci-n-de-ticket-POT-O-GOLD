// Comprueba que el archivo no se haya incluido anteriormente.
#ifndef POTOGOLD_H

// Define POTOGOLD_H para evitar incluir el archivo más de una vez.
#define POTOGOLD_H

// Permite utilizar tipos de datos enteros como uint32_t.
#include <stdint.h>

// Permite utilizar size_t para manejar tamaños y posiciones.
#include <stddef.h>

// Incluye la librería encargada de la comunicación serial.
#include "PuertoSerie.h"

// Declara la clase PotOGold, encargada de generar y enviar tickets.
class PotOGold {

private:
    // Los elementos privados solo se utilizan dentro de la clase.

    // Guarda el monto del ticket en centavos.
    uint32_t monto;

    // Arreglo de 1024 caracteres donde se almacena el ticket.
    // Se reserva un carácter para indicar el final del texto.
    char ticket[1024];

    // Guarda la posición donde se agregará el siguiente carácter.
    size_t posicion;

    // Agrega una cadena de texto al ticket.
    // const evita modificar el texto recibido.
    // void indica que la función no devuelve ningún valor.
    void texto(const char* dato);

    // Convierte un número entero en caracteres
    // y lo agrega al ticket.
    void numero(uint32_t valor);

    // Agrega un número con dos cifras decimales.
    // Por ejemplo, convierte 20000 en el texto 200.00.
    void decimal(uint32_t valor);

public:
    // Los elementos públicos pueden utilizarse desde otros archivos.

    // Constructor: recibe el monto e inicializa el objeto
    // cuando se crea un ticket.
    PotOGold(uint32_t monto);

    // Destructor: se ejecuta cuando el objeto deja de existir.
    // ~PotOGold();

    // Recibe el monto en centavos y calcula
    // los créditos correspondientes en centésimas.
    uint32_t creditos(uint32_t centavos);

    // Genera el contenido completo del ticket
    // y devuelve un puntero al texto almacenado.
    const char* generar();

    // Envía el ticket mediante la librería PuertoSerie.
    // & permite utilizar el objeto puerto sin crear una copia.
    // Devuelve true si las llamadas de envío fueron exitosas
    // o false si alguna falla.
    bool enviar(PuertoSerie& puerto);

}; // Finaliza la declaración de la clase.

// Finaliza la protección contra inclusiones repetidas.
#endif
