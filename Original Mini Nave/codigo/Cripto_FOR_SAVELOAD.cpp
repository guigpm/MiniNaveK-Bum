#include "Cripto_FOR_SAVELOAD.h"

// Função de entrada de caracteres
//int entrada()
//{
//	//Dados de entrana na string
//	printf("\nEscreva os Elementos <MINMUSCULO>:\n");
//	fflush(stdin);
//	gets(letras);
//	termos=strlen(letras);
//	return 0;
//}
//MAIN
char * crip_descrip(int escolha_UM_p_Descriptografar_e_DOIS_p_Criptografar,char string_p_crip_descrip[])
{
	int escolha = escolha_UM_p_Descriptografar_e_DOIS_p_Criptografar;
	/*
		Caso:
			escolha = 1
				Descriptografar
			escolha = 2
				Criptografar
	*/

	//Variaveis Globais
	char letracrip;
	char letra;
	int termos;
	int aux;
	//Vetor com a palavra
	char *vet;//vet[TAM];
	char *letras;//letras[TAM];
	int i=0;
	vet = (char *)malloc((strlen(string_p_crip_descrip)+1)*sizeof(char));
	letras = (char *)malloc((strlen(string_p_crip_descrip)+1)*sizeof(char));
//	while(string_p_crip_descrip[i] != '\0')
//		letras[i] = tolower(string_p_crip_descrip[i]);
//	letras[i] = '\0';
	strcpy(letras,string_p_crip_descrip);
	//Variavel Local do <MAIN>
	aux=0;
	termos=strlen(letras);
	//Menu simples
	//printf("\n1-> Descriptografar\n2-> Criptografar");
	//printf("\nEntre com a opcao: ");
	//scanf("%d",&escolha);
	//Entrada no menu
	switch(escolha)
	{
	case 1:
		{
			//entrada();
			for(i=0;i<termos;i++)
			{
				letra=letras[i];
				comparador_string(&i,vet,&letracrip,&letra,&termos,&aux);
			}
			//printf("\n\nTraducao: ");
			break;
		}
	case 2:
		{
			//entrada();
			for(i=0;i<termos;i++)
			{
				letra=letras[i];
				comparador_string2(&i,vet,&letracrip,&letra,&termos,&aux);
			}
			//printf("\n\nCriptografado: ");
			break;
		}
	default:
		{
			//printf("\nEscolha uma opcao valida\n");
			//main();
			break;
		}
	}
	/*for(i=0;i<termos;i++)
	{
		printf("%c",vet[i]);
	}*/
	i = strlen(string_p_crip_descrip);
	vet[i] = '\0';
	//printf("\n\nAperte <ENTER> para continuar\n\n");
	//system("pause>nul");
	//saida();
	return vet;
}
// Função de saida
//int saida()
//{
//	char sai;
//	printf("\nDeseja executar novamente? s/n <MINUSCULO>\n--> ");
//	scanf("%c",&sai);
//	if(sai=='s')
//	{
//		main();
//	}
//	else if(sai=='n')
//	{
//	}
//	else
//	{
//		saida();
//	}
//	return 0;
//}
//Função de Descriptografia
int comparador_string(int *ii, char vet[], char *letracripp, char *letraa, int *termoss, int *auxiliar)
{
	//Variavel Local do <comparador_string>
	int j=0, i = *ii;
	int aux = *auxiliar;
	char letracrip = *letracripp;
	char letra = *letraa;
	int termos = *termoss;
	do
	{
		if(aux==0)
		{
			if(letra==criptografia1[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==1)
		{
			if(letra==criptografia2[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==2)
		{
			if(letra==criptografia3[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==3)
		{
			if(letra==criptografia4[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==4)
		{
			if(letra==criptografia5[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==5)
		{
			if(letra==criptografia6[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==6)
		{
			if(letra==criptografia7[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==7)
		{
			if(letra==criptografia8[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==8)
		{
			if(letra==criptografia9[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==9)
		{
			if(letra==criptografia10[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==10)
		{
			if(letra==criptografia11[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==11)
		{
			if(letra==criptografia12[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==12)
		{
			if(letra==criptografia13[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==13)
		{
			if(letra==criptografia14[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==14)
		{
			if(letra==criptografia15[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==15)
		{
			if(letra==criptografia16[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==16)
		{
			if(letra==criptografia17[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==17)
		{
			if(letra==criptografia18[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==18)
		{
			if(letra==criptografia19[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==19)
		{
			if(letra==criptografia20[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==20)
		{
			if(letra==criptografia21[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==21)
		{
			if(letra==criptografia22[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==22)
		{
			if(letra==criptografia23[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==23)
		{
			if(letra==criptografia24[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==24)
		{
			if(letra==criptografia25[j])
			{
				letracrip=criptografia0[j];
			}
		}
		else if(aux==25)
		{
			if(letra==criptografia26[j])
			{
				letracrip=criptografia0[j];
				aux=-1;
			}
		}
		j++;
		vet[i]=letracrip;
	}while(j<(strlen(criptografia0)));
	aux++;
	*auxiliar = aux;
	*ii = i;
	*letracripp = letracrip;
	*letraa = letra;
	*termoss = letra;
	return 0;
}
//Função de Criptografia
int comparador_string2(int *ii, char vet[], char *letracripp, char *letraa, int *termoss, int *auxiliar)
{
	//Variavel Local do <comparador_string>
	int j, i = *ii;
	int aux = *auxiliar;
	char letracrip = *letracripp;
	char letra = *letraa;
	int termos = *termoss;
	j=0;
	do
	{
		if(aux==0)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia1[j];
			}
		}
		else if(aux==1)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia2[j];
			}
		}
		else if(aux==2)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia3[j];
			}
		}
		else if(aux==3)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia4[j];
			}
		}
		else if(aux==4)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia5[j];
			}
		}
		else if(aux==5)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia6[j];
			}
		}
		else if(aux==6)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia7[j];
			}
		}
		else if(aux==7)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia8[j];
			}
		}
		else if(aux==8)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia9[j];
			}
		}
		else if(aux==9)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia10[j];
			}
		}
		else if(aux==10)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia11[j];
			}
		}
		else if(aux==11)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia12[j];
			}
		}
		else if(aux==12)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia13[j];
			}
		}
		else if(aux==13)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia14[j];
			}
		}
		else if(aux==14)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia15[j];
			}
		}
		else if(aux==15)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia16[j];
			}
		}
		else if(aux==16)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia17[j];
			}
		}
		else if(aux==17)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia18[j];
			}
		}
		else if(aux==18)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia19[j];
			}
		}
		else if(aux==19)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia20[j];
			}
		}
		else if(aux==20)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia21[j];
			}
		}
		else if(aux==21)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia22[j];
			}
		}
		else if(aux==22)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia23[j];
			}
		}
		else if(aux==23)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia24[j];
			}
		}
		else if(aux==24)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia25[j];
			}
		}
		else if(aux==25)
		{
			if(letra==criptografia0[j])
			{
				letracrip=criptografia26[j];
				aux=-1;
			}
		}

		j++;
		vet[i]=letracrip;
	}while(j<(strlen(criptografia0)));
	aux++;
	*auxiliar = aux;
	*ii = i;
	*letracripp = letracrip;
	*letraa = letra;
	*termoss = letra;
	return 0;
}