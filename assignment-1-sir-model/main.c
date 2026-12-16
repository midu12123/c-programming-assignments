#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#define DIM 100


int N, kmax, kkmax, iflag, nret;
double a, b, x, y, z ;



int obtem_numeros_de_uma_linha_do_ficheiro (FILE *finicial,     //Função que lê os números de uma linha de um ficheiro
FILE *foutput, int *pN, double *pa, double *pb, int *pkmax){
char linha[DIM];
char *vret;
int N, kmax, nc , len ;
double a, b ;   //Inicializaçãoo das variáveis

    linha[0] = '\0';
    vret = fgets(linha, DIM, finicial);
    if (vret == NULL){
        return -2;  //O valor -2 serve para indicar que chegou ao fim do ficheiro
    }

    nc = sscanf(linha, "%d %lf %lf %d", &N, &a, &b, &kmax);//O programa recolhe os dados do ficheiro
    if (nc != 4 || N < 1 || kmax <1 || a <= 0.0 || b <= 0.0)
    {
        len = strlen(linha) - 1;
        linha[len]='\0';    //Elimina o carriage return
        strcat(linha," ERRO");
        fprintf(foutput, "%s \n", linha);
    }


    *pN = N; *pa = a; *pb = b; *pkmax = kmax;   //As variáveis são associadas aos endereços

return nc;
}

/*
    Simula um modelo matemático com base nos parâmetros fornecido

    Retorno:
    - 0 se x ou y se tornarem negativos durante a simulação.

    Observações:
    A função atualiza os valores de xmax, ymax, zmax e kkmax com base nas condições durante a simulação.
*/
int simulacaoModelo(int *pN, double *pa, double *pb, int *pkmax, double *xmax, double *ymax, double *zmax, int *kkmax){

    double xt, yt, zt, x, y, z ;
    int idays = 0 ;

    zt = (double)*pN;

    *kkmax = 1 ;
    xt = (zt - 1)/zt ;
    yt = 1/zt ;
    zt = 0.0 ;
    *xmax = xt ; *ymax = yt ; *zmax = zt ;

    while (idays < *pkmax){
        idays = idays + 1 ;
        x = xt - *pa * yt * xt ;
        y = yt + *pa * yt * xt - *pb * yt ;
        z = zt + *pb * yt ;

        // Verifica se x ou y tornam-se negativos
        if (x<0 || y<0){return 0;}
        xt = x ; yt = y ; zt = z ; // Atualiza xmax, ymax, zmax e kkmax se y for maior que ymax
        if(y>*ymax){
            *xmax = x ; *ymax = y ; *zmax = z ; *kkmax = idays ;
        }

    }
return 0;   // Retorna 0 em caso de condição inválida
}

int main(){
    FILE *fp;
    FILE *fs;
    double x=0.0, y=0.0, z=0.0 ;
    fp = fopen("parametros_aaa.txt","r");   //Ficheiro a ler
    fs = fopen("resultadosG4.txt","w"); //Ficheiro que apresenta os resultados

    if (fp == NULL){
        printf("Erro abertura  - Fim!\n");  //Caso não encontre o ficheiro que vai ler o programa não abrirá
        return 0;
    }


    /*
    Loop while para continuar a leitura do arquivo até encontrar a condição iflag != -2.
    */
    while (iflag != -2){

        iflag = obtem_numeros_de_uma_linha_do_ficheiro(fp, fs, &N, &a, &b, &kmax);  //Chama a função para obter números de uma linha do arquivo e armazena o resultado em iflag.

        if (iflag == 4 && N > 0 && kmax >0 && a > 0.0 && b > 0.0){  //Verifica se iflag é igual a 4 e se os valores obtidos são válidos
            nret = simulacaoModelo(&N, &a, &b, &kmax, &x, &y, &z, &kkmax);  // Chama a função simulacaoModelo para simular o modelo com os parâmetros fornecidos
            fprintf(fs,"%d %.4f %.4f %d OK %d %.4f %.4f %.4f \n", N, a, b, kmax, kkmax, x, y, z);   // Imprime os resultados no arquivo de saída se a simulação for bem-sucedida
                }

        }
    fclose(fp); //Fechar o ficheiro dos parametros
    fclose(fs); //Fechar o ficheiro das soluções
    return 0;
    }
