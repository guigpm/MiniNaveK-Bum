#include "Inimigos_Comportamento.h"

/*
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
*/

/********************************************************/
/**						METEOROS		               **/
/********************************************************/

//comportamento dos meteoros:
int vet_Meteoros[MAX_NAVESINIMIGAS_MESMOTIPO];

void inicia___vet_Meteoros()
{
	int i=0;
	int radomico;
	while(i<MAX_NAVESINIMIGAS_MESMOTIPO)
	{
		radomico=rand()%8;
		if (radomico > 3 && radomico <6)
			radomico = 3 - radomico;
		else if(radomico>5)
			radomico = 0;
		vet_Meteoros[i] = radomico;
		i++;
	}
}

void IC_METEOROS(int posicaodovetor, struct tinimigossimples vetordosmeteoros[], float posicaoemY)
{
	if(vetordosmeteoros[posicaodovetor].y + posicaoemY > -10 && vetordosmeteoros[posicaodovetor].y + posicaoemY < 798)
		vetordosmeteoros[posicaodovetor].x = vetordosmeteoros[posicaodovetor].x + vet_Meteoros[posicaodovetor];
}

/*======================================================*/

/********************************************************/
/**						FLUX				           **/
/********************************************************/

void IC_FLUX(struct tinimigossimples Vetordenaves[], int posicaodovetor, float deslocamentoemY, float aceleracaoemX[], float aceleracaoemY[], int posicaomininaveemX, int posicaomininaveemY)
{
	if (Vetordenaves[posicaodovetor].y+deslocamentoemY + aceleracaoemY[posicaodovetor] > -100)
	{
		if (Vetordenaves[posicaodovetor].x > posicaomininaveemX)
			aceleracaoemX[posicaodovetor] = aceleracaoemX[posicaodovetor] - (float)ACELERACAO_FLUX;
		else if (Vetordenaves[posicaodovetor].x < posicaomininaveemX)
			aceleracaoemX[posicaodovetor] = aceleracaoemX[posicaodovetor] + (float)ACELERACAO_FLUX;

		Vetordenaves[posicaodovetor].x = Vetordenaves[posicaodovetor].x + (int)aceleracaoemX[posicaodovetor];

		if (Vetordenaves[posicaodovetor].y > posicaomininaveemY)
			aceleracaoemY[posicaodovetor] = aceleracaoemY[posicaodovetor] - (float)ACELERACAO_FLUX -2;
		else if (Vetordenaves[posicaodovetor].y < posicaomininaveemY)
			aceleracaoemY[posicaodovetor] = aceleracaoemY[posicaodovetor] + (float)ACELERACAO_FLUX;

		Vetordenaves[posicaodovetor].y = Vetordenaves[posicaodovetor].y + (int)aceleracaoemY[posicaodovetor];
	}

}

/*======================================================*/

/********************************************************/
/**						MARCO			               **/
/********************************************************/

int Primeiro_Marco;
int flag_Marco;
void inicia___vet_Marco(struct tinimigossimples Vetordenaves[])
{
	flag_Marco = 0;
	Primeiro_Marco = Vetordenaves[0].x;
}

void IC_MARCO(struct tinimigossimples Vetordenaves[])
{
	int Distanciademovimento = 20;
	int posicaodovetor =0;
	for(;posicaodovetor < MAX_NAVESINIMIGAS_MESMOTIPO; posicaodovetor++)
	{
		if(flag_Marco == 0 && Distanciademovimento + Vetordenaves[0].x > Primeiro_Marco)
		{
			Vetordenaves[posicaodovetor].x--;
			if(Distanciademovimento + Vetordenaves[0].x <= Primeiro_Marco)
				flag_Marco = 1;
		}
		else if (flag_Marco == 1 && Vetordenaves[0].x -Distanciademovimento < Primeiro_Marco)
		{
			Vetordenaves[posicaodovetor].x++;
			if (Vetordenaves[0].x -Distanciademovimento >= Primeiro_Marco)
				flag_Marco = 0;
		}
	}
}

/*======================================================*/

/********************************************************/
/**						CRYWOLVES			           **/
/********************************************************/
int vet_CRYWOLVES[MAX_NAVESINIMIGAS_MESMOTIPO];
int flag_CRYWOLVES;
void inicia___vet_CRYWOLVES(struct tinimigossimples Vetordenaves[])
{
	int j=0;
	flag_CRYWOLVES = 0;
	while(j<MAX_NAVESINIMIGAS_MESMOTIPO)
	{
		vet_CRYWOLVES[j] = Vetordenaves[j].y;
		j++;
	}
}

void IC_CRYWOLVES(struct tinimigossimples Vetordenaves[], int posicaodovetor)
{
	int Distanciademovimentoy = 40;
	if(flag_CRYWOLVES == 0 && Distanciademovimentoy + Vetordenaves[posicaodovetor].y > vet_CRYWOLVES[posicaodovetor])
	{
		Vetordenaves[posicaodovetor].y--;
		if(Distanciademovimentoy + Vetordenaves[posicaodovetor].y <= vet_CRYWOLVES[posicaodovetor])
			flag_CRYWOLVES = 1;
	}
	else if (flag_CRYWOLVES == 1 && Vetordenaves[posicaodovetor].y -Distanciademovimentoy < vet_CRYWOLVES[posicaodovetor])
	{
		Vetordenaves[posicaodovetor].y++;
		if (Vetordenaves[posicaodovetor].y -Distanciademovimentoy >= vet_CRYWOLVES[posicaodovetor])
			flag_CRYWOLVES = 0;
	}
}

/*======================================================*/

/********************************************************/
/**						TIFIZ			               **/
/********************************************************/
int vet_TIFIZ1[MAX_NAVESINIMIGAS_MESMOTIPO];
int vet_TIFIZ2[MAX_NAVESINIMIGAS_MESMOTIPO];
int flag_TIFIZ[2];
void inicia___vet_TIFIZ(struct tinimigossimples Vetordenaves[])
{
	int j=0;
	flag_TIFIZ[0] = flag_TIFIZ[1] = 0;
	while(j<MAX_NAVESINIMIGAS_MESMOTIPO)
	{
		vet_TIFIZ1[j] = Vetordenaves[j].x;
		vet_TIFIZ2[j] = Vetordenaves[j].y;
		j++;
	}
}

void IC_TIFIZ(struct tinimigossimples Vetordenaves[], int posicaodovetor)
{
	int Distanciademovimentox = 20, Distanciademovimentoy = 40;
	///////Anando em X
	if(flag_TIFIZ[0] == 0 && Distanciademovimentox + Vetordenaves[posicaodovetor].x > vet_TIFIZ1[posicaodovetor])
	{
		Vetordenaves[posicaodovetor].x--;
		if(Distanciademovimentox + Vetordenaves[posicaodovetor].x <= vet_TIFIZ1[posicaodovetor])
			flag_TIFIZ[0] = 1;
	}
	else if (flag_TIFIZ[0] == 1 && Vetordenaves[posicaodovetor].x -Distanciademovimentox < vet_TIFIZ1[posicaodovetor])
	{
		Vetordenaves[posicaodovetor].x++;
		if (Vetordenaves[posicaodovetor].x -Distanciademovimentox >= vet_TIFIZ1[posicaodovetor])
			flag_TIFIZ[0] = 0;
	}
	///////Andando em Y
	if(flag_TIFIZ[1] == 0 && Distanciademovimentoy + Vetordenaves[posicaodovetor].y > vet_TIFIZ2[posicaodovetor])
	{
		Vetordenaves[posicaodovetor].y--;
		if(Distanciademovimentoy + Vetordenaves[posicaodovetor].y <= vet_TIFIZ2[posicaodovetor])
			flag_TIFIZ[1] = 1;
	}
	else if (flag_TIFIZ[1] == 1 && Vetordenaves[posicaodovetor].y -Distanciademovimentoy < vet_TIFIZ2[posicaodovetor])
	{
		Vetordenaves[posicaodovetor].y++;
		if (Vetordenaves[posicaodovetor].y -Distanciademovimentoy >= vet_TIFIZ2[posicaodovetor])
			flag_TIFIZ[1] = 0;
	}
}

/*======================================================*/

/********************************************************/
/**						DRAKE			               **/
/********************************************************/

void enfileranaves(struct tinimigossimples Vetordenaves[], int i)
{
	if(Vetordenaves[i].x > Vetordenaves[i-2].x)
		Vetordenaves[i].x=Vetordenaves[i].x--;
	else if(Vetordenaves[i].x < Vetordenaves[i-2].x)
		Vetordenaves[i].x = Vetordenaves[i].x++;
	if(Vetordenaves[i].y < Vetordenaves[i-2].y - 65)
		Vetordenaves[i].y++;
}

void IC_DRAKE(struct tinimigossimples Vetordenaves[])
{
	for(int i=2;i<MAX_NAVESINIMIGAS_MESMOTIPO;i+=2)
	{
		if(Vetordenaves[i].y > 50)
			enfileranaves(Vetordenaves, i);
	}
	//int cont=0;
	//while (cont<)
	//	vetordosmeteoros[cont].x + 200 = 
}

/*======================================================*/

/********************************************************/
/**						BIZOROX			               **/
/********************************************************/

void IC_BIZOROX()
{
}

/*======================================================*/

/********************************************************/
/**					PURPLEREAVENS		               **/
/********************************************************/

int vet_PURPLEREAVENSx[MAX_NAVESINIMIGAS_MESMOTIPO];
int vet_PURPLEREAVENSy[MAX_NAVESINIMIGAS_MESMOTIPO];
double angulo_da_parada;

void IC_associaXY(struct tinimigossimples Vetordenaves[])
{
	int hh = 0;
	angulo_da_parada = 0;
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;++hh)
	{
		vet_PURPLEREAVENSx[hh] = Vetordenaves[hh].x;
		Vetordenaves[hh].x = Vetordenaves[hh].x+RAIO_DA_PARADA;
		vet_PURPLEREAVENSy[hh] = Vetordenaves[hh].y;
	}
}

void IC_PURPLEREAVENS(struct tinimigossimples Vetordenaves[], float Y_deslocamento_geral)
{
	int hh = 0;
	double angulo = 0.125;
 	angulo_da_parada = angulo_da_parada + angulo;
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;++hh)
	{
		Vetordenaves[hh].x = cos(angulo_da_parada)*RAIO_DA_PARADA + vet_PURPLEREAVENSx[hh];
		Vetordenaves[hh].y = sin(angulo_da_parada)*RAIO_DA_PARADA + vet_PURPLEREAVENSy[hh];
	}
}

/*======================================================*/

/********************************************************/
/**						CHAOSKNIGHT		               **/
/********************************************************/

int vet_CHAOSKNIGHTx[MAX_NAVESINIMIGAS_MESMOTIPO];
int vet_CHAOSKNIGHTy[MAX_NAVESINIMIGAS_MESMOTIPO];
double angulo_da_parada_CHAOSKNIGHT;

void IC_associaXY_CHAOSKNIGHT(struct tinimigossimples Vetordenaves[])
{
	int hh = 0;
	angulo_da_parada_CHAOSKNIGHT = 0;
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;++hh)
	{
		vet_CHAOSKNIGHTx[hh] = Vetordenaves[hh].x;
		Vetordenaves[hh].x = Vetordenaves[hh].x+RAIO_DA_PARADA_CHAOSKNIGHT;
		vet_CHAOSKNIGHTy[hh] = Vetordenaves[hh].y;
	}
}

void IC_CHAOSKNIGHT(struct tinimigossimples Vetordenaves[], float Y_deslocamento_geral)
{
	int hh = 0;
	double angulo = 75;
 	angulo_da_parada_CHAOSKNIGHT = angulo_da_parada_CHAOSKNIGHT + angulo;
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;++hh)
	{
		Vetordenaves[hh].x = cos(angulo_da_parada_CHAOSKNIGHT)*RAIO_DA_PARADA_CHAOSKNIGHT + vet_CHAOSKNIGHTx[hh];
		Vetordenaves[hh].y = cos(angulo_da_parada_CHAOSKNIGHT)*RAIO_DA_PARADA_CHAOSKNIGHT + vet_CHAOSKNIGHTy[hh];
	}
}

/*======================================================*/

/********************************************************/
/**							AXE			               **/
/********************************************************/

int vet_AXEx[MAX_NAVESINIMIGAS_MESMOTIPO];
int vet_AXEy[MAX_NAVESINIMIGAS_MESMOTIPO];
double angulo_da_parada_AXE;

void IC_associaXY_AXE(struct tinimigossimples Vetordenaves[])
{
	int hh = 0;
	angulo_da_parada_AXE = 0;
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;++hh)
	{
		vet_AXEx[hh] = Vetordenaves[hh].x;
		Vetordenaves[hh].x = Vetordenaves[hh].x+RAIO_DA_PARADA_AXE;
		vet_AXEy[hh] = Vetordenaves[hh].y;
	}
}

void IC_AXE(struct tinimigossimples Vetordenaves[], float Y_deslocamento_geral)
{
	int hh = 0;
	double angulo = 75;
 	angulo_da_parada_AXE = angulo_da_parada_AXE + angulo;
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;++hh)
	{
		Vetordenaves[hh].x = cos(angulo_da_parada_AXE)*RAIO_DA_PARADA_AXE + vet_AXEx[hh];
		Vetordenaves[hh].y = sin(angulo_da_parada_AXE)*RAIO_DA_PARADA_AXE + vet_AXEy[hh];
	}
}

/*======================================================*/