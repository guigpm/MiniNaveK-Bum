#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "chien2d2.h"
#include "chien2d2primitivas.h"
#include "chienaudio2.h"
#include "SDLMappy.h"
#include "Inimigos_Comportamento.h"
#include "Cripto_FOR_SAVELOAD.h"

//Constantes Globais
#define MAXTIRO 25
#define MAXLETRASRECORDES 10
#define VAIDIREITA 1
#define VAIESQUERDA 2
#define NRETAS 120

//Tamanho do MAPA
#define YMAPA_ALTURA 6400
#define XMAPA_LARGURA 1024

//Velocidades para regulagem do áudio nas opções
// Valores entre 0.2 e 1.0 são aceitaveis
#define VELOCIDADE_MUSICA_MOUSE 0.3
#define VELOCIDADE_MUSICA_MUDO 5.0 //anterior 0.6

// Recursos do jogo
unsigned int fonte32=0;
unsigned int fonte64=0;
unsigned int botao_menu=0;
unsigned int vidro=0;
unsigned int sdl_button=0;
unsigned int spmira=0;
unsigned int titulo=0;
unsigned int titulo2=0;
unsigned int titulo3=0;
unsigned int titulopausa=0;
unsigned int mfundo=0;
unsigned int mjogo=0;
unsigned int mcred=0;
unsigned int etiro=0;
unsigned int etrocanave=0;
unsigned int botao_vol1=0;
unsigned int botao_vol2=0;
unsigned int splash=0;
unsigned int cinturaoBase=0;
unsigned int cinturao =0;
unsigned int tiroChefeFase2=0;
unsigned int teclado=0;
//unsigned int linha1rec=0;
//unsigned int linha2rec=0;
//unsigned int linha3rec=0;
//unsigned int recenter=0;
//unsigned int placametalica=0;
unsigned int imgvida=0;
unsigned int mininave1=0;
unsigned int mininave1_troca=0;
unsigned int mininave2=0;
unsigned int mininave2_troca=0;
unsigned int mininave3=0;
unsigned int mininave3_troca=0;
unsigned int explodenave=0;
unsigned int spInimigo=0;
unsigned int spMissel=0;
unsigned int spMissel2=0;
unsigned int spMissel3=0;
unsigned int meteoro1=0;
unsigned int botao_simples=0;
unsigned int barra_jogo=0;
unsigned int eexplode=0;
unsigned int carr=0;
unsigned int naves_inimigos=0;
unsigned int aparecimento=0;
unsigned int boss=0;
unsigned int superboss=0;
// Vidas no jogo
int LifP=3;
int tiponave=1;
//Velocidade da Mini Nave
int MINI_NAVE_VELOCIDADE=4*tiponave;
int TIRO_MININAVE_VELOCIDADE=MINI_NAVE_VELOCIDADE*2;
//Distancia dos tiros é calculada atraves desta constante
//Utilizar valores entre 6 e 22 de preferencia
int DISTANCIA_TIRO=4*TIRO_MININAVE_VELOCIDADE;
int pts=0;
int onoffmudo=0;
int onoffscreen;
int screenantes;
int recpts[6];
int Ymet=0;
//Ajustes dos tiros duplos
//Valores da nave inicial...
int XDESLOCATIRO=22;
int YDESLOCATIRO=10;
//Nomes dos recordes
char nome1[MAXLETRASRECORDES+1];
char nome2[MAXLETRASRECORDES+1];
char nome3[MAXLETRASRECORDES+1];
char nome4[MAXLETRASRECORDES+1];
char nome5[MAXLETRASRECORDES+1];
char nome6[MAXLETRASRECORDES+1];
// Indica se deve encerrar ou não a aplicação
bool encerra=false;
// Indica o estado atual (tela) do jogo
// Valores:
//      1 - Menu principal
//      2 - Jogo
//      3 - Créditos
int estadoatual=1;
// A pontuação inicializada em 0
int pontos = 0;
float volmusica=25;
float volefeito=90;
float volmusicaanterior;
float volefeitoanterior;
float mira=0;

int xtecla=500, ytecla=700;

// Cria as estrelas no fundo (pontos na verdade)
C2D2P_Ponto estrelas[50];

// Protótipo das funções dos recursos
bool KBUM_CarregaRecursos();
void KBUM_DescarregaRecursos();
// Protótipos das funções das telas do jogo
void KBUM_TelaPrincipal();
void KBUM_TelaJogo();
void KBUM_FULLFINISH();
void KBUM_GameOver();
void KBUM_TelaCreditos();
void KBUM_TelaOpcoes();
//void KBUM_Tela_ENTRA_Rec(char novorec[], int *maxletras, int *cont);
void KBUM_TelaCreditos();
void KBUM_TelaRecordes();
void KBUM_ENTER(char novorec[]);
void carregando(int *c);
void descarregando(int *c);
void aparecemininave();
void apareceinimigo(int x, int y);
void KBUM_TelaPausa(int ymeteoros,int tirox[],int tiroy[], int contadortiro[],int xinimigo,
					int yinimigo,float explode,int xexplode,int yexplode,char buffer[], int vidas);
void Seta();
void fase1();
void fase2();
void fase3();
void fase4();
void fase5();
void fase6();
void fase7();
void fase8();
//void trocafase(int xdanave, int ydanave);
void KBUM_motraTeclas();
void gravabuffer(char buffer[], char MODO[], int inteiro);

void KBUM_AtualizaEstrelas()
{
	// Faz a lógica das estrelas
	for(int i=0;i<50;i++)
	{
		// Testa se saiu da tela
		if((estrelas[i][1]+=2) > 768)
		{
			// Coloca a estrela fora da tela
			estrelas[i][1]=0;
			// Calcula uma nova linha
			estrelas[i][0] = rand()%1030;
		}
	}
}

void KBUM_DesenhaEstrelas()
{
	// Desenha as estrelas
	C2D2P_Pontos(estrelas, 50, 255,255,255);
}

void KBUM_CalculaPosicaoEstrelas()
{
	// Deixa as estrelas em posições aleatórias na tela
	for(int i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
}
void KBUM_TiraEstrelasDaTela(int Xnave, int Ynave, int tipoMiniNave, 
							 int contadortiro[], int tirox[], int tiroy[],
							 int contadortiro2[] = NULL, int tirox2[] = NULL, int tiroy2[] = NULL,
							 bool trocaDeNave = false)
{
	int XDESLOCATIRO2=12,YDESLOCATIRO2=21;
	char buffer[50];
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	//Lugar de inicio da Mini Nave
	int xtecla= Xnave;
	int ytecla= Ynave;
	/*
	int xtecla=500;
	int ytecla=700;
	*/
	// As vidas do jogador
    int vidas=LifP;
	//---------------------
	int i;
	float ymeteoros=Ymet, loading=0;
	int load=0;
	bool saiuEstrelas = true;
	// Trocar a cor do fundo
	C2D2_TrocaCorLimpezaTela(0, 0, 0);
	do
	{
		// Limpa a tela
		C2D2_LimpaTela();

		saiuEstrelas = true;
		for(i=0;i<50;i++)
		{
			//linha
			if(estrelas[i][1] < 770) 
			{
				estrelas[i][1] += 2;
				loading+=0.5;
			}
			saiuEstrelas = saiuEstrelas && (estrelas[i][1] >= 770);
			//printf("%d\n",estrelas[i][1]);
		}
		//if(saiuEstrelas) printf("sairam as estrelas");
		KBUM_DesenhaEstrelas();
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;

		

		if(tipoMiniNave == 1)
		{
			for(i=0;i<MAXTIRO;i++)
			{
				contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
				C2D2_DesenhaSprite(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
				if(contadortiro[i]>tiroy[i])
				{
					contadortiro[i]=0;
					tirox[i]=0;
					tiroy[i]=0;
				}
			}
			C2D2_DesenhaSprite(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla);
		}
		else if(tipoMiniNave == 2)
		{
			for(i=0;i<MAXTIRO;i++)
			{
				contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
				C2D2_DesenhaSprite(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
				if(contadortiro[i]>tiroy[i])
				{
					contadortiro[i]=0;
					tirox[i]=0;
					tiroy[i]=0;
				}
			}
			C2D2_DesenhaSprite(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla);
		}
		else if(tipoMiniNave == 3)
		{
			for(i=0;i<MAXTIRO;i++)
			{
				contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
				C2D2_DesenhaSprite(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy2[i]-contadortiro2[i])+YDESLOCATIRO2);
				if(contadortiro2[i]>tiroy2[i])
				{
					contadortiro2[i]=0;
					tirox2[i]=0;
					tiroy2[i]=0;
				}
				C2D2_DesenhaSprite(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
				//reinicia os tiros q chegam a posiçao ZERO em Y na tela
				if(contadortiro[i]>tiroy[i])
				{
					contadortiro[i]=0;
					tirox[i]=0;
					tiroy[i]=0;
				}
			}
			C2D2_DesenhaSprite(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla);
		}



		fogonave=(float)(fogonave+0.2);
		if((int)fogonave==5)
			fogonave=0;
		if(ymeteoros>=1024)
			ymeteoros=0;

		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		

		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		if(ytecla - MINI_NAVE_VELOCIDADE > 700) ytecla -= MINI_NAVE_VELOCIDADE;
		else if(ytecla + MINI_NAVE_VELOCIDADE < 700) ytecla += MINI_NAVE_VELOCIDADE;
		else ytecla = 700;

		if(xtecla - MINI_NAVE_VELOCIDADE > 500) xtecla -= MINI_NAVE_VELOCIDADE;
		else if(xtecla + MINI_NAVE_VELOCIDADE < 500) xtecla += MINI_NAVE_VELOCIDADE;
		else xtecla = 500;

		if(loading == 91)
		{
			load++;
			if (load >100) load = 100;
			loading = 0;
		}

		if(xtecla != 500 || ytecla != 700) saiuEstrelas = false;

		// Grava load no buffer
		gravabuffer (buffer, "%d", load);//AKI //AQUI

		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, 0, buffer, C2D2_TEXTO_CENTRALIZADO);

		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);

		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
	// Atualizações da biblioteca
		C2D2_Sincroniza();
	}while(!saiuEstrelas);
	//printf("%f",loading);
	Ymet = ymeteoros;
}

void trocaFase(int tipoMiniNave)
{
	CA2_TocaEfeito(etrocanave,0);
	int naveBlur = 1;
	char buffer[50];
	// Grava pontuação no buffer
	gravabuffer (buffer, "%d", pontos);
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	//Lugar de inicio da Mini Nave
	int xtecla=500;
	int ytecla=700;
	// As vidas do jogador
    int vidas=LifP;
	//---------------------
	int retasX[NRETAS];
	int retasY[NRETAS];
	int retasTamanho[NRETAS];
	int crescimento=0;
	int estado=0;
	int i;
	float velocidade = 3, ymeteoros=Ymet;
	int maiorTamanho=0;
	// Trocar a cor do fundo
	C2D2_TrocaCorLimpezaTela(0, 0, 0);

	// Ativa mouse
	//C2D2_Mouse *mouse = C2D2_PegaMouse();

	// Ativa teclado
	//C2D2_Botao *teclado = C2D2_PegaTeclas();

	for(i = 0 ; i < NRETAS ; i++)
	{
		retasX[i]= rand() % 1024+1;
		retasY[i] = rand() % 768+1;
		retasTamanho[i] =  (rand()% 50) + 50;
	}
	for(i=0 ; i < NRETAS ; i++)
	{
		if(retasTamanho[i] > maiorTamanho)
			maiorTamanho = retasTamanho[i];
	}
	do
	{
		// Limpa a tela
		C2D2_LimpaTela();

		for(i = 0 ; i< NRETAS/3; i++)
		{
			if(retasTamanho[i] > crescimento)
			{
				C2D2P_Linha(retasX[i],retasY[i],retasX[i],retasY[i]+crescimento,255,255,255);
			}
			else
			{
				C2D2P_Linha(retasX[i],retasY[i],retasX[i],retasY[i]+retasTamanho[i],255,255,255);
			}
			retasY[i]+=(int)velocidade;
			if(retasY[i] > 768)
			{
				retasX[i]= rand() % 1024+1;
				retasY[i] = -100;
				retasTamanho[i] =  rand()% 50+50;
				if(retasTamanho[i] > maiorTamanho)
					maiorTamanho = retasTamanho[i];
			}
		}
		for(; i< 2*NRETAS/3; i++)
		{
			if(retasTamanho[i] > crescimento)
			{
				C2D2P_Linha(retasX[i],retasY[i],retasX[i],retasY[i]+crescimento,34,221,147);
			}
			else
			{
				C2D2P_Linha(retasX[i],retasY[i],retasX[i],retasY[i]+retasTamanho[i],34,221,147);
			}
			retasY[i]+=(int)velocidade;
			if(retasY[i] > 768)
			{
				retasX[i]= rand() % 1024+1;
				retasY[i] = -100;
				retasTamanho[i] =  rand()% 50+50;
				if(retasTamanho[i] > maiorTamanho)
					maiorTamanho = retasTamanho[i];
			}
		}
		for(; i< 3*NRETAS/3; i++)
		{
			if(retasTamanho[i] > crescimento)
			{
				C2D2P_Linha(retasX[i],retasY[i],retasX[i],retasY[i]+crescimento,231,133,24);
			}
			else
			{
				C2D2P_Linha(retasX[i],retasY[i],retasX[i],retasY[i]+retasTamanho[i],231,133,24);
			}
			retasY[i]+=(int)velocidade;
			if(retasY[i] > 768)
			{
				retasX[i]= rand() % 1024+1;
				retasY[i] = -100;
				retasTamanho[i] =  rand()% 50+50;
				if(retasTamanho[i] > maiorTamanho)
					maiorTamanho = retasTamanho[i];
			}
		}
		if(estado == 0)
		{
			crescimento ++;
			if(crescimento > maiorTamanho*2)
			{
				estado = 1;
			}
			velocidade+=0.9;
		}
		else if (estado == 1)
		{
			velocidade-=0.9;
			crescimento--;
			if(crescimento == 0)
			{
				estado = -1;
			}
		}
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros+=velocidade*1.1;


		if(tipoMiniNave == 1)
			C2D2_DesenhaSprite(mininave1_troca, vetfogonave[(int)fogonave], xtecla, ytecla);
		else if(tipoMiniNave == 2)
			C2D2_DesenhaSprite(mininave2_troca, vetfogonave[(int)fogonave], xtecla, ytecla);
		else if(tipoMiniNave == 3)
			C2D2_DesenhaSprite(mininave3_troca, vetfogonave[(int)fogonave], xtecla, ytecla);
		//C2D2_DesenhaSprite(mininave1_troca, vetfogonave[(int)fogonave], xtecla, ytecla);


		fogonave=(float)(fogonave+0.2);
		if((int)fogonave==5)
			fogonave=0;
		if(ymeteoros>=1024)
			ymeteoros=0;

		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		
		if(velocidade > 110) naveBlur = 4;
		else if(velocidade > 80) naveBlur = 3;
		else if(velocidade > 50) naveBlur = 2;
		else if(velocidade > 20) naveBlur = 1;
		else naveBlur =0;

		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		if(ytecla == 700) ytecla -= naveBlur;
		else ytecla = 700;
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		//C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 1", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
	// Atualizações da biblioteca
		C2D2_Sincroniza();
	}while(estado != -1);
	Ymet = ymeteoros;
}

void KBUM_DesenhaBotao(int posX, int posY, int tamanhoX, int tamanhoY, int mouseEncima_, int *fade, int *posfade, int simples = 0)
{
	int x[4], y[4];

	if(mouseEncima_==1)
		*fade += 2;
	else 
		*fade -= 2;
	if (*fade > 255) 
		*fade = 255;
	if (*fade <0) 
		*fade = 0;

	if(*fade == 255 && *posfade == 0)
		*posfade = 1;
	else if(*fade <= 130 && *posfade == 1)
		*posfade = 0;

	if(*posfade) *fade -= 4;

	x[0]=x[3] = posX;
	x[1]=x[2] = posX+tamanhoX;
	y[0]=y[1] = posY;
	y[2]=y[3] = posY+tamanhoY;
	if(simples)
	{
		C2D2_DesenhaSpriteEfeito(botao_simples, 0, x,y,255,255,255,255);
		C2D2_DesenhaSpriteEfeito(botao_simples, 1, x, y, 255, 255, 255, *fade);
	}
	else
	{
		C2D2_DesenhaSpriteEfeito(botao_menu, 0, x,y,255,255,255,255);
		C2D2_DesenhaSpriteEfeito(botao_menu, 1, x, y, 255, 255, 255, *fade);
		if (*fade == 0) C2D2_DesenhaSprite(vidro, 0, x[0],y[0]);
	}
}

void strcopia(char destino[], char origem[])
{
	strcpy(destino,origem);
}

void KBUM_motraTeclas()
{
	//CA2_PausaMusica();

	//telaRetas();

	int ok=0,sair=0;
	int cont2[] = {0,0}, var[] = {0,0};
	//int maxletras=0;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();

    // Variável para o botão, 1 se o mouse está em cima, 0 caso contrário
    int bsai=0, bok=0;
	do
	{
        // Vê se o mouse está em cima de um botão e atualiza o estado
		//if(pts==0)
		//{
			if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 800, 680))
				bok=true;
			else
				bok=false;
			if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 24, 680))
				bsai=true;
			else
				bsai=false;
		//}
        // Se o botão do mouse está pressionado, toma uma ação
        if(mouse->botoes[C2D2_MESQUERDO].pressionado)
        {
            // O botão ativo é o botão da ação equivalente
            if(bok==1)
				ok=1;
			if(bsai==1)
			{
				ok=1;
				estadoatual=1;
			}
        }

		// Limpa a tela e desenha
		C2D2_LimpaTela();
		// Desenha Fundo da tela de creditos
		//C2D2_DesenhaSprite(titulo, 0, 0, 0);
		//C2D2P_RetanguloPintado(0,0, 1024,768,0, 0,0);

		C2D2_DesenhaSprite(teclado,0,0,0);

		C2D2_DesenhaTexto(fonte32, 203 - 5, 216 - 16, "Esquerda", C2D2_TEXTO_DIREITA);

		C2D2_DesenhaTexto(fonte32, 389 + 5, 216 - 16, "Sobe", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 389 + 5, 278 - 16, "Desce", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 389 + 5, 345 - 16, "Direita", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 389 + 5, 418 - 16, "Atira", C2D2_TEXTO_ESQUERDA);

		C2D2_DesenhaTexto(fonte32, 767 - 5, 216 - 16, "Desce", C2D2_TEXTO_DIREITA);
		C2D2_DesenhaTexto(fonte32, 767 - 5, 278 - 16, "Direita", C2D2_TEXTO_DIREITA);
		C2D2_DesenhaTexto(fonte32, 767 - 5, 345 - 16, "Sobe", C2D2_TEXTO_DIREITA);
		C2D2_DesenhaTexto(fonte32, 767 - 5, 418 - 16, "Esquerda", C2D2_TEXTO_DIREITA);

		//C2D2P_Linha(169+92,129+210,
		
        // Desenha o botão de acordo com o estado
		//C2D2_DesenhaSprite(botao_menu, bok, 800,680);
		C2D2_DesenhaTexto(fonte64, 512, 30, "Botões", C2D2_TEXTO_CENTRALIZADO);
		KBUM_DesenhaBotao(800,680,200,60,bok,&cont2[0],&var[0]);
		C2D2_DesenhaTexto(fonte32, 900, 695, "ok", C2D2_TEXTO_CENTRALIZADO);
		//C2D2_DesenhaSprite(botao_menu, bsai, 24,680);
		KBUM_DesenhaBotao(24,680,200,60,bsai,&cont2[1],&var[1]);
		C2D2_DesenhaTexto(fonte32, 124, 695, "sair", C2D2_TEXTO_CENTRALIZADO);

		Seta();
		// Faz a troca do front buffer com o back buffer e atualiza as entradas
		C2D2_Sincroniza();
	}
	while(ok==0);
	CA2_ContinuaMusica();
}

void atualizatipomininave(int tipo_da_nave_um_dois_ou_tres)
{
	if(tipo_da_nave_um_dois_ou_tres == 1 || tipo_da_nave_um_dois_ou_tres == 2)
	{
		tiponave = tipo_da_nave_um_dois_ou_tres;
		MINI_NAVE_VELOCIDADE=4*tiponave;
		TIRO_MININAVE_VELOCIDADE=MINI_NAVE_VELOCIDADE*2;
		DISTANCIA_TIRO=4*TIRO_MININAVE_VELOCIDADE;
		if(tipo_da_nave_um_dois_ou_tres == 1)
		{
			XDESLOCATIRO=22;
			YDESLOCATIRO=10;
		}
		else if(tipo_da_nave_um_dois_ou_tres == 2)
		{
			XDESLOCATIRO=12;
			YDESLOCATIRO=12;
		}
	}
	else if(tipo_da_nave_um_dois_ou_tres == 3)
	{
		tiponave = 2;
		MINI_NAVE_VELOCIDADE=4*tiponave;
		TIRO_MININAVE_VELOCIDADE=MINI_NAVE_VELOCIDADE*2;
		DISTANCIA_TIRO=4*TIRO_MININAVE_VELOCIDADE;
		XDESLOCATIRO=29;
		YDESLOCATIRO=14;
	}
}

//bool carregamapa(char nomemapa[])
//{
//	if( Map->LoadMap(nomemapa , 0 , 0 , 960 , 6400 )  == -1 ) 
//	{
//        printf("Erro ao carregar as fases" ); 
//		return false;
//	}
//	return true;
//}

void aparecemininave(float *cont)
{
	if( *cont>0 && *cont<=3)
		{
			//inicio da mini nave em x=500 y=700
			//dimenções mini nave em x=46 y=42
			C2D2_DesenhaSprite(aparecimento, (int) *cont, 423,621);
			*cont=(float)( *cont + 0.25);
		}
		else if( *cont>3)
			*cont=0;
}

void gravabuffer(char buffer[], char MODO[], int inteiro)
{
	sprintf (buffer, MODO, inteiro);
}

int atualizapts_e_explodeini(struct tinimigossimples vetINI[], int pont, struct inikbum vetinikbum[], int posicaodovetor, float yini, int pontsadd = 0)
{
	if(vetINI[posicaodovetor].vidaini<=0)
	{
		vetINI[posicaodovetor].tiponave = 0;
		vetinikbum[posicaodovetor].x = vetINI[posicaodovetor].x;
		vetinikbum[posicaodovetor].y = (int)(vetINI[posicaodovetor].y+yini);
		vetinikbum[posicaodovetor].tiroinimigo = 0;
		CA2_TocaEfeito(eexplode,0);
		pont = pont + pontsadd;
	}
	return pont;
}


void fase1()
{
	if(estadoatual !=1) trocaFase(1);
	//KBUM_motraTeclas();
	SDLMappy * Flux = new SDLMappy;
	SDLMappy * Meteoros = new SDLMappy;
	SDLMappy * Marco = new SDLMappy;
	Flux->LoadMap("./Fases/Fase1/Flux.FMP" , 0 , 0 , 960 , 6400 );
	Meteoros->LoadMap("./Fases/Fase1/meteoros.FMP" , 0 , 0 , 960 , 6400 );
	Marco->LoadMap("./Fases/Fase1/Marco.FMP" , 0 , 0 , 960 , 6400 );
	struct inikbum vetinikbum[MAX_NAVESINIMIGAS_MESMOTIPO];
	struct tinimigossimples vetFlux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			vetMarco[MAX_NAVESINIMIGAS_MESMOTIPO],
			vetMeteoros[MAX_NAVESINIMIGAS_MESMOTIPO];
	float xaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			yaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO];
	int j;
	int xexplode, yexplode;
	float explode=-1, cont=0, yflux=0, ymarco=0, yMeteoros=0;
	int contadortiro[MAXTIRO];
	int tirox[MAXTIRO];
	int tiroy[MAXTIRO];
	int hh=0, hhh=0;
	int i,k,prox=0;
	int ymeteoros=0;
	int variaveltiro=0; 
	float explodeini=-1;
	// As vidas do jogador
    int vidas=LifP;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	//Incialização das Variaveis
	// Buffer p/ o sprintf
	char buffer [50];
	hh=0;
	for(j=99;j>=0;j--)
	{
		for(k=0;k<16;k++)
		{
			//vetinikbum[hh].explode = TIRO_DESTROI_CHEFE_TEST;
			vetMeteoros[hh].vidaini = TIRO_DESTROI_METEOROS;
			vetFlux[hh].vidaini = TIRO_DESTROI_FLUX;
			vetMarco[hh].vidaini = TIRO_DESTROI_MARCO;
			vetinikbum[hh].tiroinimigo = -1;
			vetMeteoros[hh].tiponave = Meteoros->MapGetTile(k,j);
			vetFlux[hh].tiponave = Flux->MapGetTile(k,j);
			vetMarco[hh].tiponave = Marco->MapGetTile(k,j);
			vetMeteoros[hh].x = vetMarco[hh].x = vetFlux[hh].x = k*64;
			vetMeteoros[hh].y = vetMarco[hh].y = vetFlux[hh].y = (-6400+j*64);
			yaceleraflux[hh] = xaceleraflux[hh] = 0;
			hh++;
		}
	}
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;hh++)
	{
		vetMeteoros[hh].tiponave = vetMarco[hh].tiponave = vetFlux[hh].tiponave = 0;
		xaceleraflux[hh] = yaceleraflux[hh] = (float)0;
		vetMeteoros[hh].vidaini = vetFlux[hh].vidaini = vetMarco[hh].vidaini = -1;
		vetinikbum[hh].tiroinimigo = -1;
	}
	hh=0;
	//Deixa as estrelas em posições aleatórias na tela
	for(i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
	//Inicializa os tiros
	for(i=0;i<MAXTIRO;i++)
	{
		contadortiro[i]=0;
		tirox[i]=0;
		tiroy[i]=0;
	}
	//Lugar de inicio da Mini Nave
	xtecla=500;
	ytecla=700;
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;

	inicia___vet_Meteoros();
	inicia___vet_Marco(vetMarco);

	// Laço Principal
	while(estadoatual==2 && prox!=1)
	{
		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);
        // Lógica: se pressiona ESC no jogo, deve ir para o menu de pausa
		//MENU PAUSA
        if(teclas[C2D2_ESC].pressionado)
			KBUM_TelaPausa(ymeteoros, tirox, tiroy, contadortiro, 465, -100, explode, xexplode, yexplode, buffer, vidas);
        if(teclas[C2D2_CIMA].ativo || teclas[C2D2_W].ativo)
			ytecla=ytecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_BAIXO].ativo || teclas[C2D2_S].ativo)
			ytecla=ytecla+MINI_NAVE_VELOCIDADE;
		if(teclas[C2D2_ESQUERDA].ativo || teclas[C2D2_A].ativo)
			xtecla=xtecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_DIREITA].ativo || teclas[C2D2_D].ativo)
			xtecla=xtecla+MINI_NAVE_VELOCIDADE;
		
		if(ytecla<32)
			ytecla=32;
		else if(ytecla>726)
			ytecla=726;
		// Limpa a tela com a cor de fundo atual
		C2D2_LimpaTela();
		//Movimentação horizontal dos Marcos
		IC_MARCO(vetMarco);
		KBUM_AtualizaEstrelas();
		KBUM_DesenhaEstrelas();

		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;
		if(ymeteoros==1024)
			ymeteoros=0;
		if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros-1024))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros-1024))
			explode++;

		//MapUpdateAnims();
		//Flux->MapMoveTo( 0 , (int)yflux);
		//Marco->MapMoveTo( 0 , (int)ymarco);
		//Meteoros->MapMoveTo( 0 , (int)yMeteoros);

		//desenhando os inimigos
		for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
		{
			//Meteoros
			if(vetMeteoros[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x,(int)(vetMeteoros[hhh].y+yMeteoros));
				IC_METEOROS(hhh,vetMeteoros,yMeteoros);
				pontos = atualizapts_e_explodeini(vetMeteoros,pontos,vetinikbum,hhh,yMeteoros);
			}
			//Flux
			if (vetFlux[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x,(int)(vetFlux[hhh].y+yflux));
				IC_FLUX(vetFlux,hhh,yflux,xaceleraflux,yaceleraflux,xtecla,ytecla);
				pontos = atualizapts_e_explodeini(vetFlux,pontos,vetinikbum,hhh,yflux,PONTOS_DESTROI_FLUX);
				
			}
			//Marco
			if (vetMarco[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMarco[hhh].tiponave-1, vetMarco[hhh].x,(int)(vetMarco[hhh].y+ymarco));
				pontos = atualizapts_e_explodeini(vetMarco,pontos,vetinikbum,hhh,ymarco,PONTOS_DESTROI_MARCO);
			}
			//Colisões
			//Meteoros
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini--;
				explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini--;
				explode++;
			}
			//Marco
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetMarco[hhh].tiponave-1, vetMarco[hhh].x, (int)(vetMarco[hhh].y+ymarco)))
			{
				vetMarco[hhh].vidaini--;
				explode++;
			}
			//Fim Colisão
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
		}
		
		//Tiro <loop de tiros com reinicialização>
		if(xtecla>0)
		{
			if(teclas[C2D2_ESPACO].ativo)
			{
				variaveltiro=variaveltiro+TIRO_MININAVE_VELOCIDADE;
				if(variaveltiro%DISTANCIA_TIRO==0)
				{
					CA2_TocaEfeito(etiro,0);
					hh++;
					if(hh==MAXTIRO)
						hh=0;
					tirox[hh]=xtecla;
					tiroy[hh]=ytecla;
				}
			}
		}
		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro[i]>tiroy[i])
			{
				contadortiro[i]=0;
				tirox[i]=0;
				tiroy[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida MARCO
				if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMarco[hhh].tiponave-1, vetMarco[hhh].x, (int)(vetMarco[hhh].y+ymarco)))
				{
					vetMarco[hhh].vidaini--;
					tirox[i]=-256;
				}
			}
			
		}
		//FIM TIRO
		//Mini Nave
		if(teclas[C2D2_BAIXO].ativo)
		{
			C2D2_DesenhaSprite(mininave1, 0, xtecla, ytecla);
			fogonave=0;
		}
		else if(teclas[C2D2_S].ativo)
		{
			C2D2_DesenhaSprite(mininave1, 0, xtecla, ytecla);
			fogonave=0;
		}
		else
		{
			C2D2_DesenhaSprite(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla);
			fogonave=(float)(fogonave+0.2);
			if((int)fogonave==5)
				fogonave=0;
		}
		//FIM MININAVE
		//Explosão da Mini-Nave
		if(explode==0)
		{
			xexplode=xtecla;
			yexplode=ytecla;
			xtecla=-256;
			CA2_TocaEfeito(eexplode,0);
		}
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		if(explode>=0)
			explode=(float)(explode+0.5);
		if(explode>7)
		{
			explode=-1;
			xtecla=500;
			ytecla=700;
			vidas--;
			cont=(float)(cont+0.25);
		}
		C2D2_DesenhaSprite(explodenave, (int)explodeini, xexplode, yexplode);
		//"APARECIMENTO"
		aparecemininave(&cont);
		//FIM Aparecimento
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 1", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
		C2D2_Sincroniza();
		yflux=yflux+(float)2; 
		ymarco=ymarco+(float)VELOCIDADE_MARCO;
		yMeteoros=yMeteoros+(float)VELOCIDADE_METEOROS;
		if (vidas==0)
			estadoatual=1;
		if(ymarco > 7200 && yflux > 7200)
			prox=1;
	}
	LifP=vidas;
	free(Flux);
	Flux = NULL;
	free(Marco);
	Marco = NULL;
	free(Meteoros);
	Meteoros = NULL;
	Ymet=ymeteoros;
	if(estadoatual !=1) KBUM_TiraEstrelasDaTela(xtecla,ytecla,1,contadortiro, tirox, tiroy);
}

void fase2()
{
	if(estadoatual !=1) trocaFase(1);
	//	motrafase("FASE 2");
	SDLMappy * Flux = new SDLMappy;
	SDLMappy * Marco = new SDLMappy;
	SDLMappy * Meteoros = new SDLMappy;
	Meteoros->LoadMap("./Fases/Fase2/meteoros.FMP" , 0 , 0 , 960 , 6400 );
	Flux->LoadMap("./Fases/Fase2/Flux.FMP" , 0 , 0 , 960 , 6400 );
	Marco->LoadMap("./Fases/Fase2/Marco.FMP" , 0 , 0 , 960 , 6400 );
	struct inikbum vetinikbum[MAX_NAVESINIMIGAS_MESMOTIPO];
	struct tinimigossimples vetFlux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			vetMarco[MAX_NAVESINIMIGAS_MESMOTIPO],
			vetMeteoros[MAX_NAVESINIMIGAS_MESMOTIPO];
	float xaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			yaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO];
	// vetexplodeini[MAX_NAVESINIMIGAS_MESMOTIPO];
	int j, indo = VAIDIREITA;
	int vidachefe=TIRO_DESTROI_BOSS_FASE2;
	int xexplode, yexplode;
	float explode=-1, cont=0, yflux=0, ymarco=0, yMeteoros=0, ychefe=0;
	int tiroinimigoX[TIROS_BOSS_FASE2];
	int tiroinimigoY[TIROS_BOSS_FASE2];
	int contadortiro[MAXTIRO];
	int tirox[MAXTIRO];
	int tiroy[MAXTIRO];
	int xinimigo=465, yinimigo=-100;
	int hh=0, hhh=0;
	int i,k,prox=0;
	int ymeteoros=Ymet;
	int variaveltiro=0; 
	float explodeini=-1;
	// As vidas do jogador
    int vidas=LifP;

	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	//Incialização das Variaveis
	// Buffer p/ o sprintf
	char buffer [50];
	hh=0;
	for(j=99;j>=0;j--)
	{
		for(k=0;k<16;k++)
		{
			//vetinikbum[hh].explode = TIRO_DESTROI_CHEFE_TEST;
			vetMeteoros[hh].vidaini = TIRO_DESTROI_METEOROS;
			vetFlux[hh].vidaini = TIRO_DESTROI_FLUX;
			vetMarco[hh].vidaini = TIRO_DESTROI_MARCO;
			vetinikbum[hh].tiroinimigo = -1;
			vetMeteoros[hh].tiponave = Meteoros->MapGetTile(k,j);
			vetFlux[hh].tiponave = Flux->MapGetTile(k,j);
			vetMarco[hh].tiponave = Marco->MapGetTile(k,j);
			vetMeteoros[hh].x = vetMarco[hh].x = vetFlux[hh].x = k*64;
			vetMeteoros[hh].y = vetMarco[hh].y = vetFlux[hh].y = (-6400+j*64);
			yaceleraflux[hh] = xaceleraflux[hh] = 0;
			hh++;
		}
	}
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;hh++)
	{
		vetMeteoros[hh].tiponave = vetMarco[hh].tiponave = vetFlux[hh].tiponave = 0;
		xaceleraflux[hh] = yaceleraflux[hh] = (float)0;
		vetMeteoros[hh].vidaini = vetFlux[hh].vidaini = vetMarco[hh].vidaini = -1;
		vetinikbum[hh].tiroinimigo = -1;
	}
	hh=0;
	i=0;
	int tiroInimigo = 0;
	while(i<6)
	{
		tiroinimigoX[i] = tiroinimigoY[i] = -5000;
		i++;
	}
	//Deixa as estrelas em posições aleatórias na tela
	for(i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
	//Inicializa os tiros
	for(i=0;i<MAXTIRO;i++)
	{
		contadortiro[i]=0;
		tirox[i]=0;
		tiroy[i]=0;
	}
	//Lugar de inicio da Mini Nave
	xtecla=500;
	ytecla=700;
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	float explodechefe=-1;

	inicia___vet_Meteoros();
	inicia___vet_Marco(vetMarco);

	// Laço Principal
	while(estadoatual==2 && prox!=1)
	{
		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);
        // Lógica: se pressiona ESC no jogo, deve ir para o menu de pausa
		//MENU PAUSA
        if(teclas[C2D2_ESC].pressionado)
			KBUM_TelaPausa(ymeteoros, tirox, tiroy, contadortiro, 465, -100, explode, xexplode, yexplode, buffer, vidas);


        if(teclas[C2D2_CIMA].ativo || teclas[C2D2_W].ativo)
			ytecla=ytecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_BAIXO].ativo || teclas[C2D2_S].ativo)
			ytecla=ytecla+MINI_NAVE_VELOCIDADE;
		if(teclas[C2D2_ESQUERDA].ativo || teclas[C2D2_A].ativo)
			xtecla=xtecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_DIREITA].ativo || teclas[C2D2_D].ativo)
			xtecla=xtecla+MINI_NAVE_VELOCIDADE;
		
		if(ytecla<32)
			ytecla=32;
		else if(ytecla>726)
			ytecla=726;
		// Limpa a tela com a cor de fundo atual
		C2D2_LimpaTela();
		//Movimentação horizontal dos Marcos
		if (ychefe < 7200)
			IC_MARCO(vetMarco);
		// Faz a lógica das estrelas
		for(i=0;i<50;i++)
		{
			// Testa se saiu da tela
			if((estrelas[i][1]=estrelas[i][1]+2) > 768)
			{
				// Coloca a estrela fora da tela
				estrelas[i][1]=0;
				// Calcula uma nova linha
				estrelas[i][0] = rand()%1030;
			}
		}
		// Desenha as estrelas
		C2D2P_Pontos(estrelas, 50, 255,255,255);

		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;
		if(ymeteoros==1024)
			ymeteoros=0;
		if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros-1024))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros-1024))
			explode++;

		//MapUpdateAnims();
		//Flux->MapMoveTo( 0 , (int)yflux);
		//Marco->MapMoveTo( 0 , (int)ymarco);
		//Meteoros->MapMoveTo( 0 , (int)yMeteoros);

		//desenhando os inimigos
		for(hhh=0;(ychefe < 7200) && (hhh<MAX_NAVESINIMIGAS_MESMOTIPO);hhh++)
		{
			//Meteoros
			if(vetMeteoros[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x,(int)(vetMeteoros[hhh].y+yMeteoros));
				IC_METEOROS(hhh,vetMeteoros,yMeteoros);
				pontos = atualizapts_e_explodeini(vetMeteoros,pontos,vetinikbum,hhh,yMeteoros);
			}
			//Flux
			if (vetFlux[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x,(int)(vetFlux[hhh].y+yflux));
				IC_FLUX(vetFlux,hhh,yflux,xaceleraflux,yaceleraflux,xtecla,ytecla);
				pontos = atualizapts_e_explodeini(vetFlux,pontos,vetinikbum,hhh,yflux,PONTOS_DESTROI_FLUX);
				
			}
			//Marco
			if (vetMarco[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMarco[hhh].tiponave-1, vetMarco[hhh].x,(int)(vetMarco[hhh].y+ymarco));
				pontos = atualizapts_e_explodeini(vetMarco,pontos,vetinikbum,hhh,ymarco,PONTOS_DESTROI_MARCO);
			}
			//Colisões
			//Meteoros
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini--;
				explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini--;
				explode++;
			}
			//Marco
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetMarco[hhh].tiponave-1, vetMarco[hhh].x, (int)(vetMarco[hhh].y+ymarco)))
			{
				vetMarco[hhh].vidaini--;
				explode++;
			}
			//Fim Colisão
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
		}
		
		//Tiro <loop de tiros com reinicialização>
		if(xtecla>0 && teclas[C2D2_ESPACO].ativo)
		{
			variaveltiro=variaveltiro+TIRO_MININAVE_VELOCIDADE;
			if(variaveltiro%DISTANCIA_TIRO==0)
			{
				CA2_TocaEfeito(etiro,0);
				hh++;
				if(hh==MAXTIRO)
					hh=0;
				tirox[hh]=xtecla;
				tiroy[hh]=ytecla;
			}
		}
		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro[i]>tiroy[i])
			{
				contadortiro[i]=0;
				tirox[i]=0;
				tiroy[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				if (ychefe < 7200)
				{
					//"vida" Meteoros
					if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
					{
						vetMeteoros[hhh].vidaini--;
						tirox[i]=-256;
					}
					//vida FLUX
					if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
					{
						vetFlux[hhh].vidaini--;
						tirox[i]=-256;
					}
					//vida MARCO
					if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMarco[hhh].tiponave-1, vetMarco[hhh].x, (int)(vetMarco[hhh].y+ymarco)))
					{
						vetMarco[hhh].vidaini--;
						tirox[i]=-256;
					}
				}
				//Chefe
				else if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, boss, 0, xinimigo, yinimigo))
				{
					vidachefe--;
					tirox[i]=-256;
				}
			}			
		}
		//FIM TIRO
		//Chefe e lógica
		if (ychefe < 7200)
			ychefe=ychefe+(float)2;
		else
		{
			if(yinimigo <= 33) yinimigo+= VELOCIDADE_BOSS_FASE2;
			else
			{
				if(tiroInimigo == 0)
				{
					tiroinimigoX[0] = 15 + xinimigo;
					tiroinimigoY[0] = yinimigo + 70;
				}
				else if(tiroInimigo == 20)
				{
					tiroinimigoX[1] = 63 + xinimigo;
					tiroinimigoY[1] = yinimigo + 70;
				}
				else if(tiroInimigo == 40)
				{
					tiroinimigoX[2] = 15 + xinimigo;
					tiroinimigoY[2] = yinimigo + 70;
				}
				else if(tiroInimigo == 60)
				{
					tiroinimigoX[3] = 63 + xinimigo;
					tiroinimigoY[3] = yinimigo + 70;
				}
				else if(tiroInimigo == 80)
				{
					tiroinimigoX[4] = 15 + xinimigo;
					tiroinimigoY[4] = yinimigo + 70;
				}
				else if(tiroInimigo == 100)
				{
					tiroinimigoX[5] = 63 + xinimigo;
					tiroinimigoY[5] = yinimigo + 70;
				}
				
				tiroinimigoY[0]+=VELOCIDADE_BOSS_FASE2*4;
				tiroinimigoY[1]+=VELOCIDADE_BOSS_FASE2*4;
				tiroinimigoY[2]+=VELOCIDADE_BOSS_FASE2*4;
				tiroinimigoY[3]+=VELOCIDADE_BOSS_FASE2*4;
				tiroinimigoY[4]+=VELOCIDADE_BOSS_FASE2*4;
				tiroinimigoY[5]+=VELOCIDADE_BOSS_FASE2*4;

				tiroInimigo+=VELOCIDADE_BOSS_FASE2*2;

				if(tiroInimigo > 1068)
				{
					tiroInimigo = 0;
					tiroinimigoY[0] = tiroinimigoY[1] = tiroinimigoY[2] = tiroinimigoY[3] = tiroinimigoY[4] = tiroinimigoY[5] = -5000;
				}

				C2D2_DesenhaSprite(tiroChefeFase2, 0, tiroinimigoX[0], tiroinimigoY[0]);
				C2D2_DesenhaSprite(tiroChefeFase2, 0, tiroinimigoX[1], tiroinimigoY[1]);
				C2D2_DesenhaSprite(tiroChefeFase2, 0, tiroinimigoX[2], tiroinimigoY[2]);
				C2D2_DesenhaSprite(tiroChefeFase2, 0, tiroinimigoX[3], tiroinimigoY[3]);
				C2D2_DesenhaSprite(tiroChefeFase2, 0, tiroinimigoX[4], tiroinimigoY[4]);
				C2D2_DesenhaSprite(tiroChefeFase2, 0, tiroinimigoX[5], tiroinimigoY[5]);

				if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, tiroChefeFase2, 0, tiroinimigoX[0], tiroinimigoY[0])) 
				{
					explode++;
					tiroinimigoX[0] = -200;
				}
				if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, tiroChefeFase2, 0, tiroinimigoX[1], tiroinimigoY[1]))
				{
					explode++;
					tiroinimigoX[1] = -200;
				}
				if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, tiroChefeFase2, 0, tiroinimigoX[2], tiroinimigoY[2])) 
				{
					explode++;
					tiroinimigoX[2] = -200;
				}
				if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, tiroChefeFase2, 0, tiroinimigoX[3], tiroinimigoY[3]))
				{
					explode++;
					tiroinimigoX[3] = -200;
				}
				if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, tiroChefeFase2, 0, tiroinimigoX[4], tiroinimigoY[4]))
				{
					explode++;
					tiroinimigoX[4] = -200;
				}
				if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, tiroChefeFase2, 0, tiroinimigoX[5], tiroinimigoY[5])) 
				{
					explode++;
					tiroinimigoX[5] = -200;
				}
			}

			if(xinimigo < 100) indo = VAIDIREITA;
			else if(xinimigo > (924 -93)) indo = VAIESQUERDA;

			if (indo == VAIESQUERDA) xinimigo-= VELOCIDADE_BOSS_FASE2;
			else if(indo == VAIDIREITA) xinimigo+=VELOCIDADE_BOSS_FASE2;

			C2D2_DesenhaSprite(boss, 0, xinimigo, yinimigo);

			if(vidachefe <=0)
			{
				explodechefe++;
				CA2_TocaEfeito(eexplode,0);
			}
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, boss, 0, xinimigo, yinimigo))
			{
				vidachefe--;
				explode++;
			}
			//FIM CHEFE
			//Explode CHEFE
			if(explodechefe > 7)
			{
				prox=1;
				pontos = pontos + PONTOS_DESTROI_BOSS_FASE2;
			}
			if(explodechefe >=0)
			{			
				C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo);
				C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo);
				C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo+40);
				C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo+40);
				C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+10, yinimigo+20);
				explodechefe=explodechefe+(float)0.5;
			}
			//FIM EXPLODE CHEFE
		}
		
		//Mini Nave
		if(teclas[C2D2_BAIXO].ativo)
		{
			C2D2_DesenhaSprite(mininave1, 0, xtecla, ytecla);
			fogonave=0;
		}
		else if(teclas[C2D2_S].ativo)
		{
			C2D2_DesenhaSprite(mininave1, 0, xtecla, ytecla);
			fogonave=0;
		}
		else
		{
			C2D2_DesenhaSprite(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla);
			fogonave=(float)(fogonave+0.2);
			if((int)fogonave==5)
				fogonave=0;
		}
		//FIM MININAVE
		//Explosão da Mini-Nave
		if(explode==0)
		{
			xexplode=xtecla;
			yexplode=ytecla;
			xtecla=-256;
			CA2_TocaEfeito(eexplode,0);
		}
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		if(explode>=0)
			explode=(float)(explode+0.5);
		if(explode>7)
		{
			explode=-1;
			xtecla=500;
			ytecla=700;
			vidas--;
			cont=(float)(cont+0.25);
		}
		C2D2_DesenhaSprite(explodenave, (int)explodeini, xexplode, yexplode);
		//"APARECIMENTO"
		aparecemininave(&cont);
		//FIM Aparecimento
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 2", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
		C2D2_Sincroniza();
		if (ychefe < 7200)
		{
			yflux=yflux+(float)2; 
			ymarco=ymarco+(float)VELOCIDADE_MARCO;
			yMeteoros=yMeteoros+(float)VELOCIDADE_METEOROS;
		}
		if (vidas==0)
			estadoatual=1;
	}
	Ymet = ymeteoros;
	LifP=vidas;
	free(Flux);
	Flux = NULL;
	free(Marco);
	Marco = NULL;
	free(Meteoros);
	Meteoros = NULL;
	Ymet = ymeteoros;
	if(estadoatual !=1) KBUM_TiraEstrelasDaTela(xtecla,ytecla,1,contadortiro, tirox, tiroy);
}

void fase3()
{
	if(estadoatual !=1) trocaFase(1);
	//	motrafase("FASE 3");
	SDLMappy * Flux = new SDLMappy;
	SDLMappy * Crywolves = new SDLMappy;
	SDLMappy * Tifiz = new SDLMappy;
	SDLMappy * Meteoros = new SDLMappy;
	Meteoros->LoadMap("./Fases/Fase3/meteoros.FMP" , 0 , 0 , 960 , 6400 );
	Flux->LoadMap("./Fases/Fase3/Flux.FMP" , 0 , 0 , 960 , 6400 );
	Crywolves->LoadMap("./Fases/Fase3/Crywolves.FMP" , 0 , 0 , 960 , 6400 );
	Tifiz->LoadMap("./Fases/Fase3/Tifiz.FMP" , 0 , 0 , 960 , 6400 );
	struct inikbum vetinikbum[MAX_NAVESINIMIGAS_MESMOTIPO];
	struct tinimigossimples vetFlux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			vetCrywolves[MAX_NAVESINIMIGAS_MESMOTIPO], vetTifiz[MAX_NAVESINIMIGAS_MESMOTIPO],
			vetMeteoros[MAX_NAVESINIMIGAS_MESMOTIPO];
	float xaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO], yaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO];
	// vetexplodeini[MAX_NAVESINIMIGAS_MESMOTIPO];
	int j;
	int vidachefe=TIRO_DESTROI_BOSS_FASE3;
	int xexplode, yexplode;
	float explode=-1, cont=0, yflux=0, yCrywolves=0, ychefe=0, yTifiz=0, yMeteoros=0;
	int contadortiro[MAXTIRO];
	int tirox[MAXTIRO];
	int tiroy[MAXTIRO];
	int xinimigo=465, yinimigo=-100;
	int hh=0, hhh=0;
	int i,k,prox=0;
	int ymeteoros=Ymet;
	int variaveltiro=0; 
	float explodeini=-1;
	// As vidas do jogador
    int vidas=LifP;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	//Incialização das Variaveis
	// Buffer p/ o sprintf
	char buffer [50];
	hh=0;
	for(j=99;j>=0;j--)
	{
		for(k=0;k<16;k++)
		{
			//vidas
			vetMeteoros[hh].vidaini = TIRO_DESTROI_METEOROS;
			vetFlux[hh].vidaini = TIRO_DESTROI_FLUX;
			vetCrywolves[hh].vidaini = TIRO_DESTROI_CRYWOLVES;
			vetTifiz[hh].vidaini = TIRO_DESTROI_TIFIZ;
			//variavel para mostrar a explosão
			vetinikbum[hh].tiroinimigo = -1;
			//tipo de nave
			vetMeteoros[hh].tiponave = Meteoros->MapGetTile(k,j);
			vetFlux[hh].tiponave = Flux->MapGetTile(k,j);
			vetCrywolves[hh].tiponave = Crywolves->MapGetTile(k,j);
			vetTifiz[hh].tiponave = Tifiz->MapGetTile(k,j);
			//posição da nave
			vetMeteoros[hh].x = vetTifiz[hh].x = vetCrywolves[hh].x = vetFlux[hh].x = k*64;
			vetMeteoros[hh].y = vetTifiz[hh].y = vetCrywolves[hh].y = vetFlux[hh].y = (-6400+j*64);
			//aceleração da flux
			yaceleraflux[hh] = xaceleraflux[hh] = 0;
			//incremento da posição do vetor
			hh++;
		}
	}
	//for para garantir q não havera coisas fora do lugar
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;hh++)
	{
		vetMeteoros[hh].tiponave = vetTifiz[hh].tiponave = vetCrywolves[hh].tiponave = vetFlux[hh].tiponave = 0;
		xaceleraflux[hh] = yaceleraflux[hh] = (float)0;
		vetMeteoros[hh].vidaini = vetTifiz[hh].vidaini = vetFlux[hh].vidaini = vetCrywolves[hh].vidaini = -1;
		vetinikbum[hh].tiroinimigo = -1;
	}
	hh=0;
	// Deixa as estrelas em posições aleatórias na tela
	for(i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
	//Inicializa os tiros
	for(i=0;i<MAXTIRO;i++)
	{
		contadortiro[i]=0;
		tirox[i]=0;
		tiroy[i]=0;
	}
	//Lugar de inicio da Mini Nave
	xtecla=500;
	ytecla=700;
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	float explodechefe=-1;

	inicia___vet_Meteoros();
	inicia___vet_TIFIZ(vetTifiz);
	inicia___vet_CRYWOLVES(vetCrywolves);

	// Laço Principal
	while(estadoatual==2 && prox!=1)
	{
		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);
        // Lógica: se pressiona ESC no jogo, deve ir para o menu de pausa
		//MENU PAUSA
        if(teclas[C2D2_ESC].pressionado)
			KBUM_TelaPausa(ymeteoros, tirox, tiroy, contadortiro, xinimigo, yinimigo, explode, xexplode, yexplode, buffer, vidas);
        if(teclas[C2D2_CIMA].ativo || teclas[C2D2_W].ativo)
			ytecla=ytecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_BAIXO].ativo || teclas[C2D2_S].ativo)
			ytecla=ytecla+MINI_NAVE_VELOCIDADE;
		if(teclas[C2D2_ESQUERDA].ativo || teclas[C2D2_A].ativo)
			xtecla=xtecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_DIREITA].ativo || teclas[C2D2_D].ativo)
			xtecla=xtecla+MINI_NAVE_VELOCIDADE;
		
		if(ytecla<32)
			ytecla=32;
		else if(ytecla>726)
			ytecla=726;
		// Limpa a tela com a cor de fundo atual
		C2D2_LimpaTela();
		// Faz a lógica das estrelas
		for(i=0;i<50;i++)
		{
			// Testa se saiu da tela
			if((estrelas[i][1]=estrelas[i][1]+2) > 768)
			{
				// Coloca a estrela fora da tela
				estrelas[i][1]=0;
				// Calcula uma nova linha
				estrelas[i][0] = rand()%1030;
			}
		}
		// Desenha as estrelas
		C2D2P_Pontos(estrelas, 50, 255,255,255);

		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;
		if(ymeteoros==1024)
			ymeteoros=0;
		if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros-1024))
			explode++;
		else if(C2D2_ColidiuSprites(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros-1024))
			explode++;

		//MapUpdateAnims();
		//Flux->MapMoveTo( 0 , (int)yflux);
		//Crywolves->MapMoveTo( 0 , (int)yCrywolves);
		//Tifiz->MapMoveTo(0, (int)yTifiz);
		//Meteoros->MapMoveTo( 0 , (int)yMeteoros);

		//desenhando os inimigos
		for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
		{
			//Meteoros
			if(vetMeteoros[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x,(int)(vetMeteoros[hhh].y+yMeteoros));
				IC_METEOROS(hhh,vetMeteoros,yMeteoros);
				pontos = atualizapts_e_explodeini(vetMeteoros,pontos,vetinikbum,hhh,yMeteoros);
			}
			//Flux
			if (vetFlux[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x,(int)(vetFlux[hhh].y+yflux));
				IC_FLUX(vetFlux,hhh,yflux,xaceleraflux,yaceleraflux,xtecla,ytecla);
				pontos = atualizapts_e_explodeini(vetFlux,pontos,vetinikbum,hhh,yflux,PONTOS_DESTROI_FLUX);
				
			}
			//Crywolves
			if (vetCrywolves[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetCrywolves[hhh].tiponave-1, vetCrywolves[hhh].x,(int)(vetCrywolves[hhh].y+yCrywolves));
				IC_CRYWOLVES(vetCrywolves,hhh);
				pontos = atualizapts_e_explodeini(vetCrywolves,pontos,vetinikbum,hhh,yCrywolves,PONTOS_DESTROI_CRYWOLVES);
			}
			//Tifiz
			if (vetTifiz[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetTifiz[hhh].tiponave-1, vetTifiz[hhh].x,(int)(vetTifiz[hhh].y+yTifiz));
				IC_TIFIZ(vetTifiz,hhh);
				pontos = atualizapts_e_explodeini(vetTifiz,pontos,vetinikbum,hhh,yTifiz,PONTOS_DESTROI_TIFIZ);
			}
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
			//Colisões
			//Meteoros
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini--;
				explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini--;
				explode++;
			}
			//Tifiz
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetTifiz[hhh].tiponave-1, vetTifiz[hhh].x, (int)(vetTifiz[hhh].y+yTifiz)))
			{
				vetTifiz[hhh].vidaini--;
				explode++;
			}
			//Crywolves
			if(C2D2_ColidiuSprites(mininave1, 0, xtecla, ytecla, naves_inimigos, vetCrywolves[hhh].tiponave-1, vetCrywolves[hhh].x, (int)(vetCrywolves[hhh].y+yCrywolves)))
			{
				vetCrywolves[hhh].vidaini--;
				explode++;
			}
			//Fim Colisão
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
		}
		
		//Tiro <loop de tiros com reinicialização>
		if(xtecla>0 && teclas[C2D2_ESPACO].ativo)
		{
			variaveltiro=variaveltiro+TIRO_MININAVE_VELOCIDADE;
			if(variaveltiro%DISTANCIA_TIRO==0)
			{
				CA2_TocaEfeito(etiro,0);
				hh++;
				if(hh==MAXTIRO)
					hh=0;
				tirox[hh]=xtecla;
				tiroy[hh]=ytecla;
			}
		}
		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro[i]>tiroy[i])
			{
				contadortiro[i]=0;
				tirox[i]=0;
				tiroy[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida CRYWOLVES
				if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetCrywolves[hhh].tiponave-1, vetCrywolves[hhh].x, (int)(vetCrywolves[hhh].y+yCrywolves)))
				{
					vetCrywolves[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida TIFIZ
				if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetTifiz[hhh].tiponave-1, vetTifiz[hhh].x, (int)(vetTifiz[hhh].y+yTifiz)))
				{
					vetTifiz[hhh].vidaini--;
					tirox[i]=-256;
				}
				//Chefe
				if(C2D2_ColidiuSprites(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, boss, 1, xinimigo, yinimigo))
				{
					vidachefe--;
					tirox[i]=-256;
				}
			}			
		}
		//FIM TIRO
		//Chefe e lógica
		if (ychefe < 7200)
			ychefe=ychefe+(float)2;
		else
		{
			C2D2_DesenhaSprite(boss, 1, xinimigo, yinimigo);
			if(xinimigo-6 > xtecla)
				xinimigo=xinimigo-VELOCIDADE_BOSS_FASE3;
			else if(xinimigo+6 < xtecla)
				xinimigo=xinimigo+VELOCIDADE_BOSS_FASE3;
			if(yinimigo-6 > ytecla)
				yinimigo=yinimigo-VELOCIDADE_BOSS_FASE3;
			else if(yinimigo+6 < ytecla)
				yinimigo=yinimigo+VELOCIDADE_BOSS_FASE3;
			if(vidachefe <=0)
			{
				explodechefe++;
				CA2_TocaEfeito(eexplode,0);
			}
		}
		if(C2D2_ColidiuSprites(mininave1, 1, xtecla, ytecla, boss, 1, xinimigo, yinimigo))
		{
			vidachefe--;
			explode++;
		}
		//FIM CHEFE
		//Explode CHEFE
		if(explodechefe > 7)
		{
			prox=1;
			pontos = pontos + PONTOS_DESTROI_BOSS_FASE3;
		}
		if(explodechefe >=0)
		{			
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+10, yinimigo+20);
			explodechefe=explodechefe+(float)0.5;
		}
		//FIM EXPLODE CHEFE
		//Mini Nave
		if(teclas[C2D2_BAIXO].ativo)
		{
			C2D2_DesenhaSprite(mininave1, 0, xtecla, ytecla);
			fogonave=0;
		}
		else if(teclas[C2D2_S].ativo)
		{
			C2D2_DesenhaSprite(mininave1, 0, xtecla, ytecla);
			fogonave=0;
		}
		else
		{
			C2D2_DesenhaSprite(mininave1, vetfogonave[(int)fogonave], xtecla, ytecla);
			fogonave=(float)(fogonave+0.2);
			if((int)fogonave==5)
				fogonave=0;
		}
		//FIM MININAVE
		//Explosão da Mini-Nave
		if(explode==0)
		{
			xexplode=xtecla;
			yexplode=ytecla;
			xtecla=-256;
			CA2_TocaEfeito(eexplode,0);
		}
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		if(explode>=0)
			explode=(float)(explode+0.5);
		if(explode>7)
		{
			explode=-1;
			xtecla=500;
			ytecla=700;
			vidas--;
			cont=(float)(cont+0.25);
		}
		C2D2_DesenhaSprite(explodenave, (int)explodeini, xexplode, yexplode);
		//"APARECIMENTO"
		aparecemininave(&cont);
		//FIM Aparecimento
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 3", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
		C2D2_Sincroniza();
		yflux=yflux+(float)2; 
		yCrywolves=yCrywolves+(float)VELOCIDADE_CRYWOLVES;
		yTifiz=yTifiz+(float)VELOCIDADE_TIFIZ;
		yMeteoros=yMeteoros+(float)VELOCIDADE_METEOROS;
		if (vidas==0)
			estadoatual=1;
	}
	LifP=vidas;
	free(Flux);
	Flux = NULL;
	free(Crywolves);
	Crywolves = NULL;
	free(Tifiz);
	Tifiz = NULL;
	free(Meteoros);
	Meteoros = NULL;
	LifP=vidas;
	Ymet = ymeteoros;
	if(estadoatual !=1) KBUM_TiraEstrelasDaTela(xtecla,ytecla,1,contadortiro, tirox, tiroy);
	//free(Chefe);
}

void fase4()
{
	if(estadoatual !=1) trocaFase(2);
	//	motrafase("FASE 4");
	SDLMappy * Flux = new SDLMappy;
	SDLMappy * Drake = new SDLMappy;
	SDLMappy * Meteoros = new SDLMappy;
	Meteoros->LoadMap("./Fases/Fase4/meteoros.FMP" , 0 , 0 , 960 , 6400 );
	Flux->LoadMap("./Fases/Fase4/Flux.FMP" , 0 , 0 , 960 , 6400 );
	Drake->LoadMap("./Fases/Fase4/Drake.FMP" , 0 , 0 , 960 , 6400 );
	struct inikbum vetinikbum[MAX_NAVESINIMIGAS_MESMOTIPO];
	struct tinimigossimples vetFlux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			vetDrake[MAX_NAVESINIMIGAS_MESMOTIPO],
			vetMeteoros[MAX_NAVESINIMIGAS_MESMOTIPO];
	float xaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			yaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO];
	// vetexplodeini[MAX_NAVESINIMIGAS_MESMOTIPO];
	int j;
	int vidachefe=TIRO_DESTROI_BOSS_FASE4;
	int xexplode, yexplode;
	float explode=-1, cont=0, yflux=0, yDrake=0, yMeteoros=0, ychefe=0;
	int contadortiro[MAXTIRO];
	int tirox[MAXTIRO];
	int tiroy[MAXTIRO];
	int xinimigo=465, yinimigo=-100;
	int hh=0, hhh=0;
	int i,k,prox=0;
	int ymeteoros=Ymet;
	int variaveltiro=0; 
	float explodeini=-1;
	// As vidas do jogador
    int vidas=LifP;

	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	//Incialização das Variaveis
	// Buffer p/ o sprintf
	char buffer [50];
	hh=0;
	for(j=99;j>=0;j--)
	{
		for(k=0;k<16;k++)
		{
			//vetinikbum[hh].explode = TIRO_DESTROI_CHEFE_TEST;
			vetMeteoros[hh].vidaini = TIRO_DESTROI_METEOROS;
			vetFlux[hh].vidaini = TIRO_DESTROI_FLUX;
			vetDrake[hh].vidaini = TIRO_DESTROI_DRAKE;
			vetinikbum[hh].tiroinimigo = -1;
			vetMeteoros[hh].tiponave = Meteoros->MapGetTile(k,j);
			vetFlux[hh].tiponave = Flux->MapGetTile(k,j);
			vetDrake[hh].tiponave = Drake->MapGetTile(k,j);
			vetMeteoros[hh].x = vetDrake[hh].x = vetFlux[hh].x = k*64;
			vetMeteoros[hh].y = vetDrake[hh].y = vetFlux[hh].y = (-6400+j*64);
			yaceleraflux[hh] = xaceleraflux[hh] = 0;
			hh++;
		}
	}
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;hh++)
	{
		vetMeteoros[hh].tiponave = vetDrake[hh].tiponave = vetFlux[hh].tiponave = 0;
		xaceleraflux[hh] = yaceleraflux[hh] = (float)0;
		vetMeteoros[hh].vidaini = vetFlux[hh].vidaini = vetDrake[hh].vidaini = -1;
		vetinikbum[hh].tiroinimigo = -1;
	}
	hh=0;
	// Deixa as estrelas em posições aleatórias na tela
	for(i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
	//Inicializa os tiros
	for(i=0;i<MAXTIRO;i++)
	{
		contadortiro[i]=0;
		tirox[i]=0;
		tiroy[i]=0;
	}
	//Lugar de inicio da Mini Nave
	xtecla=500;
	ytecla=700;
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	float explodechefe=-1;

	inicia___vet_Meteoros();

	// Laço Principal
	while(estadoatual==2 && prox!=1)
	{
		IC_DRAKE(vetDrake);
		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);
        // Lógica: se pressiona ESC no jogo, deve ir para o menu de pausa
		//MENU PAUSA
        if(teclas[C2D2_ESC].pressionado)
			KBUM_TelaPausa(ymeteoros, tirox, tiroy, contadortiro, 465, -100, explode, xexplode, yexplode, buffer, vidas);
        if(teclas[C2D2_CIMA].ativo || teclas[C2D2_W].ativo)
			ytecla=ytecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_BAIXO].ativo || teclas[C2D2_S].ativo)
			ytecla=ytecla+MINI_NAVE_VELOCIDADE;
		if(teclas[C2D2_ESQUERDA].ativo || teclas[C2D2_A].ativo)
			xtecla=xtecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_DIREITA].ativo || teclas[C2D2_D].ativo)
			xtecla=xtecla+MINI_NAVE_VELOCIDADE;
		
		if(ytecla<32)
			ytecla=32;
		else if(ytecla>726)
			ytecla=726;
		// Limpa a tela com a cor de fundo atual
		C2D2_LimpaTela();
		// Faz a lógica das estrelas
		for(i=0;i<50;i++)
		{
			// Testa se saiu da tela
			if((estrelas[i][1]=estrelas[i][1]+2) > 768)
			{
				// Coloca a estrela fora da tela
				estrelas[i][1]=0;
				// Calcula uma nova linha
				estrelas[i][0] = rand()%1030;
			}
		}
		// Desenha as estrelas
		C2D2P_Pontos(estrelas, 50, 255,255,255);

		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;
		if(ymeteoros==1024)
			ymeteoros=0;
		if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros-1024))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros-1024))
			explode++;

		//MapUpdateAnims();
		//Flux->MapMoveTo( 0 , (int)yflux);
		//Drake->MapMoveTo( 0 , (int)yDrake);
		//Meteoros->MapMoveTo( 0 , (int)yMeteoros);

		//desenhando os inimigos
		for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
		{
			//Meteoros
			if(vetMeteoros[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x,(int)(vetMeteoros[hhh].y+yMeteoros));
				IC_METEOROS(hhh,vetMeteoros,yMeteoros);
				pontos = atualizapts_e_explodeini(vetMeteoros,pontos,vetinikbum,hhh,yMeteoros);
			}
			//Flux
			if (vetFlux[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x,(int)(vetFlux[hhh].y+yflux));
				IC_FLUX(vetFlux,hhh,yflux,xaceleraflux,yaceleraflux,xtecla,ytecla);
				pontos = atualizapts_e_explodeini(vetFlux,pontos,vetinikbum,hhh,yflux,PONTOS_DESTROI_FLUX);
				
			}
			//Drake
			if (vetDrake[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetDrake[hhh].tiponave-1, vetDrake[hhh].x,(int)(vetDrake[hhh].y+yDrake));
				pontos = atualizapts_e_explodeini(vetDrake,pontos,vetinikbum,hhh,yDrake,PONTOS_DESTROI_DRAKE);
			}
			//Colisões
			//Meteoros
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini--;
				explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini--;
				explode++;
			}
			//Drake
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetDrake[hhh].tiponave-1, vetDrake[hhh].x, (int)(vetDrake[hhh].y+yDrake)))
			{
				vetDrake[hhh].vidaini--;
				explode++;
			}
			//Fim Colisão
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
		}
		
		//Tiro <loop de tiros com reinicialização>
		if(xtecla>0 && teclas[C2D2_ESPACO].ativo)
		{
			variaveltiro=variaveltiro+TIRO_MININAVE_VELOCIDADE;
			if(variaveltiro%DISTANCIA_TIRO==0)
			{
				CA2_TocaEfeito(etiro,0);
				hh++;
				if(hh==MAXTIRO)
					hh=0;
				tirox[hh]=xtecla;
				tiroy[hh]=ytecla;
			}
		}
		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro[i]>tiroy[i])
			{
				contadortiro[i]=0;
				tirox[i]=0;
				tiroy[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida DRAKE
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetDrake[hhh].tiponave-1, vetDrake[hhh].x, (int)(vetDrake[hhh].y+yDrake)))
				{
					vetDrake[hhh].vidaini--;
					tirox[i]=-256;
				}
				//Chefe
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, boss, 2, xinimigo, yinimigo))
				{
					vidachefe--;
					tirox[i]=-256;
				}
			}			
		}
		//FIM TIRO
		//Chefe e lógica
		if (ychefe < 7200)
			ychefe=ychefe+(float)2;
		else
		{
			C2D2_DesenhaSprite(boss, 2, xinimigo, yinimigo);
			if(xinimigo-6 > xtecla)
				xinimigo=xinimigo-VELOCIDADE_BOSS_FASE4;
			else if(xinimigo+6 < xtecla)
				xinimigo=xinimigo+VELOCIDADE_BOSS_FASE4;
			if(yinimigo-6 > ytecla)
				yinimigo=yinimigo-VELOCIDADE_BOSS_FASE4;
			else if(yinimigo+6 < ytecla)
				yinimigo=yinimigo+VELOCIDADE_BOSS_FASE4;
			if(vidachefe <=0)
			{
				explodechefe++;
				CA2_TocaEfeito(eexplode,0);
			}
		}
		if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, boss, 2, xinimigo, yinimigo))
		{
			vidachefe--;
			explode++;
		}
		//FIM CHEFE
		//Explode CHEFE
		if(explodechefe > 7)
		{
			prox=1;
			pontos = pontos + PONTOS_DESTROI_BOSS_FASE4;
		}
		if(explodechefe >=0)
		{			
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+10, yinimigo+20);
			explodechefe=explodechefe+(float)0.5;
		}
		//FIM EXPLODE CHEFE
		//Mini Nave
		if(teclas[C2D2_BAIXO].ativo)
		{
			C2D2_DesenhaSprite(mininave2, 0, xtecla, ytecla);
			fogonave=0;
		}
		else if(teclas[C2D2_S].ativo)
		{
			C2D2_DesenhaSprite(mininave2, 0, xtecla, ytecla);
			fogonave=0;
		}
		else
		{
			C2D2_DesenhaSprite(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla);
			fogonave=(float)(fogonave+0.2);
			if((int)fogonave==5)
				fogonave=0;
		}
		//FIM MININAVE
		//Explosão da Mini-Nave
		if(explode==0)
		{
			xexplode=xtecla;
			yexplode=ytecla;
			xtecla=-256;
			CA2_TocaEfeito(eexplode,0);
		}
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		if(explode>=0)
			explode=(float)(explode+0.5);
		if(explode>7)
		{
			explode=-1;
			xtecla=500;
			ytecla=700;
			vidas--;
			cont=(float)(cont+0.25);
		}
		C2D2_DesenhaSprite(explodenave, (int)explodeini, xexplode, yexplode);
		//"APARECIMENTO"
		aparecemininave(&cont);
		//FIM Aparecimento
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 4", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
		C2D2_Sincroniza();
		yflux=yflux+(float)2; 
		yDrake=yDrake+(float)VELOCIDADE_DRAKE;
		yMeteoros=yMeteoros+(float)VELOCIDADE_METEOROS;
		if (vidas==0)
			estadoatual=1;
	}
	LifP=vidas;
	free(Flux);
	free(Drake);
	free(Meteoros);
	Ymet = ymeteoros;
	if(estadoatual !=1) KBUM_TiraEstrelasDaTela(xtecla,ytecla,2,contadortiro, tirox, tiroy);
}

void fase5()
{
	if(estadoatual !=1) trocaFase(2);
	//	motrafase("FASE 5");
	SDLMappy * Flux = new SDLMappy;
	SDLMappy * BizoroX = new SDLMappy;
	SDLMappy * Drake = new SDLMappy;
	SDLMappy * Meteoros = new SDLMappy;
	Meteoros->LoadMap("./Fases/Fase5/meteoros.FMP" , 0 , 0 , 960 , 6400 );
	Flux->LoadMap("./Fases/Fase5/Flux.FMP" , 0 , 0 , 960 , 6400 );
	BizoroX->LoadMap("./Fases/Fase5/BizoroX.FMP" , 0 , 0 , 960 , 6400 );
	Drake->LoadMap("./Fases/Fase5/Drake.FMP" , 0 , 0 , 960 , 6400 );
	struct inikbum vetinikbum[MAX_NAVESINIMIGAS_MESMOTIPO];
	struct tinimigossimples vetFlux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			vetBizoroX[MAX_NAVESINIMIGAS_MESMOTIPO], vetDrake[MAX_NAVESINIMIGAS_MESMOTIPO],
			vetMeteoros[MAX_NAVESINIMIGAS_MESMOTIPO];
	float xaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO], yaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO];
	// vetexplodeini[MAX_NAVESINIMIGAS_MESMOTIPO];
	int j;
	int vidachefe=TIRO_DESTROI_BOSS_FASE5;
	int xexplode, yexplode;
	float explode=-1, cont=0, yflux=0, yBizoroX=0, ychefe=0, yDrake=0, yMeteoros=0;
	int contadortiro[MAXTIRO];
	int tirox[MAXTIRO];
	int tiroy[MAXTIRO];
	int xinimigo=465, yinimigo=-100;
	int hh=0, hhh=0;
	int i,k,prox=0;
	int ymeteoros=Ymet;
	int variaveltiro=0; 
	float explodeini=-1;
	// As vidas do jogador
    int vidas=LifP;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	//Incialização das Variaveis
	// Buffer p/ o sprintf
	char buffer [50];
	hh=0;
	for(j=99;j>=0;j--)
	{
		for(k=0;k<16;k++)
		{
			//vidas
			vetMeteoros[hh].vidaini = TIRO_DESTROI_METEOROS;
			vetFlux[hh].vidaini = TIRO_DESTROI_FLUX;
			vetBizoroX[hh].vidaini = TIRO_DESTROI_BIZOROX;
			vetDrake[hh].vidaini = TIRO_DESTROI_DRAKE;
			//variavel para mostrar a explosão
			vetinikbum[hh].tiroinimigo = -1;
			//tipo de nave
			vetMeteoros[hh].tiponave = Meteoros->MapGetTile(k,j);
			vetFlux[hh].tiponave = Flux->MapGetTile(k,j);
			vetBizoroX[hh].tiponave = BizoroX->MapGetTile(k,j);
			vetDrake[hh].tiponave = Drake->MapGetTile(k,j);
			//posição da nave
			vetMeteoros[hh].x = vetDrake[hh].x = vetBizoroX[hh].x = vetFlux[hh].x = k*64;
			vetMeteoros[hh].y = vetDrake[hh].y = vetBizoroX[hh].y = vetFlux[hh].y = (-6400+j*64);
			//aceleração da flux
			yaceleraflux[hh] = xaceleraflux[hh] = 0;
			//incremento da posição do vetor
			hh++;
		}
	}
	//for para garantir q não havera coisas fora do lugar
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;hh++)
	{
		vetMeteoros[hh].tiponave = vetDrake[hh].tiponave = vetBizoroX[hh].tiponave = vetFlux[hh].tiponave = 0;
		xaceleraflux[hh] = yaceleraflux[hh] = (float)0;
		vetMeteoros[hh].vidaini = vetDrake[hh].vidaini = vetFlux[hh].vidaini = vetBizoroX[hh].vidaini = -1;
		vetinikbum[hh].tiroinimigo = -1;
	}
	hh=0;
	// Deixa as estrelas em posições aleatórias na tela
	for(i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
	//Inicializa os tiros
	for(i=0;i<MAXTIRO;i++)
	{
		contadortiro[i]=0;
		tirox[i]=0;
		tiroy[i]=0;
	}
	//Lugar de inicio da Mini Nave
	xtecla=500;
	ytecla=700;
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	float explodechefe=-1;

	inicia___vet_Meteoros();

	// Laço Principal
	while(estadoatual==2 && prox!=1)
	{
		IC_DRAKE(vetDrake);
		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);
        // Lógica: se pressiona ESC no jogo, deve ir para o menu de pausa
		//MENU PAUSA
        if(teclas[C2D2_ESC].pressionado)
			KBUM_TelaPausa(ymeteoros, tirox, tiroy, contadortiro, xinimigo, yinimigo, explode, xexplode, yexplode, buffer, vidas);
        if(teclas[C2D2_CIMA].ativo || teclas[C2D2_W].ativo)
			ytecla=ytecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_BAIXO].ativo || teclas[C2D2_S].ativo)
			ytecla=ytecla+MINI_NAVE_VELOCIDADE;
		if(teclas[C2D2_ESQUERDA].ativo || teclas[C2D2_A].ativo)
			xtecla=xtecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_DIREITA].ativo || teclas[C2D2_D].ativo)
			xtecla=xtecla+MINI_NAVE_VELOCIDADE;
		
		if(ytecla<32)
			ytecla=32;
		else if(ytecla>726)
			ytecla=726;
		// Limpa a tela com a cor de fundo atual
		C2D2_LimpaTela();
		// Faz a lógica das estrelas
		for(i=0;i<50;i++)
		{
			// Testa se saiu da tela
			if((estrelas[i][1]=estrelas[i][1]+2) > 768)
			{
				// Coloca a estrela fora da tela
				estrelas[i][1]=0;
				// Calcula uma nova linha
				estrelas[i][0] = rand()%1030;
			}
		}
		// Desenha as estrelas
		C2D2P_Pontos(estrelas, 50, 255,255,255);

		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;
		if(ymeteoros==1024)
			ymeteoros=0;
		if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros-1024))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros-1024))
			explode++;

		//MapUpdateAnims();
		//Flux->MapMoveTo( 0 , (int)yflux);
		//BizoroX->MapMoveTo( 0 , (int)yBizoroX);
		//Drake->MapMoveTo(0, (int)yDrake);
		//Meteoros->MapMoveTo( 0 , (int)yMeteoros);

		//desenhando os inimigos
		for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
		{
			//Meteoros
			if(vetMeteoros[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x,(int)(vetMeteoros[hhh].y+yMeteoros));
				IC_METEOROS(hhh,vetMeteoros,yMeteoros);
				pontos = atualizapts_e_explodeini(vetMeteoros,pontos,vetinikbum,hhh,yMeteoros);
			}
			//Flux
			if (vetFlux[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x,(int)(vetFlux[hhh].y+yflux));
				IC_FLUX(vetFlux,hhh,yflux,xaceleraflux,yaceleraflux,xtecla,ytecla);
				pontos = atualizapts_e_explodeini(vetFlux,pontos,vetinikbum,hhh,yflux,PONTOS_DESTROI_FLUX);
				
			}
			//BizoroX
			if (vetBizoroX[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetBizoroX[hhh].tiponave-1, vetBizoroX[hhh].x,(int)(vetBizoroX[hhh].y+yBizoroX));
				pontos = atualizapts_e_explodeini(vetBizoroX,pontos,vetinikbum,hhh,yBizoroX,PONTOS_DESTROI_BIZOROX);
			}
			//Drake
			if (vetDrake[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetDrake[hhh].tiponave-1, vetDrake[hhh].x,(int)(vetDrake[hhh].y+yDrake));
				pontos = atualizapts_e_explodeini(vetDrake,pontos,vetinikbum,hhh,yDrake,PONTOS_DESTROI_DRAKE);
			}
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
			//Colisões
			//Meteoros
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini--;
				explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini--;
				explode++;
			}
			//Drake
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetDrake[hhh].tiponave-1, vetDrake[hhh].x, (int)(vetDrake[hhh].y+yDrake)))
			{
				vetDrake[hhh].vidaini--;
				explode++;
			}
			//BizoroX
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetBizoroX[hhh].tiponave-1, vetBizoroX[hhh].x, (int)(vetBizoroX[hhh].y+yBizoroX)))
			{
				vetBizoroX[hhh].vidaini--;
				explode++;
			}
			//Fim Colisão
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
		}
		
		//Tiro <loop de tiros com reinicialização>
		if(xtecla>0 && teclas[C2D2_ESPACO].ativo)
		{
			variaveltiro=variaveltiro+TIRO_MININAVE_VELOCIDADE;
			if(variaveltiro%DISTANCIA_TIRO==0)
			{
				CA2_TocaEfeito(etiro,0);
				hh++;
				if(hh==MAXTIRO)
					hh=0;
				tirox[hh]=xtecla;
				tiroy[hh]=ytecla;
			}
		}
		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro[i]>tiroy[i])
			{
				contadortiro[i]=0;
				tirox[i]=0;
				tiroy[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida BIZOROX
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetBizoroX[hhh].tiponave-1, vetBizoroX[hhh].x, (int)(vetBizoroX[hhh].y+yBizoroX)))
				{
					vetBizoroX[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida DRAKE
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetDrake[hhh].tiponave-1, vetDrake[hhh].x, (int)(vetDrake[hhh].y+yDrake)))
				{
					vetDrake[hhh].vidaini--;
					tirox[i]=-256;
				}
				//Chefe
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, boss, 3, xinimigo, yinimigo))
				{
					vidachefe--;
					tirox[i]=-256;
				}
			}			
		}
		//FIM TIRO
		//Chefe e lógica
		if (ychefe < 7200)
			ychefe=ychefe+(float)2;
		else
		{
			C2D2_DesenhaSprite(boss, 3, xinimigo, yinimigo);
			if(xinimigo-6 > xtecla)
				xinimigo=xinimigo-VELOCIDADE_BOSS_FASE5;
			else if(xinimigo+6 < xtecla)
				xinimigo=xinimigo+VELOCIDADE_BOSS_FASE5;
			if(yinimigo-6 > ytecla)
				yinimigo=yinimigo-VELOCIDADE_BOSS_FASE5;
			else if(yinimigo+6 < ytecla)
				yinimigo=yinimigo+VELOCIDADE_BOSS_FASE5;
			if(vidachefe <=0)
			{
				explodechefe++;
				CA2_TocaEfeito(eexplode,0);
			}
		}
		if(C2D2_ColidiuSprites(mininave2, 1, xtecla, ytecla, boss, 3, xinimigo, yinimigo))
		{
			vidachefe--;
			explode++;
		}
		//FIM CHEFE
		//Explode CHEFE
		if(explodechefe > 7)
		{
			prox=1;
			pontos = pontos + PONTOS_DESTROI_BOSS_FASE5;
		}
		if(explodechefe >=0)
		{			
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+10, yinimigo+20);
			explodechefe=explodechefe+(float)0.5;
		}
		//FIM EXPLODE CHEFE
		//Mini Nave
		if(teclas[C2D2_BAIXO].ativo)
		{
			C2D2_DesenhaSprite(mininave2, 0, xtecla, ytecla);
			fogonave=0;
		}
		else if(teclas[C2D2_S].ativo)
		{
			C2D2_DesenhaSprite(mininave2, 0, xtecla, ytecla);
			fogonave=0;
		}
		else
		{
			C2D2_DesenhaSprite(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla);
			fogonave=(float)(fogonave+0.2);
			if((int)fogonave==5)
				fogonave=0;
		}
		//FIM MININAVE
		//Explosão da Mini-Nave
		if(explode==0)
		{
			xexplode=xtecla;
			yexplode=ytecla;
			xtecla=-256;
			CA2_TocaEfeito(eexplode,0);
		}
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		if(explode>=0)
			explode=(float)(explode+0.5);
		if(explode>7)
		{
			explode=-1;
			xtecla=500;
			ytecla=700;
			vidas--;
			cont=(float)(cont+0.25);
		}
		C2D2_DesenhaSprite(explodenave, (int)explodeini, xexplode, yexplode);
		//"APARECIMENTO"
		aparecemininave(&cont);
		//FIM Aparecimento
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 5", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
		C2D2_Sincroniza();
		yflux=yflux+(float)2; 
		yBizoroX=yBizoroX+(float)VELOCIDADE_BIZOROX;
		yDrake=yDrake+(float)VELOCIDADE_DRAKE;
		yMeteoros=yMeteoros+(float)VELOCIDADE_METEOROS;
		if (vidas==0)
			estadoatual=1;
	}
	LifP=vidas;
	free(Flux);
	free(BizoroX);
	free(Drake);
	free(Meteoros);
	Ymet = ymeteoros;
	if(estadoatual !=1) KBUM_TiraEstrelasDaTela(xtecla,ytecla,2,contadortiro, tirox, tiroy);
}

void fase6()
{
	if(estadoatual !=1) trocaFase(2);
	//	motrafase("FASE 6");
	SDLMappy * Flux = new SDLMappy;
	SDLMappy * PurpleReavens = new SDLMappy;
	SDLMappy * Meteoros = new SDLMappy;
	Meteoros->LoadMap("./Fases/Fase6/meteoros.FMP" , 0 , 0 , 960 , 6400 );
	Flux->LoadMap("./Fases/Fase6/Flux.FMP" , 0 , 0 , 960 , 6400 );
	PurpleReavens->LoadMap("./Fases/Fase6/PurpleReavens.FMP" , 0 , 0 , 960 , 6400 );
	struct inikbum vetinikbum[MAX_NAVESINIMIGAS_MESMOTIPO];
	struct tinimigossimples vetFlux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			vetPurpleReavens[MAX_NAVESINIMIGAS_MESMOTIPO],
			vetMeteoros[MAX_NAVESINIMIGAS_MESMOTIPO];
	float xaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			yaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO];
	// vetexplodeini[MAX_NAVESINIMIGAS_MESMOTIPO];
	int j;
	int vidachefe=TIRO_DESTROI_BOSS_FASE6;
	int xexplode, yexplode;
	float explode=-1, cont=0, yflux=0, yPurpleReavens=0, yMeteoros=0, ychefe=0;
	int contadortiro[MAXTIRO];
	int tirox[MAXTIRO];
	int tiroy[MAXTIRO];
	int xinimigo=465, yinimigo=-100;
	int hh=0, hhh=0;
	int i,k,prox=0;
	int ymeteoros=Ymet;
	int variaveltiro=0; 
	float explodeini=-1;
	// As vidas do jogador
    int vidas=LifP;

	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	//Incialização das Variaveis
	// Buffer p/ o sprintf
	char buffer [50];
	hh=0;
	for(j=99;j>=0;j--)
	{
		for(k=0;k<16;k++)
		{
			//vetinikbum[hh].explode = TIRO_DESTROI_CHEFE_TEST;
			vetMeteoros[hh].vidaini = TIRO_DESTROI_METEOROS;
			vetFlux[hh].vidaini = TIRO_DESTROI_FLUX;
			vetPurpleReavens[hh].vidaini = TIRO_DESTROI_PURPLEREAVENS;
			vetinikbum[hh].tiroinimigo = -1;
			vetMeteoros[hh].tiponave = Meteoros->MapGetTile(k,j);
			vetFlux[hh].tiponave = Flux->MapGetTile(k,j);
			vetPurpleReavens[hh].tiponave = PurpleReavens->MapGetTile(k,j);
			vetMeteoros[hh].x = vetPurpleReavens[hh].x = vetFlux[hh].x = k*64;
			vetMeteoros[hh].y = vetPurpleReavens[hh].y = vetFlux[hh].y = (-6400+j*64);
			yaceleraflux[hh] = xaceleraflux[hh] = 0;
			hh++;
		}
	}
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;hh++)
	{
		vetMeteoros[hh].tiponave = vetPurpleReavens[hh].tiponave = vetFlux[hh].tiponave = 0;
		xaceleraflux[hh] = yaceleraflux[hh] = (float)0;
		vetMeteoros[hh].vidaini = vetFlux[hh].vidaini = vetPurpleReavens[hh].vidaini = -1;
		vetinikbum[hh].tiroinimigo = -1;
	}
	hh=0;
	// Deixa as estrelas em posições aleatórias na tela
	for(i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
	//Inicializa os tiros
	for(i=0;i<MAXTIRO;i++)
	{
		contadortiro[i]=0;
		tirox[i]=0;
		tiroy[i]=0;
	}
	//Lugar de inicio da Mini Nave
	xtecla=500;
	ytecla=700;
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	float explodechefe=-1;

	inicia___vet_Meteoros();
	IC_associaXY(vetPurpleReavens);

	// Laço Principal
	while(estadoatual==2 && prox!=1)
	{
		IC_PURPLEREAVENS(vetPurpleReavens,yPurpleReavens);
		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);
        // Lógica: se pressiona ESC no jogo, deve ir para o menu de pausa
		//MENU PAUSA
        if(teclas[C2D2_ESC].pressionado)
			KBUM_TelaPausa(ymeteoros, tirox, tiroy, contadortiro, 465, -100, explode, xexplode, yexplode, buffer, vidas);
        if(teclas[C2D2_CIMA].ativo || teclas[C2D2_W].ativo)
			ytecla=ytecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_BAIXO].ativo || teclas[C2D2_S].ativo)
			ytecla=ytecla+MINI_NAVE_VELOCIDADE;
		if(teclas[C2D2_ESQUERDA].ativo || teclas[C2D2_A].ativo)
			xtecla=xtecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_DIREITA].ativo || teclas[C2D2_D].ativo)
			xtecla=xtecla+MINI_NAVE_VELOCIDADE;
		
		if(ytecla<32)
			ytecla=32;
		else if(ytecla>726)
			ytecla=726;
		// Limpa a tela com a cor de fundo atual
		C2D2_LimpaTela();
		// Faz a lógica das estrelas
		for(i=0;i<50;i++)
		{
			// Testa se saiu da tela
			if((estrelas[i][1]=estrelas[i][1]+2) > 768)
			{
				// Coloca a estrela fora da tela
				estrelas[i][1]=0;
				// Calcula uma nova linha
				estrelas[i][0] = rand()%1030;
			}
		}
		// Desenha as estrelas
		C2D2P_Pontos(estrelas, 50, 255,255,255);

		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;
		if(ymeteoros==1024)
			ymeteoros=0;
		if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros-1024))
			explode++;
		else if(C2D2_ColidiuSprites(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros-1024))
			explode++;

		//MapUpdateAnims();
		//Flux->MapMoveTo( 0 , (int)yflux);
		//PurpleReavens->MapMoveTo( 0 , (int)yPurpleReavens);
		//Meteoros->MapMoveTo( 0 , (int)yMeteoros);

		//desenhando os inimigos
		for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
		{
			//Meteoros
			if(vetMeteoros[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x,(int)(vetMeteoros[hhh].y+yMeteoros));
				IC_METEOROS(hhh,vetMeteoros,yMeteoros);
				pontos = atualizapts_e_explodeini(vetMeteoros,pontos,vetinikbum,hhh,yMeteoros);
			}
			//Flux
			if (vetFlux[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x,(int)(vetFlux[hhh].y+yflux));
				IC_FLUX(vetFlux,hhh,yflux,xaceleraflux,yaceleraflux,xtecla,ytecla);
				pontos = atualizapts_e_explodeini(vetFlux,pontos,vetinikbum,hhh,yflux,PONTOS_DESTROI_FLUX);
				
			}
			//PurpleReavens
			if (vetPurpleReavens[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetPurpleReavens[hhh].tiponave-1, vetPurpleReavens[hhh].x,(int)(vetPurpleReavens[hhh].y+yPurpleReavens));
				pontos = atualizapts_e_explodeini(vetPurpleReavens,pontos,vetinikbum,hhh,yPurpleReavens,PONTOS_DESTROI_PURPLEREAVENS);
			}
			//Colisões
			//Meteoros
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini--;
				explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini--;
				explode++;
			}
			//PurpleReavens
			if(C2D2_ColidiuSprites(mininave2, 0, xtecla, ytecla, naves_inimigos, vetPurpleReavens[hhh].tiponave-1, vetPurpleReavens[hhh].x, (int)(vetPurpleReavens[hhh].y+yPurpleReavens)))
			{
				vetPurpleReavens[hhh].vidaini--;
				explode++;
			}
			//Fim Colisão
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
		}
		
		//Tiro <loop de tiros com reinicialização>
		if(xtecla>0 && teclas[C2D2_ESPACO].ativo)
		{
			variaveltiro=variaveltiro+TIRO_MININAVE_VELOCIDADE;
			if(variaveltiro%DISTANCIA_TIRO==0)
			{
				CA2_TocaEfeito(etiro,0);
				hh++;
				if(hh==MAXTIRO)
					hh=0;
				tirox[hh]=xtecla;
				tiroy[hh]=ytecla;
			}
		}
		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro[i]>tiroy[i])
			{
				contadortiro[i]=0;
				tirox[i]=0;
				tiroy[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida PURPLEREAVENS
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetPurpleReavens[hhh].tiponave-1, vetPurpleReavens[hhh].x, (int)(vetPurpleReavens[hhh].y+yPurpleReavens)))
				{
					vetPurpleReavens[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida Chefe
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, boss, 0, xinimigo-AJUSTE_X_BOSS_FASE6, yinimigo))
				{
					vidachefe--;
					tirox[i]=-256;
				}
			}			
		}
		//FIM TIRO
		//Chefe e lógica
		if (ychefe < 7200)
			ychefe=ychefe+(float)2;
		else
		{
			C2D2_DesenhaSprite(boss, 0, xinimigo-AJUSTE_X_BOSS_FASE6, yinimigo);
			if(xinimigo -AJUSTE_X_BOSS_FASE6+AJUSTE_PADRAO_COLISAO> xtecla)
				xinimigo=xinimigo-VELOCIDADE_BOSS_FASE6;
			else if(xinimigo +AJUSTE_X_BOSS_FASE6-AJUSTE_PADRAO_COLISAO< xtecla)
				xinimigo=xinimigo+VELOCIDADE_BOSS_FASE6;
			if(yinimigo - AJUSTE_Y_BOSS_E_SUPERBOSS_TODAS_AS_FASES> ytecla)
				yinimigo=yinimigo-VELOCIDADE_BOSS_FASE6;
			else if(yinimigo+ AJUSTE_Y_BOSS_E_SUPERBOSS_TODAS_AS_FASES< ytecla)
				yinimigo=yinimigo+VELOCIDADE_BOSS_FASE6;
			if(vidachefe <=0)
			{
				explodechefe++;
				CA2_TocaEfeito(eexplode,0);
			}
		}
		if(C2D2_ColidiuSprites(mininave2, 1, xtecla, ytecla, boss, 0, xinimigo-AJUSTE_X_BOSS_FASE6, yinimigo))
		{
			vidachefe--;
			explode++;
		}
		//FIM CHEFE
		//Explode CHEFE
		if(explodechefe > 7)
		{
			prox=1;
			pontos = pontos + PONTOS_DESTROI_BOSS_FASE6;
		}
		if(explodechefe >=0)
		{			
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+10, yinimigo+20);
			explodechefe=explodechefe+(float)0.5;
		}
		//FIM EXPLODE CHEFE
		//Mini Nave
		if(teclas[C2D2_BAIXO].ativo)
		{
			C2D2_DesenhaSprite(mininave2, 0, xtecla, ytecla);
			fogonave=0;
		}
		else if(teclas[C2D2_S].ativo)
		{
			C2D2_DesenhaSprite(mininave2, 0, xtecla, ytecla);
			fogonave=0;
		}
		else
		{
			C2D2_DesenhaSprite(mininave2, vetfogonave[(int)fogonave], xtecla, ytecla);
			fogonave=(float)(fogonave+0.2);
			if((int)fogonave==5)
				fogonave=0;
		}
		//FIM MININAVE
		//Explosão da Mini-Nave
		if(explode==0)
		{
			xexplode=xtecla;
			yexplode=ytecla;
			xtecla=-256;
			CA2_TocaEfeito(eexplode,0);
		}
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		if(explode>=0)
			explode=(float)(explode+0.5);
		if(explode>7)
		{
			explode=-1;
			xtecla=500;
			ytecla=700;
			vidas--;
			cont=(float)(cont+0.25);
		}
		C2D2_DesenhaSprite(explodenave, (int)explodeini, xexplode, yexplode);
		//"APARECIMENTO"
		aparecemininave(&cont);
		//FIM Aparecimento
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 6", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
		C2D2_Sincroniza();
		yflux=yflux+(float)2; 
		yPurpleReavens=yPurpleReavens+(float)VELOCIDADE_PURPLEREAVENS;
		yMeteoros=yMeteoros+(float)VELOCIDADE_METEOROS;
		if (vidas==0)
			estadoatual=1;
	}
	LifP=vidas;
	free(Flux);
	free(PurpleReavens);
	free(Meteoros);
	Ymet = ymeteoros;
	if(estadoatual !=1) KBUM_TiraEstrelasDaTela(xtecla,ytecla,2,contadortiro, tirox, tiroy);
}

void fase7()
{
	if(estadoatual !=1) trocaFase(3);
	//	motrafase("FASE 7");
	SDLMappy * Flux = new SDLMappy;
	SDLMappy * ChaosKnight = new SDLMappy;
	SDLMappy * PurpleReavens = new SDLMappy;
	SDLMappy * Meteoros = new SDLMappy;
	Meteoros->LoadMap("./Fases/Fase7/meteoros.FMP" , 0 , 0 , 960 , 6400 );
	Flux->LoadMap("./Fases/Fase7/Flux.FMP" , 0 , 0 , 960 , 6400 );
	ChaosKnight->LoadMap("./Fases/Fase7/ChaosKnight.FMP" , 0 , 0 , 960 , 6400 );
	PurpleReavens->LoadMap("./Fases/Fase7/PurpleReavens.FMP" , 0 , 0 , 960 , 6400 );
	struct inikbum vetinikbum[MAX_NAVESINIMIGAS_MESMOTIPO];
	struct tinimigossimples vetFlux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			vetChaosKnight[MAX_NAVESINIMIGAS_MESMOTIPO], vetPurpleReavens[MAX_NAVESINIMIGAS_MESMOTIPO],
			vetMeteoros[MAX_NAVESINIMIGAS_MESMOTIPO];
	float xaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO], yaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO];
	// vetexplodeini[MAX_NAVESINIMIGAS_MESMOTIPO];
	int j,XDESLOCATIRO2=12,YDESLOCATIRO2=21;
	int vidachefe=TIRO_DESTROI_SUPERBOSS_FASE7;
	int xexplode, yexplode;
	float explode=-1, cont=0, yflux=0, yChaosKnight=0, ychefe=0, yPurpleReavens=0, yMeteoros=0;
	int contadortiro[MAXTIRO],contadortiro2[MAXTIRO];
	int tirox[MAXTIRO],tirox2[MAXTIRO];
	int tiroy[MAXTIRO],tiroy2[MAXTIRO];
	int xinimigo=465, yinimigo=-250;
	int hh=0, hhh=0;
	int i,k,prox=0;
	int ymeteoros=Ymet;
	int variaveltiro=0; 
	float explodeini=-1;
	// As vidas do jogador
    int vidas=LifP;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	//Incialização das Variaveis
	// Buffer p/ o sprintf
	char buffer [50];
	hh=0;
	for(j=99;j>=0;j--)
	{
		for(k=0;k<16;k++)
		{
			//vidas
			vetMeteoros[hh].vidaini = TIRO_DESTROI_METEOROS;
			vetFlux[hh].vidaini = TIRO_DESTROI_FLUX;
			vetChaosKnight[hh].vidaini = TIRO_DESTROI_CHAOSKNIGHT;
			vetPurpleReavens[hh].vidaini = TIRO_DESTROI_PURPLEREAVENS/2;
			//variavel para mostrar a explosão
			vetinikbum[hh].tiroinimigo = -1;
			//tipo de nave
			vetMeteoros[hh].tiponave = Meteoros->MapGetTile(k,j);
			vetFlux[hh].tiponave = Flux->MapGetTile(k,j);
			vetChaosKnight[hh].tiponave = ChaosKnight->MapGetTile(k,j);
			vetPurpleReavens[hh].tiponave = PurpleReavens->MapGetTile(k,j);
			//posição da nave
			vetMeteoros[hh].x = vetPurpleReavens[hh].x = vetChaosKnight[hh].x = vetFlux[hh].x = k*64;
			vetMeteoros[hh].y = vetPurpleReavens[hh].y = vetChaosKnight[hh].y = vetFlux[hh].y = (-6400+j*64);
			//aceleração da flux
			yaceleraflux[hh] = xaceleraflux[hh] = 0;
			//incremento da posição do vetor
			hh++;
		}
	}
	//for para garantir q não havera coisas fora do lugar
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;hh++)
	{
		vetMeteoros[hh].tiponave = vetPurpleReavens[hh].tiponave = vetChaosKnight[hh].tiponave = vetFlux[hh].tiponave = 0;
		xaceleraflux[hh] = yaceleraflux[hh] = (float)0;
		vetMeteoros[hh].vidaini = vetPurpleReavens[hh].vidaini = vetFlux[hh].vidaini = vetChaosKnight[hh].vidaini = -1;
		vetinikbum[hh].tiroinimigo = -1;
	}
	hh=0;
	// Deixa as estrelas em posições aleatórias na tela
	for(i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
	//Inicializa os tiros
	for(i=0;i<MAXTIRO;i++)
	{
		contadortiro[i]=0;
		tirox[i]=0;
		tiroy[i]=0;
	}
	//Lugar de inicio da Mini Nave
	xtecla=500;
	ytecla=700;
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	float explodechefe=-1;

	inicia___vet_Meteoros();
	IC_associaXY(vetPurpleReavens);
	IC_associaXY_CHAOSKNIGHT(vetChaosKnight);
	// Laço Principal
	while(estadoatual==2 && prox!=1)
	{
		IC_CHAOSKNIGHT(vetChaosKnight,yChaosKnight);
		IC_PURPLEREAVENS(vetPurpleReavens,yPurpleReavens);
		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);
        // Lógica: se pressiona ESC no jogo, deve ir para o menu de pausa
		//MENU PAUSA
        if(teclas[C2D2_ESC].pressionado)
			KBUM_TelaPausa(ymeteoros, tirox, tiroy, contadortiro, xinimigo, yinimigo, explode, xexplode, yexplode, buffer, vidas);
        if(teclas[C2D2_CIMA].ativo || teclas[C2D2_W].ativo)
			ytecla=ytecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_BAIXO].ativo || teclas[C2D2_S].ativo)
			ytecla=ytecla+MINI_NAVE_VELOCIDADE;
		if(teclas[C2D2_ESQUERDA].ativo || teclas[C2D2_A].ativo)
			xtecla=xtecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_DIREITA].ativo || teclas[C2D2_D].ativo)
			xtecla=xtecla+MINI_NAVE_VELOCIDADE;
		
		if(ytecla<32)
			ytecla=32;
		else if(ytecla>726)
			ytecla=726;
		// Limpa a tela com a cor de fundo atual
		C2D2_LimpaTela();
		// Faz a lógica das estrelas
		for(i=0;i<50;i++)
		{
			// Testa se saiu da tela
			if((estrelas[i][1]=estrelas[i][1]+2) > 768)
			{
				// Coloca a estrela fora da tela
				estrelas[i][1]=0;
				// Calcula uma nova linha
				estrelas[i][0] = rand()%1030;
			}
		}
		// Desenha as estrelas
		C2D2P_Pontos(estrelas, 50, 255,255,255);

		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;
		if(ymeteoros==1024)
			ymeteoros=0;
		if(C2D2_ColidiuSprites(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros-1024))
			explode++;
		else if(C2D2_ColidiuSprites(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros-1024))
			explode++;

		//MapUpdateAnims();
		//Flux->MapMoveTo( 0 , (int)yflux);
		//ChaosKnight->MapMoveTo( 0 , (int)yChaosKnight);
		//PurpleReavens->MapMoveTo(0, (int)yPurpleReavens);
		//Meteoros->MapMoveTo( 0 , (int)yMeteoros);

		//desenhando os inimigos
		for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
		{
			//Meteoros
			if(vetMeteoros[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x,(int)(vetMeteoros[hhh].y+yMeteoros));
				IC_METEOROS(hhh,vetMeteoros,yMeteoros);
				pontos = atualizapts_e_explodeini(vetMeteoros,pontos,vetinikbum,hhh,yMeteoros);
			}
			//Flux
			if (vetFlux[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x,(int)(vetFlux[hhh].y+yflux));
				IC_FLUX(vetFlux,hhh,yflux,xaceleraflux,yaceleraflux,xtecla,ytecla);
				pontos = atualizapts_e_explodeini(vetFlux,pontos,vetinikbum,hhh,yflux,PONTOS_DESTROI_FLUX);	
			}
			//ChaosKnight
			if (vetChaosKnight[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x,(int)(vetChaosKnight[hhh].y+yChaosKnight));
				pontos = atualizapts_e_explodeini(vetChaosKnight,pontos,vetinikbum,hhh,yChaosKnight,PONTOS_DESTROI_CHAOSKNIGHT);
			}
			//PurpleReavens
			if (vetPurpleReavens[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetPurpleReavens[hhh].tiponave-1, vetPurpleReavens[hhh].x,(int)(vetPurpleReavens[hhh].y+yPurpleReavens));
				pontos = atualizapts_e_explodeini(vetPurpleReavens,pontos,vetinikbum,hhh,yPurpleReavens,PONTOS_DESTROI_PURPLEREAVENS);
			}
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
			//Colisões
			//Meteoros
			if(C2D2_ColidiuSprites(mininave3, 0, xtecla, ytecla, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini--;
				explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(mininave3, 0, xtecla, ytecla, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini--;
				explode++;
			}
			//PurpleReavens
			if(C2D2_ColidiuSprites(mininave3, 0, xtecla, ytecla, naves_inimigos, vetPurpleReavens[hhh].tiponave-1, vetPurpleReavens[hhh].x, (int)(vetPurpleReavens[hhh].y+yPurpleReavens)))
			{
				vetPurpleReavens[hhh].vidaini--;
				explode++;
			}
			//ChaosKnight
			if(C2D2_ColidiuSprites(mininave3, 0, xtecla, ytecla, naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x, (int)(vetChaosKnight[hhh].y+yChaosKnight)))
			{
				vetChaosKnight[hhh].vidaini--;
				explode++;
			}
			//Fim Colisão
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
		}
		
		//Tiro <loop de tiros com reinicialização>
		if(xtecla>0 && teclas[C2D2_ESPACO].ativo)
		{
			variaveltiro=variaveltiro+TIRO_MININAVE_VELOCIDADE;
			if(variaveltiro%DISTANCIA_TIRO==0)
			{
				CA2_TocaEfeito(etiro,0);
				hh++;
				if(hh==MAXTIRO)
					hh=0;
				tirox2[hh] = tirox[hh]=xtecla;
				tiroy2[hh] = tiroy[hh]=ytecla;
			}
		}

		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro2[i]=contadortiro2[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy2[i]-contadortiro2[i])+YDESLOCATIRO2);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro2[i]>tiroy2[i])
			{
				contadortiro2[i]=0;
				tirox2[i]=0;
				tiroy2[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro2[i])+YDESLOCATIRO2, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox2[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro2[i])+YDESLOCATIRO2, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox2[i]=-256;
				}
				//vida CHAOSKNIGHT
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro2[i])+YDESLOCATIRO2, naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x, (int)(vetChaosKnight[hhh].y+yChaosKnight)))
				{
					vetChaosKnight[hhh].vidaini--;
					tirox2[i]=-256;
				}
				//vida PURPLEREAVENS
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro2[i])+YDESLOCATIRO2, naves_inimigos, vetPurpleReavens[hhh].tiponave-1, vetPurpleReavens[hhh].x, (int)(vetPurpleReavens[hhh].y+yPurpleReavens)))
				{
					vetPurpleReavens[hhh].vidaini--;
					tirox2[i]=-256;
				}
				//vida Chefe
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro2[i])+YDESLOCATIRO2, superboss, 0, xinimigo-AJUSTE_X_SUPERBOSS_FASE7, yinimigo))
				{
					vidachefe--;
					tirox2[i]=-256;
				}
			}					
		}

		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro[i]>tiroy[i])
			{
				contadortiro[i]=0;
				tirox[i]=0;
				tiroy[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida CHAOSKNIGHT
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x, (int)(vetChaosKnight[hhh].y+yChaosKnight)))
				{
					vetChaosKnight[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida PURPLEREAVENS
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetPurpleReavens[hhh].tiponave-1, vetPurpleReavens[hhh].x, (int)(vetPurpleReavens[hhh].y+yPurpleReavens)))
				{
					vetPurpleReavens[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida Chefe
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, superboss, 0, xinimigo-AJUSTE_X_SUPERBOSS_FASE7, yinimigo))
				{
					vidachefe--;
					tirox[i]=-256;
				}
			}			
		}
		//FIM TIRO
		//Chefe e lógica
		if (ychefe < 7200)
			ychefe=ychefe+(float)2;
		else
		{
			C2D2_DesenhaSprite(superboss, 0, xinimigo-AJUSTE_X_SUPERBOSS_FASE7, yinimigo);
			if(xinimigo -AJUSTE_X_SUPERBOSS_FASE7+AJUSTE_PADRAO_COLISAO> xtecla)
				xinimigo=xinimigo-VELOCIDADE_SUPERBOSS_FASE7;
			else if(xinimigo +AJUSTE_X_SUPERBOSS_FASE7-AJUSTE_PADRAO_COLISAO< xtecla)
				xinimigo=xinimigo+VELOCIDADE_SUPERBOSS_FASE7;
			if(yinimigo - AJUSTE_Y_BOSS_E_SUPERBOSS_TODAS_AS_FASES> ytecla)
				yinimigo=yinimigo-VELOCIDADE_SUPERBOSS_FASE7;
			else if(yinimigo+ AJUSTE_Y_BOSS_E_SUPERBOSS_TODAS_AS_FASES< ytecla)
				yinimigo=yinimigo+VELOCIDADE_SUPERBOSS_FASE7;
			if(vidachefe <=0)
			{
				explodechefe++;
				CA2_TocaEfeito(eexplode,0);
			}
		}
		if(C2D2_ColidiuSprites(mininave3, 1, xtecla, ytecla, superboss, 0, xinimigo-AJUSTE_X_SUPERBOSS_FASE7, yinimigo))
		{
			vidachefe--;
			explode++;
		}
		//FIM CHEFE
		//Explode CHEFE
		if(explodechefe > 7)
		{
			prox=1;
			pontos = pontos + PONTOS_DESTROI_SUPERBOSS_FASE7;
		}
		if(explodechefe >=0)
		{			
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo-AJUSTE_X_SUPERBOSS_FASE7, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20-AJUSTE_X_SUPERBOSS_FASE7, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo-AJUSTE_X_SUPERBOSS_FASE7, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20-AJUSTE_X_SUPERBOSS_FASE7, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+10-AJUSTE_X_SUPERBOSS_FASE7, yinimigo+20);
			explodechefe=explodechefe+(float)0.5;
		}
		//FIM EXPLODE CHEFE
		//Mini Nave
		if(teclas[C2D2_BAIXO].ativo)
		{
			C2D2_DesenhaSprite(mininave3, 0, xtecla, ytecla);
			fogonave=0;
		}
		else if(teclas[C2D2_S].ativo)
		{
			C2D2_DesenhaSprite(mininave3, 0, xtecla, ytecla);
			fogonave=0;
		}
		else
		{
			C2D2_DesenhaSprite(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla);
			fogonave=(float)(fogonave+0.2);
			if((int)fogonave==5)
				fogonave=0;
		}
		//FIM MININAVE
		//Explosão da Mini-Nave
		if(explode==0)
		{
			xexplode=xtecla;
			yexplode=ytecla;
			xtecla=-256;
			CA2_TocaEfeito(eexplode,0);
		}
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		if(explode>=0)
			explode=(float)(explode+0.5);
		if(explode>7)
		{
			explode=-1;
			xtecla=500;
			ytecla=700;
			vidas--;
			cont=(float)(cont+0.25);
		}
		C2D2_DesenhaSprite(explodenave, (int)explodeini, xexplode, yexplode);
		//"APARECIMENTO"
		aparecemininave(&cont);
		//FIM Aparecimento
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 7", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
		C2D2_Sincroniza();
		yflux=yflux+(float)2; 
		yChaosKnight=yChaosKnight+(float)VELOCIDADE_CHAOSKNIGHT;
		yPurpleReavens=yPurpleReavens+(float)VELOCIDADE_PURPLEREAVENS;
		yMeteoros=yMeteoros+(float)VELOCIDADE_METEOROS;
		if (vidas==0)
			estadoatual=1;
	}
	LifP=vidas;
	free(Flux);
	free(ChaosKnight);
	free(PurpleReavens);
	free(Meteoros);
	LifP=vidas;
	//free(Chefe);
	Ymet = ymeteoros;
	if(estadoatual !=1) KBUM_TiraEstrelasDaTela(xtecla,ytecla,3,contadortiro, tirox, tiroy,contadortiro2, tirox2, tiroy2);
}

void fase8()
{
	if(estadoatual !=1) trocaFase(3);
	//	motrafase("FASE 8 - ULTIMA");
	SDLMappy * Flux = new SDLMappy;
	SDLMappy * ChaosKnight = new SDLMappy;
	SDLMappy * Axe = new SDLMappy;
	SDLMappy * Meteoros = new SDLMappy;
	Meteoros->LoadMap("./Fases/Fase8/meteoros.FMP" , 0 , 0 , 960 , 6400 );
	Flux->LoadMap("./Fases/Fase8/Flux.FMP" , 0 , 0 , 960 , 6400 );
	ChaosKnight->LoadMap("./Fases/Fase8/ChaosKnight.FMP" , 0 , 0 , 960 , 6400 );
	Axe->LoadMap("./Fases/Fase8/Axe.FMP" , 0 , 0 , 960 , 6400 );
	struct inikbum vetinikbum[MAX_NAVESINIMIGAS_MESMOTIPO];
	struct tinimigossimples vetFlux[MAX_NAVESINIMIGAS_MESMOTIPO], 
			vetChaosKnight[MAX_NAVESINIMIGAS_MESMOTIPO], vetAxe[MAX_NAVESINIMIGAS_MESMOTIPO],
			vetMeteoros[MAX_NAVESINIMIGAS_MESMOTIPO];
	float xaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO], yaceleraflux[MAX_NAVESINIMIGAS_MESMOTIPO];
	// vetexplodeini[MAX_NAVESINIMIGAS_MESMOTIPO];
	int j,XDESLOCATIRO2=12,YDESLOCATIRO2=21;
	int vidachefe=TIRO_DESTROI_SUPERBOSS_FASE8;
	int xexplode, yexplode;
	float explode=-1, cont=0, yflux=0, yChaosKnight=0, ychefe=0, yAxe=0, yMeteoros=0;
	int contadortiro[MAXTIRO],contadortiro2[MAXTIRO];
	int tirox[MAXTIRO],tirox2[MAXTIRO];
	int tiroy[MAXTIRO],tiroy2[MAXTIRO];
	int xinimigo=465, yinimigo=-250;
	int hh=0, hhh=0;
	int i,k,prox=0;
	int ymeteoros=Ymet;
	int variaveltiro=0; 
	float explodeini=-1;
	// As vidas do jogador
    int vidas=LifP;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	//Incialização das Variaveis
	// Buffer p/ o sprintf
	char buffer [50];
	hh=0;
	for(j=99;j>=0;j--)
	{
		for(k=0;k<16;k++)
		{
			//vidas
			vetMeteoros[hh].vidaini = TIRO_DESTROI_METEOROS;
			vetFlux[hh].vidaini = TIRO_DESTROI_FLUX;
			vetChaosKnight[hh].vidaini = TIRO_DESTROI_CHAOSKNIGHT;
			vetAxe[hh].vidaini = TIRO_DESTROI_AXE;
			//variavel para mostrar a explosão
			vetinikbum[hh].tiroinimigo = -1;
			//tipo de nave
			vetMeteoros[hh].tiponave = Meteoros->MapGetTile(k,j);
			vetFlux[hh].tiponave = Flux->MapGetTile(k,j);
			vetChaosKnight[hh].tiponave = ChaosKnight->MapGetTile(k,j);
			vetAxe[hh].tiponave = Axe->MapGetTile(k,j);
			//posição da nave
			vetMeteoros[hh].x = vetAxe[hh].x = vetChaosKnight[hh].x = vetFlux[hh].x = k*64;
			vetMeteoros[hh].y = vetAxe[hh].y = vetChaosKnight[hh].y = vetFlux[hh].y = (-6400+j*64);
			//aceleração da flux
			yaceleraflux[hh] = xaceleraflux[hh] = 0;
			//incremento da posição do vetor
			hh++;
		}
	}
	//for para garantir q não havera coisas fora do lugar
	for(;hh<MAX_NAVESINIMIGAS_MESMOTIPO;hh++)
	{
		vetMeteoros[hh].tiponave = vetAxe[hh].tiponave = vetChaosKnight[hh].tiponave = vetFlux[hh].tiponave = 0;
		xaceleraflux[hh] = yaceleraflux[hh] = (float)0;
		vetMeteoros[hh].vidaini = vetAxe[hh].vidaini = vetFlux[hh].vidaini = vetChaosKnight[hh].vidaini = -1;
		vetinikbum[hh].tiroinimigo = -1;
	}
	hh=0;
	// Deixa as estrelas em posições aleatórias na tela
	for(i=0;i<50;i++)
	{
		// Calcula uma coluna para a estrela
		estrelas[i][0] = rand()%1024;
		// Calcula uma linha
		estrelas[i][1] = rand()%768;
	}
	//Inicializa os tiros
	for(i=0;i<MAXTIRO;i++)
	{
		contadortiro2[i] = contadortiro[i]=0;
		tirox[i]=0;
		tiroy[i]=0;
	}
	//Lugar de inicio da Mini Nave
	xtecla=500;
	ytecla=700;
	int vetfogonave[]={0,1,2,3,2,1};
	float fogonave=0;
	float explodechefe=-1;

	// Cinturao
	int deslocaCinturaoY = 15,deslocaCinturaoX = 0;
	float mechecinturao = 0;
	float VELOCIDADE_CINTURAO = 0.125;
	//----------------

	inicia___vet_Meteoros();
	IC_associaXY_AXE(vetAxe);
	IC_associaXY_CHAOSKNIGHT(vetChaosKnight);
	// Laço Principal
	while(estadoatual==2 && prox!=1)
	{
		IC_CHAOSKNIGHT(vetChaosKnight,yChaosKnight);
		IC_AXE(vetAxe,yAxe);
		// Grava pontuação no buffer
		gravabuffer (buffer, "%d", pontos);
        // Lógica: se pressiona ESC no jogo, deve ir para o menu de pausa
		//MENU PAUSA
        if(teclas[C2D2_ESC].pressionado)
			KBUM_TelaPausa(ymeteoros, tirox, tiroy, contadortiro, xinimigo, yinimigo, explode, xexplode, yexplode, buffer, vidas);
        if(teclas[C2D2_CIMA].ativo || teclas[C2D2_W].ativo)
			ytecla=ytecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_BAIXO].ativo || teclas[C2D2_S].ativo)
			ytecla=ytecla+MINI_NAVE_VELOCIDADE;
		if(teclas[C2D2_ESQUERDA].ativo || teclas[C2D2_A].ativo)
			xtecla=xtecla-MINI_NAVE_VELOCIDADE;
		else if(teclas[C2D2_DIREITA].ativo || teclas[C2D2_D].ativo)
			xtecla=xtecla+MINI_NAVE_VELOCIDADE;
		
		if(ytecla<32)
			ytecla=32;
		else if(ytecla>726)
			ytecla=726;
		// Limpa a tela com a cor de fundo atual
		C2D2_LimpaTela();
		// Faz a lógica das estrelas
		for(i=0;i<50;i++)
		{
			// Testa se saiu da tela
			if((estrelas[i][1]=estrelas[i][1]+2) > 768)
			{
				// Coloca a estrela fora da tela
				estrelas[i][1]=0;
				// Calcula uma nova linha
				estrelas[i][0] = rand()%1030;
			}
		}
		// Desenha as estrelas
		C2D2P_Pontos(estrelas, 50, 255,255,255);

		C2D2_DesenhaSprite(cinturaoBase,0,xtecla+deslocaCinturaoX,ytecla+deslocaCinturaoY);
		C2D2_DesenhaSprite(cinturao,(int)mechecinturao,xtecla+deslocaCinturaoX,ytecla+deslocaCinturaoY);

		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		ymeteoros++;
		if(ymeteoros==1024)
			ymeteoros=0;
		if(C2D2_ColidiuSprites(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros))
			explode++;
		else if(C2D2_ColidiuSprites(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 0, ymeteoros-1024))
			explode++;
		else if(C2D2_ColidiuSprites(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla, meteoro1, 0, 928, ymeteoros-1024))
			explode++;

		//MapUpdateAnims();
		//Flux->MapMoveTo( 0 , (int)yflux);
		//ChaosKnight->MapMoveTo( 0 , (int)yChaosKnight);
		//Axe->MapMoveTo(0, (int)yAxe);
		//Meteoros->MapMoveTo( 0 , (int)yMeteoros);

		//desenhando os inimigos
		for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
		{
			//Meteoros
			if(vetMeteoros[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x,(int)(vetMeteoros[hhh].y+yMeteoros));
				IC_METEOROS(hhh,vetMeteoros,yMeteoros);
				pontos = atualizapts_e_explodeini(vetMeteoros,pontos,vetinikbum,hhh,yMeteoros);
			}
			//Flux
			if (vetFlux[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x,(int)(vetFlux[hhh].y+yflux));
				IC_FLUX(vetFlux,hhh,yflux,xaceleraflux,yaceleraflux,xtecla,ytecla);
				pontos = atualizapts_e_explodeini(vetFlux,pontos,vetinikbum,hhh,yflux,PONTOS_DESTROI_FLUX);	
			}
			//ChaosKnight
			if (vetChaosKnight[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x,(int)(vetChaosKnight[hhh].y+yChaosKnight));
				pontos = atualizapts_e_explodeini(vetChaosKnight,pontos,vetinikbum,hhh,yChaosKnight,PONTOS_DESTROI_CHAOSKNIGHT);	
			}
			//Axe
			if (vetAxe[hhh].tiponave!=0)
			{
				C2D2_DesenhaSprite(naves_inimigos, vetAxe[hhh].tiponave-1, vetAxe[hhh].x,(int)(vetAxe[hhh].y+yAxe));
				pontos = atualizapts_e_explodeini(vetAxe,pontos,vetinikbum,hhh,yAxe,PONTOS_DESTROI_AXE);	
			}
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
			
			//Colisões
			//Meteoros
			if(C2D2_ColidiuSprites(mininave3, 0, xtecla, ytecla, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini--;
				explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(mininave3, 0, xtecla, ytecla, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini--;
				explode++;
			}
			//Axe
			if(C2D2_ColidiuSprites(mininave3, 0, xtecla, ytecla, naves_inimigos, vetAxe[hhh].tiponave-1, vetAxe[hhh].x, (int)(vetAxe[hhh].y+yAxe)))
			{
				vetAxe[hhh].vidaini--;
				explode++;
			}
			//ChaosKnight
			if(C2D2_ColidiuSprites(mininave3, 0, xtecla, ytecla, naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x, (int)(vetChaosKnight[hhh].y+yChaosKnight)))
			{
				vetChaosKnight[hhh].vidaini--;
				explode++;
			}
			//Fim Colisão



			//Cinturao
			//Meteoros
			if(C2D2_ColidiuSprites(cinturao, 0, xtecla+deslocaCinturaoX,ytecla+deslocaCinturaoY, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
			{
				vetMeteoros[hhh].vidaini=0;
				//explode++;
			}
			//Flux
			if(C2D2_ColidiuSprites(cinturao, 0, xtecla+deslocaCinturaoX,ytecla+deslocaCinturaoY, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
			{
				vetFlux[hhh].vidaini=0;
				//explode++;
			}
			//Axe
			if(C2D2_ColidiuSprites(cinturao, 0, xtecla+deslocaCinturaoX,ytecla+deslocaCinturaoY, naves_inimigos, vetAxe[hhh].tiponave-1, vetAxe[hhh].x, (int)(vetAxe[hhh].y+yAxe)))
			{
				vetAxe[hhh].vidaini=0;
				//explode++;
			}
			//ChaosKnight
			if(C2D2_ColidiuSprites(cinturao, 0, xtecla+deslocaCinturaoX,ytecla+deslocaCinturaoY, naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x, (int)(vetChaosKnight[hhh].y+yChaosKnight)))
			{
				vetChaosKnight[hhh].vidaini=0;
				//explode++;
			}
			//Fim Cinturao



			//Desenha explosao (mininave)
			C2D2_DesenhaSprite(explodenave, (int)vetinikbum[hhh].tiroinimigo, vetinikbum[hhh].x,vetinikbum[hhh].y);
			if(vetinikbum[hhh].tiroinimigo >= 0)
			{
				vetinikbum[hhh].tiroinimigo = (float)(vetinikbum[hhh].tiroinimigo + 0.5);
			}
			if(vetinikbum[hhh].tiroinimigo > 7)
			{
				vetinikbum[hhh].tiroinimigo = -1;
			}
			//Fim explosao
		}
		
		//Tiro <loop de tiros com reinicialização>
		if(xtecla>0 && teclas[C2D2_ESPACO].ativo)
		{
			variaveltiro=variaveltiro+TIRO_MININAVE_VELOCIDADE;
			if(variaveltiro%DISTANCIA_TIRO==0)
			{
				CA2_TocaEfeito(etiro,0);
				hh++;
				if(hh==MAXTIRO)
					hh=0;
				tirox2[hh] = tirox[hh]=xtecla;
				tiroy2[hh] = tiroy[hh]=ytecla;
			}
		}

		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro2[i]=contadortiro2[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy2[i]-contadortiro2[i])+YDESLOCATIRO2);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro2[i]>tiroy2[i])
			{
				contadortiro2[i]=0;
				tirox2[i]=0;
				tiroy2[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro[i])+YDESLOCATIRO2, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox2[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro[i])+YDESLOCATIRO2, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox2[i]=-256;
				}
				//vida CHAOSKNIGHT
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro[i])+YDESLOCATIRO2, naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x, (int)(vetChaosKnight[hhh].y+yChaosKnight)))
				{
					vetChaosKnight[hhh].vidaini--;
					tirox2[i]=-256;
				}
				//vida AXE
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro[i])+YDESLOCATIRO2, naves_inimigos, vetAxe[hhh].tiponave-1, vetAxe[hhh].x, (int)(vetAxe[hhh].y+yAxe)))
				{
					vetAxe[hhh].vidaini--;
					tirox2[i]=-256;
				}
				//Chefe
				if(C2D2_ColidiuSprites(spMissel2, 0, (tirox2[i]+XDESLOCATIRO2), (tiroy[i]-contadortiro[i])+YDESLOCATIRO2, superboss, 1, xinimigo, yinimigo))
				{
					vidachefe--;
					tirox2[i]=-256;
				}

			}			
		}

		for(i=0;i<MAXTIRO;i++)
		{
			contadortiro[i]=contadortiro[i]+TIRO_MININAVE_VELOCIDADE;
			C2D2_DesenhaSprite(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
			//reinicia os tiros q chegam a posiçao ZERO em Y na tela
			if(contadortiro[i]>tiroy[i])
			{
				contadortiro[i]=0;
				tirox[i]=0;
				tiroy[i]=0;
			}
			for(hhh=0;hhh<MAX_NAVESINIMIGAS_MESMOTIPO;hhh++)
			{
				//"vida" Meteoros
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetMeteoros[hhh].tiponave-1, vetMeteoros[hhh].x, (int)(vetMeteoros[hhh].y+yMeteoros)))
				{
					vetMeteoros[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida FLUX
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetFlux[hhh].tiponave-1, vetFlux[hhh].x, (int)(vetFlux[hhh].y+yflux)))
				{
					vetFlux[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida CHAOSKNIGHT
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetChaosKnight[hhh].tiponave-1, vetChaosKnight[hhh].x, (int)(vetChaosKnight[hhh].y+yChaosKnight)))
				{
					vetChaosKnight[hhh].vidaini--;
					tirox[i]=-256;
				}
				//vida AXE
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, naves_inimigos, vetAxe[hhh].tiponave-1, vetAxe[hhh].x, (int)(vetAxe[hhh].y+yAxe)))
				{
					vetAxe[hhh].vidaini--;
					tirox[i]=-256;
				}
				//Chefe
				if(C2D2_ColidiuSprites(spMissel3, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO, superboss, 1, xinimigo, yinimigo))
				{
					vidachefe--;
					tirox[i]=-256;
				}
			}			
		}
		//FIM TIRO
		//Chefe e lógica
		if (ychefe < 7200)
			ychefe=ychefe+(float)2;
		else
		{
			C2D2_DesenhaSprite(superboss, 1, xinimigo, yinimigo);
			if(xinimigo-6 > xtecla)
				xinimigo=xinimigo-VELOCIDADE_SUPERBOSS_FASE8;
			else if(xinimigo+6 < xtecla)
				xinimigo=xinimigo+VELOCIDADE_SUPERBOSS_FASE8;
			if(yinimigo-6 > ytecla)
				yinimigo=yinimigo-VELOCIDADE_SUPERBOSS_FASE8;
			else if(yinimigo+6 < ytecla)
				yinimigo=yinimigo+VELOCIDADE_SUPERBOSS_FASE8;
			if(vidachefe <=0)
			{
				explodechefe++;
				CA2_TocaEfeito(eexplode,0);
			}
		}
		if(C2D2_ColidiuSprites(mininave3, 1, xtecla, ytecla, superboss, 1, xinimigo, yinimigo))
		{
			vidachefe--;
			explode++;
		}
		//FIM CHEFE
		//Explode CHEFE
		if(explodechefe > 7)
		{
			prox=1;
			pontos = pontos + PONTOS_DESTROI_SUPERBOSS_FASE8;
		}
		if(explodechefe >=0)
		{			
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+20, yinimigo+40);
			C2D2_DesenhaSprite(explodenave, (int)explodechefe, xinimigo+10, yinimigo+20);
			explodechefe=explodechefe+(float)0.5;
		}
		//FIM EXPLODE CHEFE
		//Mini Nave
		if(teclas[C2D2_BAIXO].ativo)
		{
			C2D2_DesenhaSprite(mininave3, 0, xtecla, ytecla);
			fogonave=0;
		}
		else if(teclas[C2D2_S].ativo)
		{
			C2D2_DesenhaSprite(mininave3, 0, xtecla, ytecla);
			fogonave=0;
		}
		else
		{
			C2D2_DesenhaSprite(mininave3, vetfogonave[(int)fogonave], xtecla, ytecla);
			fogonave=(float)(fogonave+0.2);
			if((int)fogonave==5)
				fogonave=0;
		}
		//FIM MININAVE
		//Explosão da Mini-Nave
		if(explode==0)
		{
			xexplode=xtecla;
			yexplode=ytecla;
			xtecla=-256;
			CA2_TocaEfeito(eexplode,0);
		}
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		if(explode>=0)
			explode=(float)(explode+0.5);
		if(explode>7)
		{
			explode=-1;
			xtecla=500;
			ytecla=700;
			vidas--;
			cont=(float)(cont+0.25);
		}
		C2D2_DesenhaSprite(explodenave, (int)explodeini, xexplode, yexplode);
		//"APARECIMENTO"
		aparecemininave(&cont);
		//FIM Aparecimento
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 512, 0, "Fase 8", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 232, 0, buffer, C2D2_TEXTO_ESQUERDA);
		C2D2_Sincroniza();
		yflux=yflux+(float)2; 
		yChaosKnight=yChaosKnight+(float)VELOCIDADE_CHAOSKNIGHT;
		yAxe=yAxe+(float)VELOCIDADE_AXE;
		yMeteoros=yMeteoros+(float)VELOCIDADE_METEOROS;
		mechecinturao=mechecinturao+VELOCIDADE_CINTURAO;
		if (mechecinturao >= 5)
			mechecinturao = 0;
		if (vidas==0)
			estadoatual=1;
	}
	LifP=vidas;
	free(Flux);
	free(ChaosKnight);
	free(Axe);
	//free(Meteoros);
	LifP=vidas;
	//free(Chefe);
	pts=pontos;  
	if(estadoatual==1)
		KBUM_GameOver();
	else
	{
		KBUM_FULLFINISH();
		estadoatual=1;
	}
}

//void fase9()
//{
//}

FILE * abrearquivo(char NOMEARQUIVO[], char TIPOESCRITA[])
{
	return fopen(NOMEARQUIVO, TIPOESCRITA);
}

void copiastring_modoMATTIOLI(char destino[], char origem[])
{
	int HH;
	for(HH=0; origem[HH] != '\0'; HH++)
		destino[HH] = origem[HH];
	destino[HH] ='\0';
}

char * leteclado(char buffer[], int TAMVET, int *posicaodeescrita)
{
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
	int j = *posicaodeescrita;
	if(j == 0)
		buffer[j] = '\0';
	if(j < TAMVET)
	{
		if(teclas[C2D2_A].pressionado)
		{
			buffer[j] = 'a';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_B].pressionado)
		{
			buffer[j] = 'b';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_C].pressionado)
		{
			buffer[j] = 'c';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_D].pressionado)
		{
			buffer[j] = 'd';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_E].pressionado)
		{
			buffer[j] = 'e';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_F].pressionado)
		{
			buffer[j] = 'f';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_G].pressionado)
		{
			buffer[j] = 'g';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_H].pressionado)
		{
			buffer[j] = 'h';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_I].pressionado)
		{
			buffer[j] = 'i';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_J].pressionado)
		{
			buffer[j] = 'j';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_K].pressionado)
		{
			buffer[j] = 'k';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_L].pressionado)
		{
			buffer[j] = 'l';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_M].pressionado)
		{
			buffer[j] = 'm';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_N].pressionado)
		{
			buffer[j] = 'n';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_O].pressionado)
		{
			buffer[j] = 'o';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_P].pressionado)
		{
			buffer[j] = 'p';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_Q].pressionado)
		{
			buffer[j] = 'q';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_R].pressionado)
		{
			buffer[j] = 'r';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_S].pressionado)
		{
			buffer[j] = 's';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_T].pressionado)
		{
			buffer[j] = 't';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_U].pressionado)
		{
			buffer[j] = 'u';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_V].pressionado)
		{
			buffer[j] = 'v';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_W].pressionado)
		{
			buffer[j] = 'w';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_X].pressionado)
		{
			buffer[j] = 'x';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_Y].pressionado)
		{
			buffer[j] = 'y';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_Z].pressionado)
		{
			buffer[j] = 'z';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_ESPACO].pressionado && j != 0)
		{
			buffer[j] = ' ';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_LSHIFT].ativo || teclas[C2D2_RSHIFT].ativo)
		{
			if(teclas[C2D2_2].pressionado)
			{
				buffer[j] = '@';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_1].pressionado)
			{
				buffer[j] = '!';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_3].pressionado)
			{
				buffer[j] = '#';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_4].pressionado)
			{
				buffer[j] = '$';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_5].pressionado)
			{
				buffer[j] = '%';
				j ++;
				buffer[j] = '\0';
			}/*
			else if(teclas[C2D2_6].pressionado)
			{
				buffer[j] = '¨';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_7].pressionado)
			{
				buffer[j] = '&';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_8].pressionado)
			{
				buffer[j] = '*';
				j ++;
				buffer[j] = '\0';
			}*/
			else if(teclas[C2D2_9].pressionado)
			{
				buffer[j] = '(';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_0].pressionado)
			{
				buffer[j] = ')';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_MENOS].pressionado)
			{
				buffer[j] = '_';
				j ++;
				buffer[j] = '\0';
			}
		}
		else if(teclas[C2D2_PONTO].pressionado)
		{
			buffer[j] = '.';
			j ++;
			buffer[j] = '\0';
		}
		else if(teclas[C2D2_MENOS].pressionado)
		{
			buffer[j] = '-';
			j ++;
			buffer[j] = '\0';
		}
		else
		{
			if(teclas[C2D2_1].pressionado || teclas[C2D2_KP_1].pressionado)
			{
				buffer[j] = '1';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_2].pressionado || teclas[C2D2_KP_2].pressionado)
			{
				buffer[j] = '2';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_3].pressionado || teclas[C2D2_KP_3].pressionado)
			{
				buffer[j] = '3';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_4].pressionado || teclas[C2D2_KP_4].pressionado)
			{
				buffer[j] = '4';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_5].pressionado || teclas[C2D2_KP_5].pressionado)
			{
				buffer[j] = '5';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_6].pressionado || teclas[C2D2_KP_6].pressionado)
			{
				buffer[j] = '6';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_7].pressionado || teclas[C2D2_KP_7].pressionado)
			{
				buffer[j] = '7';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_8].pressionado || teclas[C2D2_KP_8].pressionado)
			{
				buffer[j] = '8';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_9].pressionado || teclas[C2D2_KP_9].pressionado)
			{
				buffer[j] = '9';
				j ++;
				buffer[j] = '\0';
			}
			else if(teclas[C2D2_0].pressionado || teclas[C2D2_KP_0].pressionado)
			{
				buffer[j] = '0';
				j ++;
				buffer[j] = '\0';
			}
		}
	}
	if(teclas[C2D2_BACKSPACE].pressionado && j != 0)
	{
		j --;
		buffer[j] = '\0';
	}
	*posicaodeescrita = j;
	return buffer;
}

void apareceinimigo(int x, int y)
{
}

void KBUM_TelaPausa(int ymeteoros,int tirox[],int tiroy[], int contadortiro[],int xinimigo,
					int yinimigo,float explode,int xexplode,int yexplode,char buffer[], int vidas)
{
	int i;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	int sairpausa=0;
	int bopcoes=0;
	// Variáveis para os botões, 1 se o mouse está em cima, 0 caso contrário
    int bvoltar=0, bsair=0, brecordes=0; 
	int cont[] = {0,0,0,0,0};
	int var[] = {0,0,0,0,0};
	do
	{
		// Vê se o mouse está em cima de um botão e atualiza o estado
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 412,300))
			bvoltar=true;
		else
			bvoltar=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 412,370))
			bsair=true;
		else
			bsair=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 412,440))
			brecordes=true;
		else
			brecordes=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 412,510))
			bopcoes=true;
		else
			bopcoes=false;
		// Se o botão do mouse está pressionado, toma uma ação
		if(mouse->botoes[C2D2_MESQUERDO].pressionado)
		{
			// O botão ativo é o botão da ação equivalente
			if(bvoltar==1)
				sairpausa=1;
			else if(bsair==1)
			{
				vidas=0;
				estadoatual=1;
			}
			else if(brecordes==1)
				KBUM_TelaRecordes();
			else if(bopcoes==1)
				KBUM_TelaOpcoes();
		}
		//FIM MENU PAUSA
		C2D2_LimpaTela();
		C2D2P_Pontos(estrelas, 50, 255,255,255);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros);
		C2D2_DesenhaSprite(meteoro1, 0, 0, ymeteoros-1024);
		C2D2_DesenhaSprite(meteoro1, 0, 928, ymeteoros-1024);
		for(i=0;i<MAXTIRO;i++)
			C2D2_DesenhaSprite(spMissel, 0, (tirox[i]+XDESLOCATIRO), (tiroy[i]-contadortiro[i])+YDESLOCATIRO);
		C2D2_DesenhaSprite(spInimigo, 7, xinimigo-93, yinimigo);
		C2D2_DesenhaSprite(spInimigo, 8, xinimigo, yinimigo);
		C2D2_DesenhaSprite(mininave1, 0, xtecla, ytecla);
		C2D2_DesenhaSprite(explodenave, (int)explode, xexplode, yexplode);
		C2D2_DesenhaSprite(barra_jogo, 0, 0, 0);
		C2D2_DesenhaSprite(barra_jogo, 1, 512, 0);
		for(i=1;i<=vidas;i++)
			C2D2_DesenhaSprite(imgvida,0,(825+i*30),1);
		C2D2_DesenhaTexto(fonte32, 800, 0, "Vidas:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 32, 0, "Pontos:", C2D2_TEXTO_ESQUERDA);
		C2D2_DesenhaTexto(fonte32, 132, 0, buffer, C2D2_TEXTO_ESQUERDA);
		// Desenha a tela de pausa
		C2D2_DesenhaSprite(titulopausa, 0, 0, 0);
		// Desenha os botões de acordo com o estado
		/*C2D2_DesenhaSprite(botao_menu, bvoltar, 412,300);
		C2D2_DesenhaSprite(botao_menu, bsair, 412,370);
		C2D2_DesenhaSprite(botao_menu, brecordes, 412,440);
		C2D2_DesenhaSprite(botao_menu, bopcoes, 412,510);*/
		KBUM_DesenhaBotao(412,300,200,60,bvoltar,&cont[0],&var[0]);
		KBUM_DesenhaBotao(412,370,200,60,bsair,&cont[1],&var[1]);
		KBUM_DesenhaBotao(412,440,200,60,brecordes,&cont[2],&var[2]);
		KBUM_DesenhaBotao(412,510,200,60,bopcoes,&cont[3],&var[3]);
		C2D2_DesenhaTexto(fonte32, 512, 315, "Voltar", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, 385, "Sair", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, 455, "Recordes", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, 525, "Opções", C2D2_TEXTO_CENTRALIZADO);
		Seta();
		// Faz a troca do front buffer com o back buffer e atualiza as entradas
		C2D2_Sincroniza();
	}while(estadoatual==2 && sairpausa==0);
}

void carregando(int *c)
{
	C2D2_TrocaCorLimpezaTela(0,0,0);
    C2D2_LimpaTela();
	C2D2_DesenhaSprite(carr, 0, *c,0);
    C2D2_DesenhaSprite(splash, 0,0,0);	
    C2D2_Sincroniza();
	*c= *c +40;
}
void descarregando(int *c)
{
	C2D2_TrocaCorLimpezaTela(0,0,0);
    C2D2_LimpaTela();
	C2D2_DesenhaSprite(carr, 0, *c,0);
    C2D2_DesenhaSprite(splash, 0,0,0);	
	C2D2P_RetanguloPintado(60,60, 1000,400,0, 0,0);
    C2D2_Sincroniza();
	*c= *c -35;
}

bool KBUM_CarregaRecursos()
{
	
	int carrega=-1024;
    // Carrega a fonte tamanho 32. Para cada recurso carregado, testamos se ele foi carregado corretamente
    fonte32 = C2D2_CarregaFonte("./graficos/fonte32.png", 32);
    if(fonte32==0)
    {
        printf("Falhou carregar a fonte de tamanho 32.\n");
        return false;
    }
	splash = C2D2_CarregaSpriteSet("./graficos/splash.png", 1024,768);
    if(splash==0)
    {
        printf("Falhou carregar o splash.\n");
		system("pause");
        return false;
    }
	carr = C2D2_CarregaSpriteSet("./graficos/carregafundo.png", 1024,768);
    if(carrega==0)
    {
        printf("Falhou carregar a imagem de carregamento.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
    // Continua carregando os recursos
		// Carrega as músicas
	mfundo = CA2_CarregaMusica("./sons/audiomenu.ogg");
	if(mfundo==0)
    {
        printf("Falhou carregar a musica de fundo.\n"); 
		system("pause");
        return false;
    }
	carregando(&carrega);
	mjogo = CA2_CarregaMusica("./sons/mjogo.ogg");
	if(mjogo==0)
    {
        printf("Falhou carregar a musica do jogo.\n"); 
		system("pause");
        return false;
    }
	carregando(&carrega);
	mcred = CA2_CarregaMusica("./sons/creditos.ogg");
	if(mcred==0)
    {
        printf("Falhou carregar a musica dos creditos.\n"); 
		system("pause");
        return false;
    }
	carregando(&carrega);
	etiro = CA2_CarregaEfeito("./sons/tiro.wav");
	if(etiro==0)
    {
        printf("Falhou carregar o efeito do tiro.\n"); 
		system("pause");
        return false;
    }
	etrocanave = CA2_CarregaEfeito("./sons/troca.wav");
	if(etrocanave==0)
    {
        printf("Falhou carregar o efeito da troca de fase.\n"); 
		system("pause");
        return false;
    }
	carregando(&carrega);
	eexplode = CA2_CarregaEfeito("./sons/explode.ogg");
	if(eexplode==0)
    {
        printf("Falhou carregar o efeito de explosao.\n"); 
		system("pause");
        return false;
    }
	boss = C2D2_CarregaSpriteSet("./graficos/boss.png", 93,96);
	if(boss==0)
    {
        printf("Falhou carregar o sprite dos BOSS.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	superboss = C2D2_CarregaSpriteSet("./graficos/superboss.png", 186,200);
	if(superboss==0)
    {
        printf("Falhou carregar o sprite dos Super BOSS.\n");
		system("pause");
        return false;
    }
	/*linha1rec = C2D2_CarregaSpriteSet("./graficos/linha1rec.png", 26,26);
	if(linha1rec==0)
    {
        printf("Falhou carregar a linha 1 da imagem dos recordes.\n");
		system("pause");
        return false;
    }
	linha2rec = C2D2_CarregaSpriteSet("./graficos/linha2rec.png", 26,26);
	if(linha2rec==0)
    {
        printf("Falhou carregar a linha 2 da imagem dos recordes.\n");
		system("pause");
        return false;
    }
	linha3rec = C2D2_CarregaSpriteSet("./graficos/linha3rec.png", 26,26);
	if(linha3rec==0)
    {
        printf("Falhou carregar a linha 3 da imagem dos recordes.\n");
		system("pause");
        return false;
    }*/
	/*backspace = C2D2_CarregaSpriteSet("./graficos/backspace.png", 52,26);
	if(backspace==0)
    {
        printf("Falhou carregar o backspace da imagem dos recordes.\n");
		system("pause");
        return false;
    }*/
	/*recenter = C2D2_CarregaSpriteSet("./graficos/enter.png", 26,52);
	if(recenter==0)
    {
        printf("Falhou carregar o Enter da imagem dos recordes.\n");
		system("pause");
        return false;
    }*/
	imgvida = C2D2_CarregaSpriteSet("./graficos/core.png",30,30);
	if(imgvida==0)
    {
        printf("Falhou carregar a imagem das vidas.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	explodenave = C2D2_CarregaSpriteSet("./graficos/explode.png",64,64);
	if(explodenave==0)
    {
        printf("Falhou carregar a imagem das explosoes.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	meteoro1 = C2D2_CarregaSpriteSet("./graficos/meteoro1.png",96,1024);
	if(meteoro1==0)
    {
        printf("Falhou carregar a imagem da linha de meteoros da esquerda.\n");
		system("pause");
        return false;
    }

	tiroChefeFase2 = C2D2_CarregaSpriteSet("./graficos/tiroChefeFase2.PNG",15,28);
	if(tiroChefeFase2 == 0)
	{
		printf("Falhou carregar a imagem do tiro do chefe da Fase 2.\n");
		system("pause");
        return false;
	}
	/*placametalica = C2D2_CarregaSpriteSet("./graficos/placametalica.png",345,471);
	if(placametalica==0)
    {
        printf("Falhou carregar a placa metalica do menu.\n");
		system("pause");
        return false;
    }*/
	carregando(&carrega);
	sdl_button = C2D2_CarregaSpriteSet("./graficos/sdl_button.png", 128, 75);
	if(sdl_button==0)
    {
        printf("Falhou carregar o logo da SDL.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
    fonte64 = C2D2_CarregaFonte("./graficos/fonte64.png", 64);
    if(fonte64==0)
    {
        printf("Falhou carregar a fonte de tamanho 64.\n"); 
		system("pause");
        return false;
    }
	carregando(&carrega);
	botao_vol1 = C2D2_CarregaSpriteSet("./graficos/backvol.png", 200, 70);
    if(botao_vol1==0)
    {
        printf("Falhou carregar o botão de volume.\n");
		system("pause");
        return false;
    }
	aparecimento = C2D2_CarregaSpriteSet("./graficos/aparecimento.PNG", 200, 200);
    if(aparecimento==0)
    {
        printf("Falhou carregar o botão de volume.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	botao_vol2 = C2D2_CarregaSpriteSet("./graficos/marcavol.png", 1, 60);
    if(botao_vol2==0)
    {
        printf("Falhou carregar o botão de volume.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	botao_simples = C2D2_CarregaSpriteSet("./graficos/botok.png", 50, 60);
    if(botao_simples==0)
    {
        printf("Falhou carregar o botão simples.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	vidro = C2D2_CarregaSpriteSet("./graficos/vidro.png", 200, 60);
    if(vidro==0)
    {
        printf("Falhou carregar os vidro do jogo.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
    botao_menu = C2D2_CarregaSpriteSet("./graficos/botaomenu.png", 200, 60);
    if(botao_menu==0)
    {
        printf("Falhou carregar os botoes do jogo.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	barra_jogo = C2D2_CarregaSpriteSet("./graficos/barrajogo.png", 600, 33);
    if(barra_jogo==0)
    {
        printf("Falhou carregar barra de status do jogo.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
    spmira = C2D2_CarregaSpriteSet("./graficos/miraorg.png", 50, 50);
    if(spmira==0)
    {
        printf("Falhou carregar o sprite da mira.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
    // Cria o personagens do jogo
	mininave1 = C2D2_CarregaSpriteSet("./graficos/mininave1.png", 64, 64);
	mininave1_troca = C2D2_CarregaSpriteSet("./graficos/mininave1-troca.png", 64, 64);
	if(mininave1==0 || mininave1_troca==0)
    {
        printf("Falhou carregar o sprite da Mini-Nave.\n");
		system("pause");
        return false;
    }
	mininave2 = C2D2_CarregaSpriteSet("./graficos/mininave2.png", 64, 64);
	if(mininave2==0)
    {
        printf("Falhou carregar o sprite da Mini-Nave.\n");
		system("pause");
        return false;
    }
	mininave3 = C2D2_CarregaSpriteSet("./graficos/mininave3.png", 64, 64);
	if(mininave3==0)
    {
        printf("Falhou carregar o sprite da Mini-Nave.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	// Cinturao da ultima fase
	cinturaoBase = C2D2_CarregaSpriteSet("./graficos/cinturaobase.PNG", 64,64);
	if(cinturaoBase==0)
    {
        printf("Falhou carregar o sprite Base do cinturao.\n");
		system("pause");
        return false;
    }
	cinturao = C2D2_CarregaSpriteSet("./graficos/cinturao.PNG", 64, 64);
	if(cinturao==0)
    {
        printf("Falhou carregar o sprite do cinturao.\n");
		system("pause");
        return false;
    }

	carregando(&carrega);
	// tiro a mininave1
	spMissel = C2D2_CarregaSpriteSet("./graficos/tiro_nave.png", 20, 20);
	if(spMissel==0)
    {
        printf("Falhou carregar o sprite do Tiro1 da mininave.\n");
		system("pause");
        return false;
    }
	// tiro a mininave2
	spMissel2 = C2D2_CarregaSpriteSet("./graficos/tiro_nave2.png", 40, 20);
	if(spMissel2==0)
    {
        printf("Falhou carregar o sprite do Tiro2 da mininave.\n");
		system("pause");
        return false;
    }
	// tiro a mininave3
	spMissel3 = C2D2_CarregaSpriteSet("./graficos/tiro_nave3.png", 6, 22);
	if(spMissel3==0)
    {
        printf("Falhou carregar o sprite do Tiro3 da mininave.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	// Carrega a imagem
    titulo = C2D2_CarregaSpriteSet("./graficos/menu1.png", 1024, 768);
    if(titulo==0)
    {
        printf("Falhou carregar a tela de título.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	titulo2 = C2D2_CarregaSpriteSet("./graficos/menu2.png", 1024, 768);
    if(titulo2==0)
    {
        printf("Falhou carregar a tela de título.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	titulo3 = C2D2_CarregaSpriteSet("./graficos/menu3.png", 1024, 768);
    if(titulo3==0)
    {
        printf("Falhou carregar a tela de título.\n");
		system("pause");
        return false;
    }
	teclado = C2D2_CarregaSpriteSet("./graficos/teclado.png", 1024, 768);
    if(teclado==0)
    {
        printf("Falhou carregar a tela de tutorial.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
	titulopausa = C2D2_CarregaSpriteSet("./graficos/fundofume.png", 1024, 768);
    if(titulopausa==0)
    {
        printf("Falhou carregar a tela de título.\n");
		system("pause");
        return false;
    }
	naves_inimigos = C2D2_CarregaSpriteSet("./graficos/naves_inimigos.PNG", 64, 64);
	if(naves_inimigos==0)
    {
        printf("Falhou carregar os inimigos.\n");
		system("pause");
        return false;
    }
	carregando(&carrega);
    // Se chegou até aqui, carregou tudo 100%
    return true;
}

void KBUM_DescarregaRecursos()
{
	int carrega=0;
    // Apaga tudo, se for 0 a biblioteca ignora
	descarregando(&carrega);
    C2D2_RemoveFonte(fonte32);
	descarregando(&carrega);
    C2D2_RemoveFonte(fonte64);
	descarregando(&carrega);
    C2D2_RemoveSpriteSet(botao_menu);
	descarregando(&carrega);
    C2D2_RemoveSpriteSet(spmira);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(sdl_button);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(titulo);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(titulo2);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(titulo3);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(titulopausa);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(botao_vol1);
	C2D2_RemoveSpriteSet(aparecimento);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(botao_vol2);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(botao_simples);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(meteoro1);
	descarregando(&carrega);
	CA2_RemoveMusica(mfundo);
	descarregando(&carrega);
	CA2_RemoveMusica(mjogo);
	descarregando(&carrega);
	CA2_RemoveMusica(mcred);
	descarregando(&carrega);
	CA2_RemoveEfeito(etiro);
	descarregando(&carrega);
	CA2_RemoveEfeito(eexplode);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(imgvida);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(mininave1);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(explodenave);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(spInimigo);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(spMissel);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(naves_inimigos);
	C2D2_RemoveSpriteSet(barra_jogo);
	descarregando(&carrega);
	C2D2_RemoveSpriteSet(carr);
	C2D2_RemoveSpriteSet(splash);
}


void KBUM_TelaPrincipal()
{
	if(pts>recpts[5])
	{
		KBUM_TelaRecordes();
	}
	pts = 0;
	int ajusteeixo_X=100, ajusteeixo_Y=50;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
	// Recupera o mouse
    C2D2_Mouse *mouse = C2D2_PegaMouse();

    // Variáveis para os botões, 1 se o mouse está em cima, 0 caso contrário
    int bjogar=0, bcreditos=0, bopcoes=0, brecordes=0, bsair=0;
	int x[4], y[4], posicao = 500, cont[] = {0,0,0,0,0}, var[] = {0,0,0,0,0};
    
    // Sincroniza para atualizar o teclado
	C2D2_Sincroniza();
	do
	{

        // Lógica: se pressiona ESC no menu, deve sair fora
        if(teclas[C2D2_ESC].pressionado)
            encerra=true;
        // Vê se o mouse está em cima de um botão e atualiza o estado
        if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, ajusteeixo_X+20,50+ajusteeixo_Y))
            bjogar=true;
        else
            bjogar=false;
        if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, ajusteeixo_X+20,190+ajusteeixo_Y))
            bcreditos=true;
        else
            bcreditos=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, ajusteeixo_X+20,260+ajusteeixo_Y))
            bopcoes=true;
        else
            bopcoes=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, ajusteeixo_X+20,330+ajusteeixo_Y))
            bsair=true;
        else
            bsair=false;
        if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, ajusteeixo_X+20,120+ajusteeixo_Y))
            brecordes=true;
        else
            brecordes=false;
        // Se o botão do mouse está pressionado, toma uma ação
        if(mouse->botoes[C2D2_MESQUERDO].pressionado)
        {
            // O botão ativo é o botão da ação equivalente
            if(bjogar==1)
                estadoatual = 2;
            else if(bcreditos==1)
                estadoatual=3;
			else if(bopcoes==1)
				KBUM_TelaOpcoes();
			else if(brecordes==1)
				KBUM_TelaRecordes();
            else if(bsair==1)
                encerra=true;
        }
        
        // Limpa a tela e desenha
		C2D2_LimpaTela();
        // Desenha a tela de título
        C2D2_DesenhaSprite(titulo, 0, 0, 0);
        // Desenha os botões de acordo com o estado
		//C2D2_DesenhaSprite(placametalica, 0, ajusteeixo_X-50, ajusteeixo_Y-5);

		KBUM_DesenhaBotao(ajusteeixo_X+20,ajusteeixo_Y+50,200,60,bjogar,&cont[0],&var[0]);
		KBUM_DesenhaBotao(ajusteeixo_X+20,190+ajusteeixo_Y,200,60,bcreditos,&cont[1],&var[1]);
		KBUM_DesenhaBotao(ajusteeixo_X+20,260+ajusteeixo_Y,200,60,bopcoes,&cont[2],&var[2]);
		KBUM_DesenhaBotao(ajusteeixo_X+20,330+ajusteeixo_Y,200,60,bsair,&cont[3],&var[3]);
		KBUM_DesenhaBotao(ajusteeixo_X+20,120+ajusteeixo_Y,200,60,brecordes,&cont[4],&var[4]);
		/*
        C2D2_DesenhaSprite(botao_menu, bcreditos, ajusteeixo_X+20,190+ajusteeixo_Y);
		C2D2_DesenhaSprite(botao_menu, bopcoes, ajusteeixo_X+20,260+ajusteeixo_Y);
        C2D2_DesenhaSprite(botao_menu, bsair, ajusteeixo_X+20,330+ajusteeixo_Y);  
		C2D2_DesenhaSprite(botao_menu, brecordes, ajusteeixo_X+20,120+ajusteeixo_Y); */ 
		C2D2_DesenhaTexto(fonte32, ajusteeixo_X+120, 65+ajusteeixo_Y, "Jogar", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, ajusteeixo_X+120, 205+ajusteeixo_Y, "Creditos", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, ajusteeixo_X+120, 275+ajusteeixo_Y, "Opções", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, ajusteeixo_X+120, 345+ajusteeixo_Y, "Sair", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, ajusteeixo_X+120, 135+ajusteeixo_Y, "Recordes", C2D2_TEXTO_CENTRALIZADO);
		

		//BRUNO//
		/**C2D2_DesenhaSprite(vidro, bjogar, ajusteeixo_X+20,50+ajusteeixo_Y);
		C2D2_DesenhaSprite(vidro, bcreditos, ajusteeixo_X+20,190+ajusteeixo_Y);
		C2D2_DesenhaSprite(vidro, bopcoes, ajusteeixo_X+20,260+ajusteeixo_Y);
        C2D2_DesenhaSprite(vidro, bsair, ajusteeixo_X+20,330+ajusteeixo_Y);  
		C2D2_DesenhaSprite(vidro, brecordes, ajusteeixo_X+20,120+ajusteeixo_Y);/**




		/*x[0]=x[3] = ajusteeixo_X+20;
		x[1]=x[2] = ajusteeixo_X+220;
		y[0]=y[1] = 50+ajusteeixo_Y;
		y[2]=y[3] = 50+ajusteeixo_Y +60;
		C2D2_DesenhaSpriteEfeito(botao_menu, bjogar, x, y, 255, 255, 255, cont);*/

        Seta();
		// Faz a troca do front buffer com o back buffer e atualiza as entradas
		C2D2_Sincroniza();
	}
	while(!encerra && estadoatual==1);
}

void KBUM_FULLFINISH()
{
	CA2_PausaMusica();
	int ok=0;
	int cont=0, cont2=0, var=0;
	//int maxletras=0;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();

    // Variável para o botão, 1 se o mouse está em cima, 0 caso contrário
    int bok=0;
	do
	{
        // Vê se o mouse está em cima de um botão e atualiza o estado
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 800, 680))
			bok=true;
		else
			bok=false;
		
        // Se o botão do mouse está pressionado, toma uma ação
        if(mouse->botoes[C2D2_MESQUERDO].pressionado)
        {
            // O botão ativo é o botão da ação equivalente
            if(bok==1)
				ok=1;
        }

		// Limpa a tela e desenha
		C2D2_LimpaTela();
		// Desenha Fundo da tela de creditos
		//C2D2_DesenhaSprite(titulo, 0, 0, 0);
		C2D2P_RetanguloPintado(0,0, 1024,768,0, 0,0);
		
        // Desenha o botão de acordo com o estado
		//C2D2_DesenhaSprite(botao_menu, bok, 800,680);
		KBUM_DesenhaBotao(800,600,200,60,bok,&cont2,&var);
		C2D2_DesenhaTexto(fonte32, 900, 695, "ok", C2D2_TEXTO_CENTRALIZADO);
		if(cont > 10)
		{
			C2D2_DesenhaTexto(fonte64, 512, 200, "YEEEESSSSS!!!!", C2D2_TEXTO_CENTRALIZADO);
			if(cont > 20)
				cont =0;
		}
		C2D2_DesenhaTexto(fonte64, 512, 300, "Parabéns, você completou", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte64, 512, 400, "com sucesso o jogo", C2D2_TEXTO_CENTRALIZADO);
		cont++;

		Seta();
		// Faz a troca do front buffer com o back buffer e atualiza as entradas
		C2D2_Sincroniza();
	}
	while(ok==0);
}
void KBUM_GameOver()
{
	CA2_PausaMusica();
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	int exec=70;
	do
	{
		C2D2_LimpaTela();
		//Desenha a tela de game over
		C2D2_DesenhaSprite(titulo, 0, 0, 0);
		C2D2_DesenhaSprite(titulopausa, 0, 0, 0);
		C2D2_DesenhaTexto(fonte64, 512, 300, "GAME", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte64, 512, 400, "OVER", C2D2_TEXTO_CENTRALIZADO);
		Seta();

		C2D2_Sincroniza();

		exec--;
	}
	while(exec!=0);
}
void Seta()
{
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	mira=(float)(mira+0.25);
	if(mira==10)
		mira=0;
	C2D2_DesenhaSprite(spmira, (int)mira, mouse->x, mouse->y);
}

/*
void KBUM_Tela_ENTRA_Rec(char novorec[], int *maxletras, int *cont)
{
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();
	int i, j= *maxletras;
	for(i=10; i<=19; i++)
	{
		if(j+2 > MAXLETRASRECORDES)
		{
			C2D2_DesenhaSprite(linha1rec, i+10, 50+i*30, 450);
		}
		else if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, linha1rec, i, 50+i*30, 450) &&
				(mouse->botoes[C2D2_MESQUERDO].pressionado))
		{
			C2D2_DesenhaSprite(linha1rec, i-10, 50+i*30, 450);
			switch(i)
			{
			case 10:
				novorec[j] = 'q';
				j++;
				novorec[j] = '\0';
				break;
			case 11:
				novorec[j] = 'w';
				j++;
				novorec[j] = '\0';
				break;
			case 12:
				novorec[j] = 'e';
				j++;
				novorec[j] = '\0';
				break;
			case 13:
				novorec[j] = 'r';
				j++;
				novorec[j] = '\0';
				break;
			case 14:
				novorec[j] = 't';
				j++;
				novorec[j] = '\0';
				break;
			case 15:
				novorec[j] = 'y';
				j++;
				novorec[j] = '\0';
				break;
			case 16:
				novorec[j] = 'u';
				j++;
				novorec[j] = '\0';
				break;
			case 17:
				novorec[j] = 'i';
				j++;
				novorec[j] = '\0';
				break;
			case 18:
				novorec[j] = 'o';
				j++;
				novorec[j] = '\0';
				break;
			case 19:
				novorec[j] = 'p';
				j++;
				novorec[j] = '\0';
				break;
			}
		}
		else
			C2D2_DesenhaSprite(linha1rec, i, 50+i*30, 450);
	}
	if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, recenter, 1, 50+i*30, 450) &&
				(mouse->botoes[C2D2_MESQUERDO].pressionado) && j>0)
	{
		C2D2_DesenhaSprite(recenter, 0, 50+i*30, 450);
		KBUM_ENTER(novorec);
		pts=0;
	}
	else
		C2D2_DesenhaSprite(recenter, 1, 50+i*30, 450);
	for(i=10; i<=19; i++)
	{
		if(j+2 > MAXLETRASRECORDES)
		{
			C2D2_DesenhaSprite(linha2rec, i+10, 50+i*30, 480);
		}
		else if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, linha2rec, i, 50+i*30, 480) &&
				(mouse->botoes[C2D2_MESQUERDO].pressionado))
		{
			C2D2_DesenhaSprite(linha2rec, i-10, 50+i*30, 480);
			switch(i)
			{
			case 10:
				novorec[j] = 'a';
				j++;
				novorec[j] = '\0';
				break;
			case 11:
				novorec[j] = 's';
				j++;
				novorec[j] = '\0';
				break;
			case 12:
				novorec[j] = 'd';
				j++;
				novorec[j] = '\0';
				break;
			case 13:
				novorec[j] = 'f';
				j++;
				novorec[j] = '\0';
				break;
			case 14:
				novorec[j] = 'g';
				j++;
				novorec[j] = '\0';
				break;
			case 15:
				novorec[j] = 'h';
				j++;
				novorec[j] = '\0';
				break;
			case 16:
				novorec[j] = 'j';
				j++;
				novorec[j] = '\0';
				break;
			case 17:
				novorec[j] = 'k';
				j++;
				novorec[j] = '\0';
				break;
			case 18:
				novorec[j] = 'l';
				j++;
				novorec[j] = '\0';
				break;
			case 19:
				novorec[j] = 'ç';
				j++;
				novorec[j] = '\0';
				break;
			}
		}
		else
			C2D2_DesenhaSprite(linha2rec, i, 50+i*30, 480);
	}
	for(i=7; i<=13; i++)
	{
		if(j+2 > MAXLETRASRECORDES)
		{
			C2D2_DesenhaSprite(linha3rec, i+7, 160+i*30, 510);
		}
		else if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, linha3rec, i, 160+i*30, 510) &&
				(mouse->botoes[C2D2_MESQUERDO].pressionado))
		{
			C2D2_DesenhaSprite(linha3rec, i-7, 160+i*30, 510);
			switch(i)
			{
			case 7:
				novorec[j] = 'z';
				j++;
				novorec[j] = '\0';
				break;
			case 8:
				novorec[j] = 'x';
				j++;
				novorec[j] = '\0';
				break;
			case 9:
				novorec[j] = 'c';
				j++;
				novorec[j] = '\0';
				break;
			case 10:
				novorec[j] = 'v';
				j++;
				novorec[j] = '\0';
				break;
			case 11:
				novorec[j] = 'b';
				j++;
				novorec[j] = '\0';
				break;
			case 12:
				novorec[j] = 'n';
				j++;
				novorec[j] = '\0';
				break;
			case 13:
				novorec[j] = 'm';
				j++;
				novorec[j] = '\0';
				break;
			}
		}
		else
			C2D2_DesenhaSprite(linha3rec, i, 160+i*30, 510);
	}
	if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, backspace, 1, 160+i*30, 510) &&
				(mouse->botoes[C2D2_MESQUERDO].pressionado) && j>0)
	{
		C2D2_DesenhaSprite(backspace, 0, 160+i*30, 510);
		j--;
		novorec[j] = '\0';
	}
	else
		C2D2_DesenhaSprite(backspace, 1, 160+i*30, 510);
	C2D2_DesenhaTexto(fonte32, 512, 600, novorec, C2D2_TEXTO_CENTRALIZADO);
	C2D2_DesenhaTexto(fonte32, 512, 550, "Digite seu nome:", C2D2_TEXTO_CENTRALIZADO);
	if(*cont > 10)
	{
		C2D2_DesenhaTexto(fonte32, 512, 405, "Novo Recorde!!!", C2D2_TEXTO_CENTRALIZADO);
		if(*cont > 20)
			*cont =0;
	}
	*maxletras = j;
}
*/

void KBUM_TelaRecordes()
{
	char novorec[MAXLETRASRECORDES];
	novorec[0] = '\0';
	int voltar=0;
	int i, j=0,cont=0, cont2=0, var=0;
	//int maxletras=0;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();

    // Variável para o botão, 1 se o mouse está em cima, 0 caso contrário
    int bvoltar=0;
	
	// Buffer p/ o sprintf
	char buffer [50];
    // Sincroniza para atualizar o teclado
	C2D2_Sincroniza();
	do
	{
        // Lógica: se pressiona ESC no menu, deve sair fora
        if(teclas[C2D2_ESC].pressionado)
            estadoatual=1;
        // Vê se o mouse está em cima de um botão e atualiza o estado
		if(pts==0)
		{
			if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 800, 680))
				bvoltar=true;
			else
				bvoltar=false;
		}
        // Se o botão do mouse está pressionado, toma uma ação
        if(mouse->botoes[C2D2_MESQUERDO].pressionado)
        {
            // O botão ativo é o botão da ação equivalente
            if(bvoltar==1)
				voltar=1;
        }

		// Limpa a tela e desenha
		C2D2_LimpaTela();
		// Desenha Fundo da tela de creditos
		C2D2_DesenhaSprite(titulo, 0, 0, 0);
		C2D2P_RetanguloPintado(320,100, 700,650,0, 0,0);

		for(i=0;i<6;i++)
		{
			gravabuffer (buffer, "%d", recpts[i]);
			C2D2_DesenhaTexto(fonte32, 425, 200+(32*i), buffer, C2D2_TEXTO_CENTRALIZADO);
		}
		C2D2_DesenhaTexto(fonte32, 575, 200, nome1, C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 575, 232, nome2, C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 575, 264, nome3, C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 575, 296, nome4, C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 575, 328, nome5, C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 575, 360, nome6, C2D2_TEXTO_CENTRALIZADO);
		
        // Desenha o botão de acordo com o estado
		if(pts==0)
		{
			//C2D2_DesenhaSprite(botao_menu, bvoltar, 800,680);
			KBUM_DesenhaBotao(800,680,200,60,bvoltar,&cont2,&var);
			C2D2_DesenhaTexto(fonte32, 900, 695, "voltar", C2D2_TEXTO_CENTRALIZADO);
		}
		C2D2_DesenhaTexto(fonte64, 512, 30, "Recordes", C2D2_TEXTO_CENTRALIZADO);

		if(pts>recpts[5])
		{
			//j++;
			//KBUM_Tela_ENTRA_Rec(novorec, &maxletras, &j);
			leteclado(novorec,MAXLETRASRECORDES-1,&j);
			C2D2_DesenhaTexto(fonte32, 512, 600, novorec, C2D2_TEXTO_CENTRALIZADO);
			C2D2_DesenhaTexto(fonte32, 512, 550, "Digite seu nome:", C2D2_TEXTO_CENTRALIZADO);
			if(cont > 10)
			{
				C2D2_DesenhaTexto(fonte32, 512, 405, "Novo Recorde!!!", C2D2_TEXTO_CENTRALIZADO);
				if(cont > 20)
					cont =0;
			}
			cont++;
			if(teclas[C2D2_ENTER].pressionado)
			{
				KBUM_ENTER(novorec);
				pts=0;
			}
		}

		Seta();
		// Faz a troca do front buffer com o back buffer e atualiza as entradas
		C2D2_Sincroniza();
	}
	while(voltar==0);
}

void KBUM_TelaCreditos()
{
	int sobecred=768;
	double sobe=0;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();

    // Variável para o botão, 1 se o mouse está em cima, 0 caso contrário
    int bvoltar=0, cont=0, var=0;
    
    // Sincroniza para atualizar o teclado
	C2D2_Sincroniza();
	do
	{
		sobe=sobe+0.5;
        // Lógica: se pressiona ESC no menu, deve sair fora
        if(teclas[C2D2_ESC].pressionado)
            estadoatual=1;
        // Vê se o mouse está em cima de um botão e atualiza o estado
        if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 800, 680))
            bvoltar=true;
        else
            bvoltar=false;
        // Se o botão do mouse está pressionado, toma uma ação
        if(mouse->botoes[C2D2_MESQUERDO].pressionado)
        {
            // O botão ativo é o botão da ação equivalente
            if(bvoltar==1)
                estadoatual=1;
        }
        
        // Limpa a tela e desenha
		C2D2_LimpaTela();
		C2D2_DesenhaSprite(titulo, 0, 0,0);
		C2D2P_RetanguloPintado(16,16, 1008,752,0, 0,0);
        // Desenha o botão de acordo com o estado
        //C2D2_DesenhaSprite(botao_menu, bvoltar, 800,680);
		KBUM_DesenhaBotao(800,680,200,60,bvoltar,&cont,&var);

		C2D2_DesenhaSprite(sdl_button, 0, 448,(int)(5+sobecred-sobe));
		C2D2_DesenhaTexto(fonte32, 512, (int)(84+sobecred-sobe), "Produtores da SDL", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, (int)(154+sobecred-sobe), "Professores:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, (int)(187+sobecred-sobe), "Paulo Vinícius Woslki Radtke", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, (int)(187+sobecred-sobe+32), "Fabio Vinicius Binder", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, (int)(187+sobecred-sobe+64), "Claudio Ricardo Vieira Carvilhe", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, (int)(247+sobecred-sobe+64), "Jogo produzido por:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, (int)(280+sobecred-sobe+64), "Guilherme Pinho Mattioli", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, (int)(313+sobecred-sobe+64), "Pâmela de Assis Beltrani", C2D2_TEXTO_CENTRALIZADO);
		//C2D2_DesenhaTexto(fonte32, 512, (int)(346+sobecred-sobe+64), "&", C2D2_TEXTO_CENTRALIZADO);
		//C2D2_DesenhaTexto(fonte32, 512, (int)(379+sobecred-sobe+64), "Bruno Kostiuk", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, (int)(346+sobecred-sobe+64), "Bruno Kostiuk", C2D2_TEXTO_CENTRALIZADO);

		C2D2_DesenhaTexto(fonte32, 900, 695, "Voltar", C2D2_TEXTO_CENTRALIZADO);

		Seta();

		// Faz a troca do front buffer com o back buffer e atualiza as entradas
		C2D2_Sincroniza();
	}
	while(estadoatual==3);    
}

void KBUM_TelaOpcoes()
{
	int i;
	int desligamudo=1;
	char bufferA [50];
	char bufferB [50];
	int b1, b2;
	int voltar=0;
	// Recupera o teclado
	C2D2_Botao *teclas = C2D2_PegaTeclas();
    C2D2_Mouse *mouse = C2D2_PegaMouse();

    // Variável para o botão, 1 se o mouse está em cima, 0 caso contrário
    int bvoltar=0;
	int bmusicaA=0;
	int bmusicaB=0;
	int befeitoA=0;
	int befeitoB=0;
	int bmudo=0;
	int bscreen=0;
	int blimparec=0;
	int z;
	int limpo=0;
	int cont[] = {0,0,0,0,0,0,0,0};
	int var[] = {0,0,0,0,0,0,0,0};
    // Sincroniza para atualizar o teclado
	C2D2_Sincroniza();
	do
	{
		b1=(int)volmusica;
		b2=(int)volefeito;
		gravabuffer (bufferA, "%d", b1);
		gravabuffer (bufferB, "%d", b2);
        // Lógica: se pressiona ESC no menu, deve sair fora
        if(teclas[C2D2_ESC].pressionado)
            estadoatual=1;
        // Vê se o mouse está em cima de um botão e atualiza o estado
        if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 800, 680))
            bvoltar=true;
        else
            bvoltar=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_simples, 0, 52, 145))
            bmusicaA=true;
        else
            bmusicaA=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_simples, 0, 300, 145))
            bmusicaB=true;
        else
            bmusicaB=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_simples, 0, 676,145))
            befeitoA=true;
        else
            befeitoA=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_simples, 0, 924,145))
            befeitoB=true;
        else
            befeitoB=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 412,235))
            bmudo=true;
        else
            bmudo=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 412,335))
            bscreen=true;
        else
            bscreen=false;
		if(C2D2_ColidiuSprites(spmira, 10, mouse->x, mouse->y, botao_menu, 0, 412,485))
			blimparec=true;
        else
            blimparec=false;
        // Limpa a tela e desenha
		C2D2_LimpaTela();
        // Se o botão do mouse está pressionado, toma uma ação
        if(mouse->botoes[C2D2_MESQUERDO].ativo)
        {
            // O botão ativo é o botão da ação equivalente
            if(bvoltar==1)
                voltar=1;
			else if(bmusicaA==1)
				volmusica=(float)(volmusica-VELOCIDADE_MUSICA_MOUSE);
			else if(bmusicaB==1)
				volmusica=(float)(volmusica+VELOCIDADE_MUSICA_MOUSE);
			else if(befeitoA==1)
			{
				volefeito=(float)(volefeito-VELOCIDADE_MUSICA_MOUSE);
				CA2_TocaEfeito(etiro,0);
			}
			else if(befeitoB==1)
			{
				volefeito=(float)(volefeito+VELOCIDADE_MUSICA_MOUSE);
				CA2_TocaEfeito(etiro,0);
			}
			else if (blimparec==1)
			{
				for(z=20000, i=0;i<6;i++, z=z/2)
				{
					recpts[i] = z;
				}
				copiastring_modoMATTIOLI(nome1,"mattioli");
				copiastring_modoMATTIOLI(nome2,"pam");
				copiastring_modoMATTIOLI(nome3,"bruno");
				copiastring_modoMATTIOLI(nome4,"zinn");
				copiastring_modoMATTIOLI(nome5,"maya");
				copiastring_modoMATTIOLI(nome6,"tulio");
				/*copiastring_modoMATTIOLI(nome1,"0000000");
				copiastring_modoMATTIOLI(nome2,"000000");
				copiastring_modoMATTIOLI(nome3,"666666");
				copiastring_modoMATTIOLI(nome4,"12345678");
				copiastring_modoMATTIOLI(nome5,"8888888");
				copiastring_modoMATTIOLI(nome6,"999999");*/
				limpo=1;
			}
        }
		if(mouse->botoes[C2D2_MESQUERDO].pressionado)
        {
			if(bmudo==1)
			{
				if(onoffmudo==1)
					onoffmudo=0;
				else
				{
					volmusicaanterior=volmusica;
					volefeitoanterior=volefeito;
					onoffmudo=1;
				}
			}
			else if(bscreen==1)
			{
				if (onoffscreen==1)
					onoffscreen=0;
				else
					onoffscreen=1;
				FILE *pf;
				pf = abrearquivo("CFG.KBUM", "wb");
				fwrite(&onoffscreen, sizeof(float), 1,pf);
				fclose(pf);
			}
		}
		for(float i=0;i<=volmusica;i=(float)(i+0.5))
			C2D2_DesenhaSprite(botao_vol2, 0, (int)(i*1.8+110),145);
		for(float i=0;i<=volefeito;i=(float)(i+0.5))
			C2D2_DesenhaSprite(botao_vol2, 0, (int)(i*1.8+734),145);
		C2D2_DesenhaSprite(titulo2, 0, 0,0);
		//C2D2_DesenhaSprite(botao_menu, bmudo, 412,235);
		KBUM_DesenhaBotao(412,235,200,60,bmudo,&cont[0],&var[7]);
		C2D2_DesenhaTexto(fonte32, 512, 200, "Mudo:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, 300, "Tela Cheia:", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 512, 450, "Limpar Recordes:", C2D2_TEXTO_CENTRALIZADO);
		KBUM_DesenhaBotao(412,335,200,60,bscreen,&cont[1],&var[5]);
		//C2D2_DesenhaSprite(botao_menu, bscreen, 412,335);
		KBUM_DesenhaBotao(412,485,200,60,blimparec,&cont[2],&var[6]);
		//C2D2_DesenhaSprite(botao_menu, blimparec, 412,485);

		//Recorde limpo?			
		if(limpo==1)
			C2D2_DesenhaTexto(fonte32, 512, 545, "Limpo!", C2D2_TEXTO_CENTRALIZADO);
		//Fim Recorde Limpo

		if(blimparec==0)
		{
			C2D2_DesenhaTexto(fonte32, 512, 500, "Não", C2D2_TEXTO_CENTRALIZADO);
			limpo=0;
		}
		else
			C2D2_DesenhaTexto(fonte32, 512, 500, "Sim", C2D2_TEXTO_CENTRALIZADO);
		if(screenantes!=onoffscreen)
		{
			C2D2_DesenhaTexto(fonte32, 512, 400, "Reinicie para as alterações entrarem em vigor!", C2D2_TEXTO_CENTRALIZADO);
		}
		if(onoffscreen==1)
		{
			C2D2_DesenhaTexto(fonte32, 512, 350, "Sim", C2D2_TEXTO_CENTRALIZADO);
		}
		else
		{
			C2D2_DesenhaTexto(fonte32, 512, 350, "Não", C2D2_TEXTO_CENTRALIZADO);
		}
		if(onoffmudo==1)
		{
			desligamudo=0;
			volmusica=(float)(volmusica-VELOCIDADE_MUSICA_MUDO);
			volefeito=(float)(volefeito-VELOCIDADE_MUSICA_MUDO);
			C2D2_DesenhaTexto(fonte32, 512, 250, "Sim", C2D2_TEXTO_CENTRALIZADO);
		}
		else if(desligamudo==0)
		{
			if (volmusica<=volmusicaanterior)
				volmusica=(float)(volmusica+VELOCIDADE_MUSICA_MUDO);
			if (volefeito<=volefeitoanterior)
				volefeito=(float)(volefeito+VELOCIDADE_MUSICA_MUDO);
			if (volmusica>=volmusicaanterior)
				if(volefeito>=volefeitoanterior)
					desligamudo=1;

			if(volmusica > volmusicaanterior)
				volmusica = volmusicaanterior;
			if(volefeito > volefeitoanterior)
				volefeito = volefeitoanterior;
			C2D2_DesenhaTexto(fonte32, 512, 250, "Não", C2D2_TEXTO_CENTRALIZADO);
		}
		else
			C2D2_DesenhaTexto(fonte32, 512, 250, "Não", C2D2_TEXTO_CENTRALIZADO);
		//C2D2_DesenhaSprite(botao_simples, bmusicaA, 52,145); //AQUI!!!
		KBUM_DesenhaBotao(52,145,50,60,bmusicaA,&cont[4],&var[0],1);
		C2D2_DesenhaTexto(fonte64, 78, 140, "-", C2D2_TEXTO_CENTRALIZADO);
		//C2D2_DesenhaSprite(botao_simples, bmusicaB, 300,145);
		KBUM_DesenhaBotao(300,145,50,60,bmusicaB,&cont[5],&var[1],1);
		C2D2_DesenhaTexto(fonte64, 327, 140, "+", C2D2_TEXTO_CENTRALIZADO);
		//C2D2_DesenhaSprite(botao_simples, befeitoA, 676,145);
		KBUM_DesenhaBotao(676,145,50,60,befeitoA,&cont[6],&var[2],1);
		C2D2_DesenhaTexto(fonte64, 702, 140, "-", C2D2_TEXTO_CENTRALIZADO);
		//C2D2_DesenhaSprite(botao_simples, befeitoB, 924,145);
		KBUM_DesenhaBotao(924,145,50,60,befeitoB,&cont[7],&var[3],1);
		C2D2_DesenhaTexto(fonte64, 951, 140, "+", C2D2_TEXTO_CENTRALIZADO);
        //C2D2_DesenhaSprite(botao_menu, bvoltar, 800,680);
		KBUM_DesenhaBotao(800,680,200,60,bvoltar,&cont[3],&var[4]);
		C2D2_DesenhaTexto(fonte32, 900, 695, "Voltar", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte64, 512, 30, "Opções", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 200, 100, "Música (%):", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 202, 160, bufferA, C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 824, 100, "Efeitos (%):", C2D2_TEXTO_CENTRALIZADO);
		C2D2_DesenhaTexto(fonte32, 826, 160, bufferB, C2D2_TEXTO_CENTRALIZADO);
        Seta();		
		if (volmusica<0)
			volmusica=0;
		else if (volmusica>100)
			volmusica=100;
		if (volefeito<0)
			volefeito=0;
		else if (volefeito>100)
			volefeito=100;
		C2D2_Sincroniza();
		CA2_AjustaVolume((int)volmusica, (int)volefeito);
	}while(voltar==0);
}

int main(int narg, char **valarg)
{
	int i;
	// Deixa os números aleatórios a cada vez que o programa roda
	srand(time_t(0));	
	int z[6];
	// Inicia a Chien2D 2 e testa se deu tudo certo
	FILE *pf;
	pf = abrearquivo("CFG.KBUM", "rb");
	fread(&onoffscreen, sizeof(float), 1,pf);
	fclose(pf);
	//Le os recordes dentro do jogo
	pf = abrearquivo("RECP.KBUM", "rb");
	for(i=0;i<6;i++)
		fread(&recpts[i], sizeof(int), 1,pf);
	fclose(pf);
	pf = abrearquivo("REC.REC", "rb");
	for(i=0;i<6;i++)
		fread(&z[i], sizeof(int), 1,pf);
	fclose(pf);	
	pf = abrearquivo("RECN.KBUM", "rb");
	fread(nome1, sizeof(char), z[0],pf);
	fread(nome2, sizeof(char), z[1],pf);
	fread(nome3, sizeof(char), z[2],pf);
	fread(nome4, sizeof(char), z[3],pf);
	fread(nome5, sizeof(char), z[4],pf);
	fread(nome6, sizeof(char), z[5],pf);
	fclose(pf);
	strcopia(nome1,crip_descrip(1,nome1));
	strcopia(nome2,crip_descrip(1,nome2));
	strcopia(nome3,crip_descrip(1,nome3));
	strcopia(nome4,crip_descrip(1,nome4));
	strcopia(nome5,crip_descrip(1,nome5));
	strcopia(nome6,crip_descrip(1,nome6));
	// fim da leitura dos recordes
	screenantes=onoffscreen;
	if(onoffscreen==1)
	{
		if(C2D2_Inicia(1024, 768, C2D2_TELA_CHEIA, C2D2_DESENHO_OPENGL, "Mini Nave K-Bum"))
			printf("Iniciou a Chien2D 2 com sucesso\n");
		else
		{
			printf("Falhou ao iniciar a Chien2D 2. Encerrando o programa.\n");
			return 0;
		}
	}
	else
	{
		if(C2D2_Inicia(1024, 768, C2D2_JANELA, C2D2_DESENHO_OPENGL, "Mini Nave K-Bum"))
			printf("Iniciou a Chien2D 2 com sucesso\n");
		else
		{
			printf("Falhou ao iniciar a Chien2D 2. Encerrando o programa.\n");
			return 0;
		}
	}
	// Inicia as primitivas
	C2D2P_Inicia();
	// Inicia o sistema de áudio. Deve ser feito obrigatoriamente após iniciar a Chien2D 2
	if(CA2_Inicia())
		printf("Sistema de audio iniciado corretamente. O jogo vai rodar com sons e musica.\n");
	else
		printf("Nao foi possivel iniciar o sistema de audio. Vai rodar sem som e musicas :( ...\n");

    // Carrega os recursos e testa se pode continuar (se carregou tudo certo)
	//apagar depois:
	int a[MAXTIRO];/**/
	for(i=0;i<MAXTIRO;i++) a[i] =0;/**/
    if(KBUM_CarregaRecursos())
    {
		CA2_AjustaVolume((unsigned int)volmusica, (unsigned int)volefeito);
        do
	    {
            switch(estadoatual)
            {
                case 1:
					CA2_TocaMusica(mfundo, -1);
                    KBUM_TelaPrincipal();
                    break;
                case 2:
					KBUM_motraTeclas();
					CA2_PausaMusica();
					pts=pontos=0;
					LifP = 3;
					CA2_TocaMusica(mjogo, -1);
					/**********************/
					/***	MiniNave1	***/
					/**********************/
					atualizatipomininave(1);

					KBUM_CalculaPosicaoEstrelas();/**/
					KBUM_TiraEstrelasDaTela(100,300,1,a,a,a);/**/

                    fase1();
					fase2();
					fase3();
					/**********************/
					/***	MiniNave2	***/
					/**********************/
					atualizatipomininave(2);
					LifP = 3;
					fase4();
					fase5();
					fase6();
					/**********************/
					/***	MiniNave3	***/
					/**********************/
					atualizatipomininave(3);
					LifP = 5;
					fase7();
					fase8();
					CA2_PausaMusica();
                    break;
                case 3:
					CA2_PausaMusica();
					CA2_TocaMusica(mcred, -1);
                    KBUM_TelaCreditos();
					CA2_PausaMusica();
                    break;
                default:
                    // Deu erro, encerra
                    encerra=true;
                    break;
            }
	    }
	    while(!encerra);
    }


	//Grava os recordes de dentro do jogo
	pf = abrearquivo("RECP.KBUM", "wb");
	for(i=0;i<6;i++)
		fwrite(&recpts[i], sizeof(int), 1,pf);
	fclose(pf);
	pf = abrearquivo("REC.REC", "wb");
	i = strlen(nome1);
	fwrite(&i, sizeof(int), 1,pf);
	i = strlen(nome2);
	fwrite(&i, sizeof(int), 1,pf);
	i = strlen(nome3);
	fwrite(&i, sizeof(int), 1,pf);
	i = strlen(nome4);
	fwrite(&i, sizeof(int), 1,pf);
	i = strlen(nome5);
	fwrite(&i, sizeof(int), 1,pf);
	i = strlen(nome6);
	fwrite(&i, sizeof(int), 1,pf);
	fclose(pf);	
	pf = abrearquivo("RECN.KBUM", "wb");
	strcopia(nome1,crip_descrip(2,nome1));
	strcopia(nome2,crip_descrip(2,nome2));
	strcopia(nome3,crip_descrip(2,nome3));
	strcopia(nome4,crip_descrip(2,nome4));
	strcopia(nome5,crip_descrip(2,nome5));
	strcopia(nome6,crip_descrip(2,nome6));
	fprintf(pf, "%s%s%s%s%s%s", nome1, nome2, nome3, nome4, nome5, nome6);
	/*//---------------
	fwrite(nome1, sizeof(char), strlen(nome1),pf);
	fwrite(nome2, sizeof(char), strlen(nome2),pf);
	fwrite(nome3, sizeof(char), strlen(nome3),pf);
	fwrite(nome4, sizeof(char), strlen(nome4),pf);
	fwrite(nome5, sizeof(char), strlen(nome5),pf);
	fwrite(nome6, sizeof(char), strlen(nome6),pf);
	//---------------*/
	fclose(pf);

    // Remove os recursos que estiverem carregados
    KBUM_DescarregaRecursos();
               
	// Encerra a Chien Audio 2
	CA2_Encerra();
	// Encerra a Chien2D 2
	C2D2_Encerra();
	return 0;
}

void KBUM_ENTER(char novorec[])
{
	if(recpts[0]<pts)
	{
		recpts[5] = recpts[4];
		recpts[4] = recpts[3];
		recpts[3] = recpts[2];
		recpts[2] = recpts[1];
		recpts[1] = recpts[0];
		recpts[0] = pts;
		copiastring_modoMATTIOLI(nome6,nome5);
		copiastring_modoMATTIOLI(nome5,nome4);
		copiastring_modoMATTIOLI(nome4,nome3);
		copiastring_modoMATTIOLI(nome3,nome2);
		copiastring_modoMATTIOLI(nome2,nome1);
		copiastring_modoMATTIOLI(nome1,novorec);
	}
	else if(recpts[1]<pts)
	{
		recpts[5] = recpts[4];
		recpts[4] = recpts[3];
		recpts[3] = recpts[2];
		recpts[2] = recpts[1];
		recpts[1] = pts;
		copiastring_modoMATTIOLI(nome6,nome5);
		copiastring_modoMATTIOLI(nome5,nome4);
		copiastring_modoMATTIOLI(nome4,nome3);
		copiastring_modoMATTIOLI(nome3,nome2);
		copiastring_modoMATTIOLI(nome2,novorec);
	}
	else if(recpts[2]<pts)
	{
		recpts[5] = recpts[4];
		recpts[4] = recpts[3];
		recpts[3] = recpts[2];
		recpts[2] = pts;
		copiastring_modoMATTIOLI(nome6,nome5);
		copiastring_modoMATTIOLI(nome5,nome4);
		copiastring_modoMATTIOLI(nome4,nome3);
		copiastring_modoMATTIOLI(nome3,novorec);
	}
	else if(recpts[3]<pts)
	{
		recpts[5] = recpts[4];
		recpts[4] = recpts[3];
		recpts[3] = pts;
		copiastring_modoMATTIOLI(nome6,nome5);
		copiastring_modoMATTIOLI(nome5,nome4);
		copiastring_modoMATTIOLI(nome4,novorec);
	}
	else if(recpts[4]<pts)
	{
		recpts[5] = recpts[4];
		recpts[4] = pts;
		copiastring_modoMATTIOLI(nome6,nome5);
		copiastring_modoMATTIOLI(nome5,novorec);
	}
	else if(recpts[5]<pts)
	{
		recpts[5] = pts;
		copiastring_modoMATTIOLI(nome6,novorec);
	}
}