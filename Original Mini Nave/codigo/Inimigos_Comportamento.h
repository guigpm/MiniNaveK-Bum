#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "chien2d2.h"

//raio do angulo q meche as coisas
#define RAIO_DA_PARADA 20
#define RAIO_DA_PARADA_AXE 35
#define RAIO_DA_PARADA_CHAOSKNIGHT 10

//quantia maxima de naves
#define MAX_NAVESINIMIGAS_MESMOTIPO 1600

//Pontuação por naves destruidas
#define PONTOS_DESTROI_FLUX 5
#define PONTOS_DESTROI_MARCO 15
#define PONTOS_DESTROI_CRYWOLVES 20
#define PONTOS_DESTROI_TIFIZ 25
#define PONTOS_DESTROI_DRAKE 30
#define PONTOS_DESTROI_BIZOROX 35
#define PONTOS_DESTROI_PURPLEREAVENS 40
#define PONTOS_DESTROI_CHAOSKNIGHT 45
#define PONTOS_DESTROI_AXE 50
//Pontuação por BOSS ou Super BOSS destruido
#define PONTOS_DESTROI_BOSS_FASE2 100
#define PONTOS_DESTROI_BOSS_FASE3 175
#define PONTOS_DESTROI_BOSS_FASE4 220
#define PONTOS_DESTROI_BOSS_FASE5 280
#define PONTOS_DESTROI_BOSS_FASE6 345
#define PONTOS_DESTROI_SUPERBOSS_FASE7 400
#define PONTOS_DESTROI_SUPERBOSS_FASE8 1000
//Tiros do Chefe (dois tiros = 1 para cada lado da nave)
#define TIROS_BOSS_FASE2 6

//Ajuste dos Inimigos em X
//(largura total/2)
#define AJUSTE_X_BOSS_FASE6 46
#define AJUSTE_X_SUPERBOSS_FASE7 60
//Ajuste padrão em Y para todos
#define AJUSTE_Y_BOSS_E_SUPERBOSS_TODAS_AS_FASES 32
//Número de Pixeis de relevancia para erro de precisão na colisão dos Chefes
#define AJUSTE_PADRAO_COLISAO 20

//Quantidade de tiros para destruir os inimigos
//(TIRO fases 7 e 8 com dobro de força) "VIDA_DO_INIMIGO/2 = FORÇA_DO_TIRO*2"
//Unica nave q se repete tirando a flux na 7 e 6 é: PURPLEREAVENS
#define TIRO_DESTROI_METEOROS 1
#define TIRO_DESTROI_FLUX 1
#define TIRO_DESTROI_MARCO 3
#define TIRO_DESTROI_CRYWOLVES 4
#define TIRO_DESTROI_TIFIZ 3
#define TIRO_DESTROI_DRAKE 4
#define TIRO_DESTROI_BIZOROX 5
#define TIRO_DESTROI_PURPLEREAVENS 4
#define TIRO_DESTROI_CHAOSKNIGHT 6
#define TIRO_DESTROI_AXE 8
//Quantidade de tiros para destruir BOSS e Super BOSS
#define TIRO_DESTROI_BOSS_FASE2 50
#define TIRO_DESTROI_BOSS_FASE3 75
#define TIRO_DESTROI_BOSS_FASE4 125
#define TIRO_DESTROI_BOSS_FASE5 190
#define TIRO_DESTROI_BOSS_FASE6 240
#define TIRO_DESTROI_SUPERBOSS_FASE7 275
#define TIRO_DESTROI_SUPERBOSS_FASE8 480

//Velocidade dos inimigos
#define VELOCIDADE_METEOROS 3
#define ACELERACAO_FLUX 0.125
#define VELOCIDADE_MARCO 2
#define VELOCIDADE_CRYWOLVES 4
#define VELOCIDADE_TIFIZ 3
#define VELOCIDADE_DRAKE 3
#define VELOCIDADE_BIZOROX 2
#define VELOCIDADE_PURPLEREAVENS 5
#define VELOCIDADE_CHAOSKNIGHT 4
#define VELOCIDADE_AXE 6
//Velocidade dos BOSS e Super BOSS
#define VELOCIDADE_BOSS_FASE2 2
#define VELOCIDADE_BOSS_FASE3 3
#define VELOCIDADE_BOSS_FASE4 4
#define VELOCIDADE_BOSS_FASE5 5
#define VELOCIDADE_BOSS_FASE6 5
#define VELOCIDADE_SUPERBOSS_FASE7 5
#define VELOCIDADE_SUPERBOSS_FASE8 4

#define MAXINIMIGOpFASE 30

//======Definição dos Inimigos dentro do MAPPY=======//

//Definição da numeração dentro do mapy dos inimigos
//#define MAPPY_INI_FLUX 1
//#define MAPPY_INI_MARCO 4
//#define MAPPY_INI_CRYWOLVES 3
//#define MAPPY_INI_TIFIZ 7
//#define MAPPY_INI_DRAKE 2
//#define MAPPY_INI_BIZOROX 9
//#define MAPPY_INI_PURPLEREAVENS 5
//#define MAPPY_INI_CHAOSKNIGHT 8
//#define MAPPY_INI_AXE 6
////Definição de numeração dos Meteoros
//	//posições 11 a 15 no mappy
//#define MAPPY_MET_1 11
//#define MAPPY_MET_2 12
//#define MAPPY_MET_3 13
//#define MAPPY_MET_4 14
//#define MAPPY_MET_5 15

//============FIM da Definição dos Inimigos===========//

//struct tinimigossimples
//{
//	int x,y,tiponave;
//	int tirospdistruir;
//}Axe[60], Chaosbots[60], PurpleRavens[60], Tifiz[60], Flux[60], Cryovores[60], Marc[60], Drake[60];
//struct tinimigoschefes
//{
//	int x,y,tiponave;
//	int tiros[MAXTIRO];
//	int tirospdistruir;
//};
//struct tinimigossuperboss
//{
//	int x,y,tiponave;
//	int tiros[MAXTIRO];
//	int especial[16];
//	int tirospdistruir;
//	//não mexer nas numerações(enquanto funciona)
//};
struct tinimigossimples
{
	int x,y,tiponave;
	float vidaini;
};

struct inikbum
{
	int x, y;
	//float explode;
	float tiroinimigo;
};

//Prototipos:
void inicia___vet_Meteoros();
void inicia___vet_Marco(struct tinimigossimples Vetordenaves[]);
void IC_METEOROS(int posicaodovetor, struct tinimigossimples vetordosmeteoros[], float posicaoemY);
void IC_FLUX(struct tinimigossimples Vetordenaves[], int posicaodovetor, float deslocamentoemY, float aceleracaoemX[], float aceleracaoemY[], int posicaomininaveemX, int posicaomininaveemY);
void IC_MARCO(struct tinimigossimples Vetordenaves[]);
void IC_DRAKE(struct tinimigossimples Vetordenaves[]);
void inicia___vet_TIFIZ(struct tinimigossimples Vetordenaves[]);
void IC_TIFIZ(struct tinimigossimples Vetordenaves[], int posicaodovetor);
void inicia___vet_CRYWOLVES(struct tinimigossimples Vetordenaves[]);
void IC_CRYWOLVES(struct tinimigossimples Vetordenaves[], int posicaodovetor);
void IC_associaXY(struct tinimigossimples Vetordenaves[]);
void IC_PURPLEREAVENS(struct tinimigossimples Vetordenaves[], float Y_deslocamento_geral);
void IC_AXE(struct tinimigossimples Vetordenaves[], float Y_deslocamento_geral);
void IC_associaXY_AXE(struct tinimigossimples Vetordenaves[]);
void IC_CHAOSKNIGHT(struct tinimigossimples Vetordenaves[], float Y_deslocamento_geral);
void IC_associaXY_CHAOSKNIGHT(struct tinimigossimples Vetordenaves[]);
void IC_DRAKE(struct tinimigossimples Vetordenaves[]);