/*

        rotas.exe

        version 1.7 - Requisitos 1 a 7 sem erros conhecidos

        Last Change 28/3/2024

*/

#include "head.h"

Aero *head = NULL ;
Airlines *headA = NULL ;

int main(int argc, char *argv[])
{
    printf("\n\n      Welcome to the version 1.0 of app %s\n\n",*argv);           /* Welcome Message */

    char IATAp[4];
    char IATAc[4];
    int nvars = 0 ;
    int escalas = 0 ;
    int aux = 0 ;
    char flag[3] = "RA\n";  /* Flag para critérios de ordenação RA = Random ; CH = Crescente horario ; CD = Crescente distancia ; DH e DD idem para decrescente */

    argc--;                                          /*Utilizada para o controlo da leitura total da linha de comandos                    */
                                                     /*Permite combinar vários comandos na mesma execução                                 */
    argv++;

    const_aero();                                   /*Construção da lista dinâmica -Aero-         */
    ler_rotas(&headA,head) ;                        /*Construção das listas dinâmicas -Airlines- e -Rotas- */

// processamento dos comandos de consola

    if((strcmp(*argv,"-aeroportos"))==0){
        ver_aero(head);
        exit(0);
    }
    if((strcmp(*argv,"-voos"))==0){
        ver_voos(headA);
        exit(0);
    }
    if((strncmp(*argv,"-",1))!=0){
        nvars = sscanf(*argv,"%s",IATAp);
        argc-- ;
        argv++ ;
        nvars = sscanf(*argv,"%s",IATAc);
        argc-- ;
        argv++ ;
        if((strcmp(*argv,"-L"))!=0){
            printf("\n\n      sintaxe de comando errada: -L era esperado no terceiro parametro \n\n");           /* ERR message */
            exit(1);
        }
        argc-- ;
        argv++ ;
        nvars = sscanf(*argv,"%d",&escalas);

        argc--;
        argv++;
        while(argc--){
            if (strcmp(*argv,"-TC")==0){strncpy(flag,"CH",2);}
            if (strcmp(*argv,"-TD")==0){strncpy(flag,"DH",2);}
            if (strcmp(*argv,"-D")==0){strncpy(flag+1,"D",1);}
            argv++;
        }

        Pesrot *esc_zero = NULL ;
        Pesrot *esc_zero_p = NULL ;
        Pesrot *esc_zero_c = NULL ;

        Escala * link_od = NULL ;

        switch(escalas){
            case(0):
                pesq_pc(headA,&esc_zero,IATAp,IATAc);
                if(strncmp(flag,"CH",2)==0){ordena_ch(esc_zero);}
                if(strncmp(flag,"DH",2)==0){ordena_dh(esc_zero);}
                ler_esc_z(esc_zero);
            break ;
            case(1):
                pesq_p(headA,&esc_zero_p,IATAp, IATAc);
                pesq_c(headA,&esc_zero_c,IATAp, IATAc);

                aux = 0;

                if(strncmp(flag,"C",1)==0){ordena_ch(esc_zero_p);aux = 1;}
                if(strncmp(flag,"D",1)==0){ordena_dh(esc_zero_p);aux = 1;}

            /* Encontra aeroportos hub de ligação entre partida e chegada */

                link(&link_od,esc_zero_p,esc_zero_c,aux);

                if(strncmp(flag+1,"D",1)==0){ordena_d(&link_od);}

                ler_esc_l(link_od);

            break ;
            case(2):
                pesq_p(headA,&esc_zero_p,IATAp, IATAc);
                pesq_c(headA,&esc_zero_c,IATAp, IATAc);

                aux = 0;

                if(strncmp(flag,"C",1)==0){ordena_ch(esc_zero_p);aux = 1;}
                if(strncmp(flag,"D",1)==0){ordena_dh(esc_zero_p);aux = 1;}

            /* Encontra voos de ligação entre os hub de chegada da partida e partida da chegada */

                link2(headA,&link_od,esc_zero_p,esc_zero_c,aux);

                if(strncmp(flag+1,"D",1)==0){ordena_d(&link_od);}

                ler_esc_2(link_od);

            break ;
            default:                                     /*Definição de comando inválido                                                      */
                printf("Implementado apenas para 0, 1 ou 2 escalas. \n");
            exit(1);

        }
    }

    return 0;
}
