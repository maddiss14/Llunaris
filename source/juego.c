/*---------------------------------------------------------------------------------
Este código se ha desarrollado basándose en el código de dovoto "Simple sprite demo" 
y en otro ejemplo de Jaeden Ameronen
---------------------------------------------------------------------------------*/


#include <nds.h> 		// Librería de la nds
#include <stdio.h>		// Librería de entrada/salida estándar de C
#include <stdlib.h>		// Librería estándar de C para reserva de memoria y conversiones numéricas
#include <unistd.h>		// Librería para asegurar la compatibilidad entre sistemas operativos

// Librerías desarrolladas por nosotros para el proyecto
	
#include "definiciones.h"
#include "perifericos.h"
#include "rutinasAtencion.h"
#include "fondos.h"

int tiempo;

void juego()
{	
	// Definiciones de variables

	int i=0; // Controla la velocidad de el movimiento horizontal del Sprite
	int tecla=0;

	// Coordenadas donde se encruentra el Sprite del personaje al inicio del juego
	x = 120;
	y = 178;

	ESTADO=1; // Estado inicial
	
	int Moneda = 0;	 // Variable que controla si se ha cogido la moneda o no

	//*******************************EN LA 2.ACTIVIDAD ********************************//
        // LLAMADAS A REALIZAR:
	// Configurar el teclado.
	// Configurar el temporizador.
	// Establecer las rutinas de atención a interrupciones
	// Habilitar las interrupciones del teclado.
	// Habilitar las interrupciones del temporizador.
	// Habilitar interrupciones.
	//******************************************************************************//
	ConfigurarTeclado(0x4001);
	ConfigurarTeclado(0x4040);
	ConfigurarTeclado(0x4008);	
	ConfigurarTeclado(0x4002);
	ConfigurarTemporizador(57334, 0x00C1); //64 tick por segundos
	HabilitarIntTeclado(); 
	HabilitarIntTempo();
	HabilitarInterrupciones();
	EstablecerVectorInt();


	visualizarFondoNivelUno();

	while(1)
	{	
		//Mientras esté en el estado uno o dos el rombo se mostrara en las coordenadas en las que se encuentre en ese momento
		if(ESTADO == 1 || ESTADO == 2)
		{
		MostrarRombo(50, x, y);
		}

		// Si aun no se ha cogido la moneda la muestra
		if(ESTADO == 1 && Moneda == 0)
		{
			MostrarMoneda(1, 200, 92);
		}

		touchRead(&PANT_DAT);

		// Controlar si el Sprite está o no encima de la moneda y saber si tocas la pantalla tactil en cualquier lugar de la pantalla
		if(x > 190 && x < 210 && y == 90 && PANT_DAT.px != 0 && PANT_DAT.py != 0 )
		{	
			iprintf("\x1b[16;1HHAS COGIDO LA MONEDA");
			// En caso de coger la moneda se borra de la pantalla
			BorrarMoneda(1, 200, 92);
			Moneda = 1;
		}

		if(ESTADO != 1)
		{
			BorrarMoneda(1, 200, 92); // Borrar el Sprite de la moneda ya que esta solo estará en el ESTADO 1
		}

		if (TeclaDetectada())
		{
			tecla=TeclaPulsada();
			//Delimita el espacio en el que el Sprite no puede pasar por la parte izquierda de la pantalla 
			if((ESTADO == 1 && (x > 58 || y < 145) && (x > 35 || y < 92) && (x > 28 || y < 0)) ||
			(ESTADO == 2 && (x > 36 || y < 145) && (y < 0 || x > 10)))
			{
				// Hace que el movimiento horizonral hacia la izquierda del Sprite no sea demasiado rapido
				if(tecla==IZQUIERDA && x > 0)
				{
					i = i+1;
					if(i == 200)
					{
						x--;
						i = 0;
					}
				}
			}
			// Delimita el espacio en el que el Sprite no puede pasar por la parte derecha de la pantalla 
			if((ESTADO == 1 && (x < 171 || y < 156) && (x < 220 || y < 0)) ||
			(ESTADO == 2 && (y < 0 || x < 230)))
			{

				// Hace que el movimiento horizontal hacia la derecha del Sprite no sea demasiado rapido
				if(tecla==DERECHA && x < 238)
				{
					i = i+1;
					if(i== 200)
					{
						x++;
						i = 0;
					}
				}		
			}
		}

		if(ESTADO == 3 || ESTADO == 4)
		{
			// Si se entra en el menu borra tanto el Sprite de la moneda como el Sprite del personaje
			BorrarRombo(50, x, y);
			BorrarMoneda(1, 200, 92);

			// Controla si se le ha dado al restar o al resume

			if(PANT_DAT.px > 107 && PANT_DAT.px < 145 && PANT_DAT.py > 81 && PANT_DAT.py < 120)
			{

				// Si se le ha dado al restart volvera al ESTADO inicial
				ESTADO = 1;
				x = 120;
				y = 178;
				Moneda = 0;
				visualizarFondoNivelUno();
				iprintf("%c[2J", (char)27);

			}else if (PANT_DAT.px > 63 && PANT_DAT.px < 188 && PANT_DAT.py < 161 && PANT_DAT.py > 128)
			{
				// Si se le ha dado a el resume desde el ESTADO 1 o 2 volvera a el estado en el que estaba
				if(ESTADO == 3)
				{
					ESTADO = 1;
					visualizarFondoNivelUno();
				}else
				{
					ESTADO = 2;
					visualizarFondoNivelDos();
				}
			}
		}
		if(y < 0 && ESTADO == 2)
		{
			ESTADO = 5;
			BorrarRombo(50, x, y);
			visualizarPantallaFinal();
			iprintf("%c[2J", (char)27);
			iprintf("\x1b[16;1HPulsa la B para volver a empezar" );
		}
	}
}




