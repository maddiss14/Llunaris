/*-------------------------------------
rutinasAtencion.c
-------------------------------------*/

#include <nds.h>
#include <stdio.h>
#include "definiciones.h"
#include "perifericos.h"
#include "fondos.h"
#include "sprites.h"

int ESTADO; // Para controlar el estado del autómata en que esté

//Para controlar la posición del Sprite del personaje
int x; 
int y;

static int tick=0;	// 64 ticks por segundo 
static int salto=0; // Controlar el tipo de salto = 60 en salto largo o = 30 en caso de salto corto
static int hechoS=0; // Controlar si se ha saltado

void RutAtencionTeclado()
{
	// Si se pulsa la tecla START saltará el menú
	if(TeclaPulsada() == START && ESTADO != 5)
	{
		/* Controla el ESTADO a el que tiene que volver en caso de pulsar la tecla resume, es decir, guarda por asi decirlo el ESTADO en el que
		estaba antes de pulsar el START para saber a que ESTADO tiene que volver en caso de que se pulse la tecla START*/

		if(ESTADO == 1)
		{
			ESTADO = 3;
			
		}else if (ESTADO == 2)
		{
			ESTADO = 4;
		}
		visualizarMenu();
	}
	else if(ESTADO == 5 && TeclaPulsada() == B) // Si se pulsa la tecla B desde el estado final se vuelve al estado inicial
	{
		ESTADO = 1;
		visualizarFondoNivelUno();
		x = 120;
		y = 178;
		iprintf("%c[2J", (char)27);
	}
}


void RutAtencionTempo()
{
	// Mientras se pulse la decla del salto se guarda durante cuanto tiempo ha estado pulsada si no se ha saltado aun
	if ((TeclaPulsada() == A || TeclaPulsada() == ARRIBA) && salto == 0 && hechoS == 0)
	{
		tick++;	
	} 
	else if (tick != 0 && salto == 0 && hechoS == 0)  // Controla que se haya dejado de pulsar la tecla de salto
	{
		if (tick > 32) salto = 60; // Si se ha pulsado durante más de medio segundo
		else salto = 30; 
	}
	// El Sprite se mueve verticalmente hacia arriba el valor que se le ha dado a salto
	else if (salto > 0 && hechoS == 0)
	{
	 	y--;
		salto--;
		// Cuando termina de moverse verticalmente se le devuelve 0 a tick y se le da el valor 1 a hechoS para saber que el Sprite ha saltado
		if (salto == 0) 
		{ 
				tick = 0;
				hechoS = 1;
		}// En caso de que el Sprite salga de la pantalla por arriba tras el salto se cambiará de ESTADO
		if (y < 0 && ESTADO == 1) 
		{
			ESTADO = 2;
			y = 178; // Para devolver el Sprite a la parte de abajo de la pantalla
			visualizarFondoNivelDos();
		}
	}
	// Controla los pixeles en los que se encuentran las plataformas
	else if(salto == 0)
	{
		if(ESTADO == 1 && (y< 178 && (y!= 90 || (x > 96 && x < 153)) && (y!=145 || x > 47) && (y!=156 || x < 171) && (x > 33 || (y!= 69 && y!= 36)) && 
		(y!= 36 || x < 188) && (y!=1 || (x > 60 && x < 209)) && (y!= 30 || x < 183) && (y!= 20 || x < 220)))
		{
			y++; // El Sprite cae hacia abajo
		}
		else if (ESTADO == 2 && (y!=145 || x > 47) && (y!= 90 || (x > 96 && x < 168)) && (y!= 35 || x < 180))
		{
			y++;  
			if (y > 178) // Si el Sprite cae por debajo de la pantalla cambia de ESTADO
			{
				ESTADO = 1; 
				visualizarFondoNivelUno();
				y = 0;
			}
		}
		else
		{
			hechoS = 0; // Devuelve el valor 0 cuando se ha terminado de saltar
		}
	}
}

void EstablecerVectorInt()
{
// A COMPLETAR
	irqSet(IRQ_TIMER0, RutAtencionTempo);
	irqSet(IRQ_KEYS, RutAtencionTeclado);
}