// Incluye las declaraciones de la clase PotOGold,
// sus atributos y los métodos necesarios para
// generar y enviar el ticket.
#include "potogold.h"


// ==============================================
// CONSTRUCTOR DE LA CLASE
// ==============================================

// El constructor se ejecuta automáticamente
// cuando se crea un objeto de la clase PotOGold.
//
// uint32_t representa un número entero sin signo
// de 32 bits.
//
// monto representa la cantidad de dinero en centavos.
PotOGold::PotOGold(uint32_t monto)
{
    // Guarda el monto recibido en el atributo
    // monto perteneciente al objeto.
    //
    // this es un puntero al objeto actual.
    // Permite distinguir el atributo de la clase
    // del parámetro recibido por el constructor.
    this->monto = monto;

    // Inicializa la posición de escritura en cero.
    // Indica que el ticket comenzará a escribirse
    // desde la primera posición del arreglo.
    posicion = 0;

    // Coloca el carácter nulo en la primera posición.
    // Esto indica que inicialmente el ticket está vacío.
    ticket[0] = '\0';
}


// ==============================================
// CÁLCULO DE CRÉDITOS
// ==============================================

// Calcula los créditos en centésimas a partir
// del monto recibido en centavos.
//
// Recibe un número entero sin signo de 32 bits
// y devuelve el resultado del cálculo.
uint32_t PotOGold::creditos(uint32_t centavos)
{
    // Divide el monto entre 4.
    //
    // El operador % obtiene el residuo de la división.
    //
    // Si el residuo es mayor o igual a 2,
    // agrega una unidad al resultado para redondearlo.
    //
    // ? : representa un operador condicional.
    // u indica que el número es de tipo sin signo.
    return centavos / 4u +
           ((centavos % 4u) >= 2u ? 1u : 0u);
}


// ==============================================
// AGREGAR TEXTO AL TICKET
// ==============================================

// Método encargado de agregar una cadena
// de caracteres al arreglo ticket.
//
// const char* dato es un puntero a caracteres
// que no pueden modificarse mediante ese puntero.
//
// void indica que el método no devuelve un valor.
void PotOGold::texto(const char* dato)
{
    // Repite el proceso mientras:
    //
    // *dato: el carácter actual no sea nulo.
    //
    // &&: ambas condiciones deben cumplirse.
    //
    // posicion < sizeof(ticket) - 1:
    // exista espacio disponible dentro del arreglo.
    //
    // sizeof(ticket) obtiene el tamaño del arreglo.
    // Se reserva una posición para el carácter nulo.
    while (*dato && posicion < sizeof(ticket) - 1)

        // Copia el carácter actual al arreglo ticket.
        //
        // posicion++ avanza a la siguiente posición
        // después de almacenar el carácter.
        //
        // *dato++ obtiene el carácter actual
        // y posteriormente avanza el puntero.
        ticket[posicion++] = *dato++;

    // Coloca el carácter nulo al final del texto.
    // Indica dónde termina la cadena de caracteres.
    ticket[posicion] = '\0';
}


// ==============================================
// CONVERSIÓN DE NÚMEROS A CARACTERES
// ==============================================

// Convierte un número entero en caracteres
// para agregarlo al contenido del ticket.
void PotOGold::numero(uint32_t valor)
{
    // Comprueba si el número tiene dos
    // o más dígitos.
    if (valor >= 10)

        // Divide el número entre 10 y vuelve
        // a llamar al mismo método.
        //
        // Este procedimiento se conoce como recursividad.
        // Permite procesar primero los dígitos
        // de mayor valor posicional.
        numero(valor / 10);

    // Verifica que exista espacio disponible
    // dentro del arreglo ticket.
    if (posicion < sizeof(ticket) - 1)

        // Obtiene el último dígito mediante valor % 10.
        //
        // Al sumar el carácter '0', convierte
        // el dígito numérico en su carácter ASCII.
        //
        // Guarda el carácter y avanza la posición.
        ticket[posicion++] = '0' + valor % 10;

    // Coloca el carácter nulo al final del texto.
    ticket[posicion] = '\0';
}


// ==============================================
// FORMATO DE NÚMEROS DECIMALES
// ==============================================

// Agrega un número con dos posiciones decimales
// al contenido del ticket.
//
// El valor recibido se interpreta en centésimas.
void PotOGold::decimal(uint32_t valor)
{
    // Divide el valor entre 100 para obtener
    // la parte entera del número.
    numero(valor / 100);

    // Agrega el punto decimal.
    texto(".");

    // Comprueba si la parte decimal
    // contiene solamente un dígito.
    if (valor % 100 < 10)

        // Agrega un cero para mantener
        // el formato de dos posiciones decimales.
        texto("0");

    // Obtiene el residuo de la división entre 100
    // y agrega la parte decimal al ticket.
    numero(valor % 100);
}


// ==============================================
// GENERACIÓN DEL CONTENIDO DEL TICKET
// ==============================================

// Construye el contenido completo del ticket.
//
// const char* indica que el método devuelve
// un puntero al texto generado, el cual no debe
// modificarse mediante ese puntero.
const char* PotOGold::generar()
{
    // Reinicia la posición de escritura.
    posicion = 0;

    // Vacía la cadena de caracteres para generar
    // un nuevo ticket desde el principio.
    ticket[0] = '\0';


    // ENCABEZADO DEL TICKET

    // Agrega la fecha establecida en el código.
    //
    // \r representa el retorno de carro.
    // \n representa el salto de línea.
    texto("DATE: 11/27/26\r\n");

    // Agrega el número del ticket
    // y el valor establecido para cada crédito.
    texto("TICKET#00000004 CREDIT VALUE = $4.00\r\n");

    // Agrega el título que identifica
    // el tipo de comprobante.
    texto("** VOUCHER TICKET **\r\n");

    // Agrega el nombre del juego.
    texto("** WILD JOKERS **\r\n");

    // Agrega una línea separadora.
    texto("----------------------------------------\r\n");


    // MONTO DEL TICKET

    // Agrega los caracteres iniciales
    // y el símbolo monetario.
    texto("<<< $ ");

    // Convierte el monto almacenado en el objeto
    // a un formato con dos posiciones decimales.
    decimal(monto);

    // Agrega los caracteres de cierre
    // y un salto de línea.
    texto(" >>>\r\n");


    // CRÉDITOS DEL TICKET

    // Agrega el texto que identifica los créditos.
    texto("CREDITS: ");

    // Calcula los créditos correspondientes al monto
    // y los presenta con dos posiciones decimales.
    //
    // Primero se ejecuta creditos(monto).
    // Después, decimal() recibe el resultado.
    decimal(creditos(monto));

    // Agrega un salto de línea.
    texto("\r\n");


    // DATOS DE VALIDACIÓN

    // Agrega una línea separadora.
    texto("----------------------------------------\r\n");

    // Agrega la advertencia sobre la alteración
    // del ticket y el código de validación fijo.
    texto("VOID IF MUTILATED VAL# 036F68F6\r\n");

    // Agrega la información de derechos de autor.
    texto("COPYRIGHT 1986-01 LEISURE TIME TECH.INC.\r\n");

    // Agrega una línea separadora.
    texto("----------------------------------------\r\n");

    // Agrega tres secuencias de retorno de carro
    // y salto de línea para separar las secciones.
    texto("\r\n\r\n");


    // IDENTIFICACIÓN DE LA MÁQUINA

    // Agrega una línea separadora.
    texto("----------------------------------------\r\n");

    // Agrega el nombre del fabricante
    // y la versión del sistema.
    texto("LEISURE TIME TECH. VER:POG_595D/R595WBS1\r\n");

    // Agrega el número de identificación
    // de la máquina y del banco.
    texto("MACH#000001 BANK#001\r\n");

    // Agrega una línea separadora.
    texto("----------------------------------------\r\n");


    // INFORMACIÓN FINAL DEL TICKET

    // Agrega el nombre del fabricante.
    texto("<LEISURE TIME TECH.>\r\n");

    // Agrega la leyenda que indica que el ticket
    // únicamente es válido en la fecha señalada.
    texto("******* VALID ON THIS DATE ONLY! *******\r\n");

    // Agrega los identificadores establecidos
    // de la terminal y la licencia.
    texto("TERMINAL#D249 BR#03 MK#0301 LICENSE#0000\r\n");

    // Agrega la última línea separadora.
    texto("----------------------------------------\r\n");

    // Devuelve la dirección del arreglo que
    // contiene el texto completo del ticket.
    return ticket;
}


// ==============================================
// ENVÍO DEL TICKET POR COMUNICACIÓN SERIAL
// ==============================================

// Genera el ticket y solicita su transmisión
// mediante un objeto de la clase PuertoSerie.
//
// bool indica que el método devuelve
// un valor verdadero o falso.
//
// PuertoSerie& puerto recibe una referencia
// a un objeto existente de la clase PuertoSerie.
// Esto evita crear una copia del objeto.
bool PotOGold::enviar(PuertoSerie& puerto)
{
    // Genera el contenido completo del ticket
    // antes de solicitar su transmisión.
    generar();

    // Utiliza el método write() de PuertoSerie
    // para solicitar el envío de los datos.
    //
    // reinterpret_cast<uint8_t*>(ticket):
    // Interpreta la dirección del arreglo de
    // caracteres como un puntero a bytes sin signo.
    //
    // uint8_t representa un entero sin signo
    // de 8 bits, equivalente a un byte.
    //
    // posicion indica la cantidad de bytes
    // almacenados en el ticket, sin incluir
    // el carácter nulo de terminación.
    //
    // return devuelve el resultado de write()
    // convertido al tipo bool.
    return puerto.write(
        reinterpret_cast<uint8_t*>(ticket),
        posicion);
}
