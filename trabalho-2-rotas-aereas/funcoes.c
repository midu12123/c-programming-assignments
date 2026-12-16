#include "head.h"


/* Lê o ficheiro aeroportos.txt e insere os seus dados          */
/* estrutura dinâmica através da função inserir_aero            */

void const_aero(){

    FILE *locfile;                                                /* Variáveis auxiliares para leitura do ficheiro aeroportos.txt  */
    char line[max_line];

    AeroAux* AuxVars = (AeroAux*)malloc(sizeof(AeroAux));         /* Variáveis auxiliares para popular a estrutura -Aero-          */

    int nvars = 0;                                                /* Variáveis auxiliares para controlo de erros                    */
    int ilinha=0;


    locfile = fopen("aeroportos.txt","r");                        /* Leitura e validação de aeroportos em aeroportos.txt            */


    if(locfile == NULL)
        {
            printf("Erro! Ficheiro aeroportos.txt inexistente ");
            exit(1);
        }

    while(fgets(line,sizeof(line)-1,locfile)!=NULL)
    {
/*
                Cidades com mais de uma palavra devem ter as palavras unidas por underscore em vez de espaços
*/

        nvars = sscanf(line,"%s %s %d %d %d %s %d %d %d %s %s %d",AuxVars->ICAO,AuxVars->IATA, &AuxVars->Lat_g,&AuxVars->Lat_m,&AuxVars->Lat_s,&AuxVars->NS,
                       &AuxVars->Lon_g,&AuxVars->Lon_m,&AuxVars->Lon_s,&AuxVars->WE,AuxVars->air_name,&AuxVars->tz_gmt);

        if(nvars != -1)
            {
            ilinha =ilinha+1;
            if(nvars != 12)
            {
                    printf("linha %d Erro no numero de parametros",ilinha);
                    exit(1);
            }

            AuxVars->Lat = (float)AuxVars->Lat_g + (float)AuxVars->Lat_m/60 + (float)AuxVars->Lat_s/3600 ;
            AuxVars->Lon = (float)AuxVars->Lon_g + (float)AuxVars->Lon_m/60 + (float)AuxVars->Lon_s/3600 ;
            if(AuxVars->NS == 'S'){AuxVars->Lat = -AuxVars->Lat;}
            if(AuxVars->WE == 'E'){AuxVars->Lon = -AuxVars->Lon;}

            /* Validação da localização geográfica dos aeroportos*/
            if(AuxVars->Lat < -90.0 || AuxVars->Lat > 90.0)
            {
                    printf("linha %d Erro latitude fora dos limites",ilinha);
                    exit(1);
            }
            if(AuxVars->Lon < -180.0 || AuxVars->Lon > 180.0)
            {
                    printf("linha %d Erro longitude fora dos limites",ilinha);
                    exit(1);
            }

        /* Cidade validada. Inserir o aeroporto na estrutura -Aero-*/
                    inserir_aero(&head,AuxVars);

            }
    }
        fclose(locfile);
}

/*          Insere um aeroporto na estrutura                             */
/*          ligada -Aero-                                                */

void inserir_aero(Aero **head,AeroAux *AuxVars)
{
        Aero * Newhead = (Aero*)malloc(sizeof(Aero));
        Newhead->Lat = AuxVars->Lat;
        Newhead->Lon = AuxVars->Lon;
        Newhead->Lat_g = AuxVars->Lat_g;
        Newhead->Lat_m = AuxVars->Lat_m;
        Newhead->Lat_s = AuxVars->Lat_s;
        Newhead->Lon_g = AuxVars->Lon_g;
        Newhead->Lon_m = AuxVars->Lon_m;
        Newhead->Lon_s = AuxVars->Lon_s;
        Newhead->tz_gmt = AuxVars->tz_gmt;
        Newhead->NS = AuxVars->NS;
        Newhead->WE = AuxVars->WE;

        strcpy(Newhead->air_name,AuxVars->air_name) ;
        strcpy(Newhead->IATA,AuxVars->IATA) ;
        strcpy(Newhead->ICAO,AuxVars->ICAO) ;

        Newhead->next = *head ;
        *head = Newhead ;

        if (Newhead==NULL) exit(1);

}


/* Cria a estrutura ligada dinâmica -Airlines- e a sub estrutura -Rotas-      */
/* a partir do ficheiro rotas.txt                                             */

void ler_rotas(Airlines **headA,Aero *head){

    FILE *rotfile;

    int nvars = 0;
    Airlines *Newhead = NULL ;
    Rotas *Newaux = NULL ;

    Rotaux* rotvars = (Rotaux*)malloc(sizeof(Rotaux));         /* Variáveis auxiliares para popular a estrutura -Aero-          */

    char line[max_companhia+10];

    rotfile = fopen("rotas.txt","r");                                         /* Testa a existência do ficheiro rotas.txt                      */

    if(rotfile == NULL){
            printf("Erro! Ficheiro rotas.txt inexistente ");
            exit(1);
        }
    while(fgets(line,sizeof(line)-1,rotfile)!=NULL){                          /* Leitura das companhias e suas rotas                           */

        if(strncmp(line,"AIRLINE:",8)==0){                                    /* Nova companhia aerea                                          */

            Newaux = NULL ;

            Airlines * Newhead = (Airlines*)malloc(sizeof(Airlines));
            strcpy(line+8,Newhead->companhia) ;
            Newhead->Rotair = NULL ;
            Newhead->next = *headA ;
            *headA = Newhead ;
            if (Newhead==NULL) exit(1);

        }else{
            Newhead = *headA ;
            nvars = sscanf(line,"%s %s %s %s %s",rotvars->Voo,rotvars->pIATA,rotvars->pHora,rotvars->cIATA,rotvars->cHora);  /* Lê rotas da companhia até linha em branco  */
            if(nvars == 5){                                                                                                  /* nvars = -1 representa linha em branco      */
                    /* Insere rota na companhia aerea     */
                Rotas * Newrota = (Rotas*)malloc(sizeof(Rotas));
                strcpy(Newrota->Voo,rotvars->Voo) ;
                strcpy(Newrota->pIATA,rotvars->pIATA) ;
                strcpy(Newrota->pHora,rotvars->pHora) ;
                strcpy(Newrota->cIATA,rotvars->cIATA) ;
                strcpy(Newrota->cHora,rotvars->cHora) ;

                calc_dis(head , Newrota) ;

                Newhead->Rotair = Newrota ;
                Newhead->Rotair->next = Newaux ;
                Newaux = Newrota ;

            }

        }
    }
            fclose(rotfile);
   }


   /* Cria a partir da estrutura ligada -Aero-, a lista de aeroportos             */
void ver_aero(Aero *head)
{
    Aero * listar = head;
    /* Escrita dos dados dos aeroportos              */

    while (listar != NULL) {
        printf("%s %s %d %d %d %.1s %d %d %d %.1s %s %d \n\n", listar->ICAO,listar->IATA,listar->Lat_g,listar->Lat_m,listar->Lat_s,&listar->NS,
               listar->Lon_g,listar->Lon_m,listar->Lon_s,&listar->WE,listar->air_name,listar->tz_gmt);
        listar = listar->next;
    }
}


   /* Cria a partir da estrutura ligada -Aero-, a lista de aeroportos             */
void ver_voos(Airlines *headA)
{
    Airlines * listar = headA;
    Rotas * rotaux = NULL ;

    /* Escrita dos dados dos aeroportos              */

    while (listar != NULL) {
            rotaux = listar->Rotair ;
        while (rotaux != NULL) {
            printf("%s %s %s %s %s DISTANCIA = %.1f \n\n", rotaux->Voo,rotaux->pIATA,rotaux->pHora,rotaux->cIATA,rotaux->cHora,rotaux->dist);
            rotaux = rotaux->next;
        }
        listar = listar->next ;
    }
}



/*Calcula a distância de cada rota           */
void calc_dis(Aero * head,Rotas *Newrota){

    /*Inicialização de variáveis auxiliares                      */
    float dist = 0 ;
    float alati = 0 ;
    float alatf = 0 ;
    float aloni = 0 ;
    float alonf = 0 ;
    float pi = 3.1415926/180.0 ;
    float Rvoo = 6381.0 ;
    int flag = 0 ;

    float Xi,Yi,Zi,modi;
    float Xf,Yf,Zf,modf;
    float inner;
    float arco;

    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Aero * listar = head;
    Rotas * lisrot = Newrota;

    while (listar != NULL && flag < 2) {
        if(strcmp(listar->IATA,lisrot->pIATA)==0){
            alati = listar->Lat ;
            aloni = listar->Lon ;
            flag = flag + 1 ;
        }
        if(strcmp(listar->IATA,lisrot->cIATA)==0){
            alatf = listar->Lat ;
            alonf = listar->Lon ;
            flag = flag + 1 ;
        }
        if (listar->next != NULL){listar = listar->next ;}
        else{listar->next = NULL;}
    }
        /*Cálculo da distância       */

        Xi = Rvoo * cos(alati*pi) * cos(aloni*pi);
        Yi = Rvoo * cos(alati*pi) * sin(aloni*pi);
        Zi = Rvoo * sin(alati*pi);

        Xf = Rvoo * cos(alatf*pi) * cos(alonf*pi);
        Yf = Rvoo * cos(alatf*pi) * sin(alonf*pi);
        Zf = Rvoo * sin(alatf*pi);

        inner = Xi * Xf + Yi * Yf + Zi * Zf ;
        modi = sqrt(Xi*Xi + Yi*Yi + Zi*Zi) ;
        modf = sqrt(Xf*Xf + Yf*Yf + Zf*Zf) ;
        arco = acos(inner/(modi * modf)) ;
        dist = Rvoo * arco ;

    lisrot->dist = dist ;
}


/*Pesquisa rota           */
void pesq_pc(Airlines * headA, Pesrot **esc_zero,char *IATAp, char *IATAc){


    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Airlines * listar = headA;
    Rotas * rotaux = NULL ;


    while (listar != NULL) {
        rotaux = listar->Rotair ;

        while (rotaux != NULL) {
            if(strcmp(rotaux->pIATA,IATAp)==0 && strcmp(rotaux->cIATA,IATAc)==0){
                Pesrot * Newrot = (Pesrot*)malloc(sizeof(Pesrot));
                Newrot->rot = rotaux ;
                Newrot->next = *esc_zero ;
                *esc_zero = Newrot;
            }
        rotaux = rotaux->next;
        }
    listar = listar->next ;
    }
}


/*imprime resultados de pesquisa           */
void ler_esc_z(Pesrot *esc_zero){


    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Pesrot * listar = esc_zero;


    while (listar != NULL) {
        printf("%s %s %s %s %s DISTANCIA = %.1f \n", listar->rot->Voo,listar->rot->pIATA,listar->rot->pHora,listar->rot->cIATA,
        listar->rot->cHora,listar->rot->dist);
        listar = listar->next ;
    }
}


/*ordena pesquisa por ordem crescente de horário           */
void ordena_ch(Pesrot *esc_zero){

    int trocas = 1 ;

    Rotas *tmpRot = NULL ;

    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Pesrot * listar = esc_zero;

    while(trocas == 1){

        trocas = 0 ;
        listar = esc_zero;

        while (listar->next != NULL) {
            if( strcmp(listar->next->rot->pHora,listar->rot->pHora)>0){
                trocas = 1 ;

                tmpRot = listar->next->rot ;
                listar->next->rot = listar->rot ;
                listar->rot = tmpRot ;
            }

            listar = listar->next ;
       }
    }
}


/*ordena pesquisa por ordem decrescente de horário           */
void ordena_dh(Pesrot *esc_zero){

    int trocas = 1 ;

    Rotas *tmpRot = NULL ;

    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Pesrot * listar = esc_zero;

    while(trocas == 1){

        trocas = 0 ;
        listar = esc_zero;

        while (listar->next != NULL) {
            if( strcmp(listar->next->rot->pHora,listar->rot->pHora)<0){
                trocas = 1 ;

                tmpRot = listar->next->rot ;
                listar->next->rot = listar->rot ;
                listar->rot = tmpRot ;
            }

            listar = listar->next ;
       }
    }
}

/*Pesquisa rota por IATA partida          */
void pesq_p(Airlines * headA, Pesrot **esc_zero_p,char *IATAp,char *IATAc){


    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Airlines * listar = headA;
    Rotas * rotaux = NULL ;

    while (listar != NULL) {
        rotaux = listar->Rotair ;

        while (rotaux != NULL) {
            if(strcmp(rotaux->pIATA,IATAp)==0 && strcmp(rotaux->cIATA,IATAc)!=0){
                Pesrot * Newrot = (Pesrot*)malloc(sizeof(Pesrot));
                Newrot->rot = rotaux ;
                Newrot->next = *esc_zero_p ;
                *esc_zero_p = Newrot;
            }
        rotaux = rotaux->next;
        }
    listar = listar->next ;
    }
}

/*Pesquisa rota por IATA chegada          */
void pesq_c(Airlines * headA, Pesrot **esc_zero_c,char *IATAp,char *IATAc){


    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Airlines * listar = headA;
    Rotas * rotaux = NULL ;

    while (listar != NULL) {
        rotaux = listar->Rotair ;

        while (rotaux != NULL) {
            if(strcmp(rotaux->cIATA,IATAc)==0 && strcmp(rotaux->pIATA,IATAp)!=0){
                Pesrot * Newrot = (Pesrot*)malloc(sizeof(Pesrot));
                Newrot->rot = rotaux ;
                Newrot->next = *esc_zero_c ;
                *esc_zero_c = Newrot;
            }
        rotaux = rotaux->next;
        }
    listar = listar->next ;
    }
}

/*pesquisa voos de ligação           */
void link(Escala **link_od,Pesrot *esc_zero_p,Pesrot *esc_zero_c, int aux){

    float dist ;

    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Pesrot * listar_p = esc_zero_p;
    Pesrot * listar_c = esc_zero_c;


    while (listar_p != NULL) {

        listar_c = esc_zero_c;

        while (listar_c != NULL) {
            if(strcmp(listar_p->rot->cIATA,listar_c->rot->pIATA) == 0 ){
                if(aux==0 || strcmp(listar_p->rot->cHora,listar_c->rot->pHora) < 0){
                    dist = listar_p->rot->dist + listar_c->rot->dist ;

                    Escala * Newesc = (Escala*)malloc(sizeof(Escala));
                    Newesc->origem = listar_p->rot ;
                    Newesc->destino = listar_c->rot ;
                    Newesc->link = NULL ;
                    Newesc->dist = dist ;
                    Newesc->next = *link_od ;
                    *link_od = Newesc;

                }
            }
            listar_c = listar_c->next ;
        }
        listar_p = listar_p->next ;
    }
}

/*ordena pesquisa por ordem crescente de distância           */
void ordena_d(Escala **link_od){

    int trocas = 1 ;
    int first = 1 ;

    Escala * tmpesc = NULL ;
    Escala * tmpesc2 = NULL ;
    Escala * tmpesc3 = NULL ;

    Escala * listar = *link_od;

    while(trocas == 1){

        trocas = 0 ;
        listar = *link_od;
        first = 1 ;

        while (listar->next != NULL) {
            if( listar->next->dist < listar->dist){

                trocas = 1 ;

                tmpesc = listar->next->next ;
                tmpesc2 = listar->next ;
                listar->next = tmpesc ;
                tmpesc = listar ;
                listar = tmpesc2 ;
                listar->next = tmpesc ;

                if(first==1){*link_od = listar;}
                else{tmpesc3->next = listar;}
            }
            tmpesc3 = listar ;
            first = 0 ;
            listar = listar->next ;
       }
    }
}


void ler_esc_l(Escala *link_od){


    Escala * listar = link_od;


    while (listar != NULL) {
            printf("%s %s %s %s %s DISTANCIA = %.1f \n", listar->origem->Voo,listar->origem->pIATA,listar->origem->pHora,listar->origem->cIATA,
                    listar->origem->cHora,listar->origem->dist);
            printf("%s %s %s %s %s DISTANCIA = %.1f \n", listar->destino->Voo,listar->destino->pIATA,listar->destino->pHora,listar->destino->cIATA,
                    listar->destino->cHora,listar->destino->dist);
            printf("Distancia total = %.1f \n\n",listar->dist);

            listar = listar->next ;
       }

}



/*pesquisa voos de ligação           */
void link2(Airlines *headA,Escala **link_od,Pesrot *esc_zero_p,Pesrot *esc_zero_c, int aux){

    Airlines * listar = headA;
    Rotas * rotaux = NULL ;

    float dist ;

    /* apontadores para as estruturas -Airlines- e -Rotas-         */
    Pesrot * listar_p = esc_zero_p;
    Pesrot * listar_c = esc_zero_c;


    while (listar_p != NULL) {

        listar_c = esc_zero_c;

        while (listar_c != NULL) {

            listar = headA;
            rotaux = NULL ;

            while (listar != NULL) {
                rotaux = listar->Rotair ;
                while (rotaux != NULL) {
                if(strcmp(listar_p->rot->cIATA,rotaux->pIATA) == 0 && strcmp(listar_c->rot->pIATA,rotaux->cIATA) == 0 ){
                    if(aux==0 || (strcmp(listar_p->rot->cHora,rotaux->pHora) < 0 && strcmp(listar_c->rot->pHora,rotaux->cHora) > 0 )){
                    dist = listar_p->rot->dist + listar_c->rot->dist + rotaux->dist;
                    Escala * Newesc = (Escala*)malloc(sizeof(Escala));
                    Newesc->origem = listar_p->rot ;
                    Newesc->destino = listar_c->rot ;
                    Newesc->link = rotaux ;
                    Newesc->dist = dist ;
                    Newesc->next = *link_od ;
                    *link_od = Newesc;
                    }
                }
                rotaux = rotaux->next;
                }
            listar = listar->next ;
            }
        listar_c = listar_c->next ;
        }
    listar_p = listar_p->next ;

    }
}


void ler_esc_2(Escala *link_od){


    Escala * listar = link_od;


    while (listar != NULL) {
            printf("%s %s %s %s %s DISTANCIA = %.1f \n", listar->origem->Voo,listar->origem->pIATA,listar->origem->pHora,listar->origem->cIATA,
                    listar->origem->cHora,listar->origem->dist);
            printf("%s %s %s %s %s DISTANCIA = %.1f \n", listar->link->Voo,listar->link->pIATA,listar->link->pHora,listar->link->cIATA,
                    listar->link->cHora,listar->link->dist);
            printf("%s %s %s %s %s DISTANCIA = %.1f \n", listar->destino->Voo,listar->destino->pIATA,listar->destino->pHora,listar->destino->cIATA,
                    listar->destino->cHora,listar->destino->dist);
            printf("Distancia total = %.1f \n\n",listar->dist);

            listar = listar->next ;
       }

}

