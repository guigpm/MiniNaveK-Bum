#include <stdio.h>
#include <stdlib.h>
#include <conio.h>
#include <string.h>
//#include <ctype.h>
//Quantia de caracteres legiveis no teclado pelas strings
//#define TAM 16
//Strings de Criptografia e descriptografia <BASE> 'criptografia0'
#define criptografia0  "@!?,abcdefghijklmnopqrstuvwxyz 0123456789%&-_+ç#()=*.$"
#define criptografia1  "@!?,bcdefghijklmnopqrstuvwxyza 9012345678%&-_+ç#()=*.$"
#define criptografia2  "@!?,cdefghijklmnopqrstuvwxyzab 8901234567%&-_+ç#()=*.$"
#define criptografia3  "@!?,defghijklmnopqrstuvwxyzabc 7890123456%&-_+ç#()=*.$"
#define criptografia4  "@!?,efghijklmnopqrstuvwxyzabcd 6789012345%&-_+ç#()=*.$"
#define criptografia5  "@!?,fghijklmnopqrstuvwxyzabcde 5678901234%&-_+ç#()=*.$"
#define criptografia6  "@!?,ghijklmnopqrstuvwxyzabcdef 4567890123%&-_+ç#()=*.$"
#define criptografia7  "@!?,hijklmnopqrstuvwxyzabcdefg 3456789012%&-_+ç#()=*.$"
#define criptografia8  "@!?,ijklmnopqrstuvwxyzabcdefgh 2345678901%&-_+ç#()=*.$"
#define criptografia9  "@!?,jklmnopqrstuvwxyzabcdefghi 1234567890%&-_+ç#()=*.$"
#define criptografia10 "@!?,klmnopqrstuvwxyzabcdefghij 0123456789%&-_+ç#()=*.$"
#define criptografia11 "@!?,lmnopqrstuvwxyzabcdefghijk 9012345678%&-_+ç#()=*.$"
#define criptografia12 "@!?,mnopqrstuvwxyzabcdefghijkl 8901234567%&-_+ç#()=*.$"
#define criptografia13 "@!?,nopqrstuvwxyzabcdefghijklm 7890123456%&-_+ç#()=*.$"
#define criptografia14 "@!?,opqrstuvwxyzabcdefghijklmn 6789012345%&-_+ç#()=*.$"
#define criptografia15 "@!?,pqrstuvwxyzabcdefghijklmno 5678901234%&-_+ç#()=*.$"
#define criptografia16 "@!?,qrstuvwxyzabcdefghijklmnop 4567890123%&-_+ç#()=*.$"
#define criptografia17 "@!?,rstuvwxyzabcdefghijklmnopq 3456789012%&-_+ç#()=*.$"
#define criptografia18 "@!?,stuvwxyzabcdefghijklmnopqr 2345678901%&-_+ç#()=*.$"
#define criptografia19 "@!?,tuvwxyzabcdefghijklmnopqrs 1234567890%&-_+ç#()=*.$"
#define criptografia20 "@!?,uvwxyzabcdefghijklmnopqrst 0123456789%&-_+ç#()=*.$"
#define criptografia21 "@!?,vwxyzabcdefghijklmnopqrstu 9012345678%&-_+ç#()=*.$"
#define criptografia22 "@!?,wxyzabcdefghijklmnopqrstuv 8901234567%&-_+ç#()=*.$"
#define criptografia23 "@!?,xyzabcdefghijklmnopqrstuvw 7890123456%&-_+ç#()=*.$"
#define criptografia24 "@!?,yzabcdefghijklmnopqrstuvwx 6789012345%&-_+ç#()=*.$"
#define criptografia25 "@!?,zabcdefghijklmnopqrstuvwxy 5678901234%&-_+ç#()=*.$"
#define criptografia26 "@!?,abcdefghijklmnopqrstuvwxyz 4567890123%&-_+ç#()=*.$"



//Prototipos de Funções
char * crip_descrip(int escolha,char string_p_crip_descrip[]);
int comparador_string(int *ii, char vet[], char *letracripp, char *letraa, int *termoss, int *auxiliar);
int comparador_string2(int *ii, char vet[], char *letracripp, char *letraa, int *termoss, int *auxiliar);
//int entrada();
//int saida();