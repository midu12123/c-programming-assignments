#ifndef HEAD_H_INCLUDED
#define HEAD_H_INCLUDED

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>               /* Biblioteca <math.h> REQUER NOS SISTEMAS LINUX A OPÇÃO -lm NO COMANDO gcc                 */

#define max_city_name 50        /* Aeroporto com o nome com mais caractéres                                                 */
#define max_line      90        /* Max comprimento de linha no ficheiro aeroportos.txt (valor mínimo = max_city_name + 40)  */
#define max_companhia 50        /* Max comprimento de nome da companhia aerea (valor baseado em dados da QUORA)             */




/*      Estrutura ligada dinâmica para definir -aeroportos-                                         */
/*      Os parâmetros são fornecidos no ficheiro aeroportos.txt                                     */

/*
        Assumiu-se que o nome da cidade é, de facto, o nome do aeroporto para evitar redundâncias,
        como por exemplo para os vários aeroportos de Londres. Assim sendo definiu-se como
        comprimento máximo da string com o nome do aeroporto em 60: de acordo com os nomes
        registados com código ICAO ou IATA o maior nome é:
        Guarulhos  Governador André Franco Montoro International
        No entanto este valor pode ser alterado em #define max_city_name acima
*/

typedef struct Aero {
                        /* Localização em formato math.h */
        float Lat;
        float Lon;
                        /* Localização em formato aeroportos.txt */
        int Lat_g;
        int Lat_m;
        int Lat_s;
        int Lon_g;
        int Lon_m;
        int Lon_s;

        char NS;
        char WE;

        char ICAO[5];       /* formatação ICAO - 4 digitos */
        char IATA[4];       /* formatação IATA - 3 digitos */
        int tz_gmt;
        char air_name[max_city_name];
        struct Aero *next;
    }Aero;

typedef struct AeroAux {
                        /* Localização em formato math.h */
        float Lat;
        float Lon;
                        /* Localização em formato aeroportos.txt */
        int Lat_g;
        int Lat_m;
        int Lat_s;
        int Lon_g;
        int Lon_m;
        int Lon_s;

        char NS;
        char WE;

        char ICAO[5];       /* formatação ICAO - 4 digitos */
        char IATA[4];       /* formatação IATA - 3 digitos */
        int tz_gmt;
        char air_name[max_city_name];
    }AeroAux;


/*Estrutura ligada dinâmica para definir -Airlines-                                    */
/*Os parâmetros são fornecidos no ficheiro rotas.txt                                   */
typedef struct Airlines {
        char companhia[max_companhia];
        /*Contém um apontador para a estrutura dinâmica contendo rotas dessa companhia */
        struct Rotas * Rotair;
        struct Airlines *next;
    }Airlines;


/*Estrutura ligada dinâmica para definir -rotas-                                    */
/*Faz a conexão entre a companhia aerea (-Airlines-) e as suas                      */
/*rotas (-Rotas-)                                                                 */
typedef struct Rotas{
        char Voo[7];                        /* Duas letras e máximo 4 números de acordo com IATA */
        char pIATA[4];
        char cIATA[4];
        char pHora[6];
        char cHora[6];
        /*Calcula a distância da rota*/
        float dist;
        struct Rotas *next;
    }Rotas;

typedef struct Rotaux{
        char Voo[7];                        /* Duas letras e máximo 4 números de acordo com IATA */
        char pIATA[4];
        char cIATA[4];
        char pHora[6];
        char cHora[6];
    }Rotaux;

typedef struct Pesrot{                      /* Guarda resultados de pesquisa de rotas */
        struct Rotas *rot;
        struct Pesrot *next;
    }Pesrot;

typedef struct Escala{                      /* Guarda resultados de pesquisa de rotas com escala */
        struct Rotas *origem;
        struct Rotas *destino;
        struct Rotas *link;
        float dist;
        struct Escala *next;
    }Escala;

extern Aero *head ;
extern Airlines *headA ;

/* Protótipos das funções usadas para evitar erros em alguns compiladores */

    void const_aero();
    void inserir_aero(Aero **head,AeroAux *AuxVars);
    void ler_rotas(Airlines **headA,Aero *head);
    void ver_aero(Aero *head);
    void ver_voos(Airlines *headA);
    void calc_dis(Aero * head,Rotas *Newrota);
    void pesq_pc(Airlines * headA, Pesrot **esc_zero,char *IATAp, char *IATAc);
    void ler_esc_z(Pesrot *esc_zero);
    void ordena_ch(Pesrot *esc_zero);
    void ordena_dh(Pesrot *esc_zero);
    void pesq_p(Airlines * headA, Pesrot **esc_zero_p,char *IATAp,char *IATAc);
    void pesq_c(Airlines * headA, Pesrot **esc_zero_c,char *IATAp,char *IATAc);
    void link(Escala **link_od,Pesrot *esc_zero_p,Pesrot *esc_zero_c, int aux);
    void ordena_d(Escala **link_od);
    void ler_esc_l(Escala *link_od);
    void link2(Airlines *headA,Escala **link_od,Pesrot *esc_zero_p,Pesrot *esc_zero_c, int aux);

/* Fim das funções protótipo */

#endif // HEAD_H_INCLUDED
