#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void prikaz_v(FILE **subor, char **pole_ID,char **pole_poz,char **pole_typ,char **pole_hodnota,char **pole_cas,char **pole_datum,int pocet_riadkov, int pocet_stlpcov, int p_z,int p_vym){

    char a,b;
    int p_blokov =0;
    pocet_stlpcov = 6;

    if(*subor == NULL){
        *subor = fopen("dataloger.txt","r");
        //(*pocet_v)++;
        if (*subor==NULL){
            printf("Neotvoreny subor\n");
        }
    }

        if (pole_ID != NULL) {          //vypis dynamickych poli
            if(p_z ==0){
                for(int i = 0;i < pocet_riadkov;i++){
                    printf("ID. mer. modulu: %s\n",(pole_ID)[i]);
                    printf("Pozicia modulu: %s\n",(pole_poz)[i]);
                    printf("Typ mer. veliciny: %s\n",(pole_typ)[i]);
                    printf("Hodnota: %s\n",(pole_hodnota)[i]);
                    printf("Cas merania: %s\n",(pole_cas)[i]);
                    printf("Datum merania: %s\n",(pole_datum)[i]);
                    printf("\n");
                }
            }
            if(p_z !=0){
                for(int i = 0;i < (pocet_riadkov-p_vym);i++){
                    printf("ID. mer. modulu: %s\n",(pole_ID)[i]);
                    printf("Pozicia modulu: %s\n",(pole_poz)[i]);
                    printf("Typ mer. veliciny: %s\n",(pole_typ)[i]);
                    printf("Hodnota: %s\n",(pole_hodnota)[i]);
                    printf("Cas merania: %s\n",(pole_cas)[i]);
                    printf("Datum merania: %s\n",(pole_datum)[i]);
                    printf("\n");
                }
            }


        }
        else{

            char *nazvy[] = {"ID. mer. modulu: ", "Pozicia modulu: ", "Typ mer. veliciny: ", "Hodnota: ",
                             "Cas merania: ", "Datum merania: ", ""};

            while (fscanf(*subor, "%c", &a) != EOF) {      //pocitanie blokov cez pocet vynechanych riadkov
                if (a == '\n') {
                    fscanf(*subor, "%c", &b);
                    if (a == b) {
                        p_blokov++;
                    }
                }
            }
            p_blokov++;
            fseek(*subor, 0, SEEK_SET);

            //vypisovanie zo suboru
            for (int i = 0; i < p_blokov; i++) {
                for (int j = 0; j < pocet_stlpcov + 1; j++) {

                    if (j != pocet_stlpcov + 1) {
                        printf("%s", nazvy[j]);
                    }
                    while ((a = fgetc(*subor)) != EOF) {
                        if (a == '\n') {
                            break; // ukoncenie na konci riadku
                        }
                        putchar(a);
                    }
                    printf("\n");
                }
            }
            fseek(*subor, 0, SEEK_SET);
        }

}

void prikaz_n(FILE *subor, char ***pole_ID,char ***pole_poz,char ***pole_typ,char ***pole_hodnota,char ***pole_cas,char ***pole_datum, int *pocet_riadkov,int p_z,int p_vym) {
    char a, b;  //znaky
    int p_blokov = 0;  //pocet blokov
    //fseek(subor, 0, SEEK_SET);




    if (subor == NULL) {
        printf("Neotvoreny subor\n");
    }


    //uvolnenie pamate dyn poli
    else {
        //printf("%d", p_vym);
        //printf("%d", p_z);
        if(*pole_ID != NULL){
            if(p_z == 0){
                for (int i = 0; i < *pocet_riadkov; i++) {
                    free((*pole_ID)[i]);
                    free((*pole_poz)[i]);
                    free((*pole_typ)[i]);
                    free((*pole_hodnota)[i]);
                    free((*pole_cas)[i]);
                    free((*pole_datum)[i]);
                }
                free(*pole_ID);
                free(*pole_poz);
                free(*pole_typ);
                free(*pole_hodnota);
                free(*pole_cas);
                free(*pole_datum);
            }
            else{
                for (int i = 0; i < *pocet_riadkov-p_vym; i++) {
                    free((*pole_ID)[i]);
                    free((*pole_poz)[i]);
                    free((*pole_typ)[i]);
                    free((*pole_hodnota)[i]);
                    free((*pole_cas)[i]);
                    free((*pole_datum)[i]);
                }
                free(*pole_ID);
                free(*pole_poz);
                free(*pole_typ);
                free(*pole_hodnota);
                free(*pole_cas);
                free(*pole_datum);
            }
        }



        while (fscanf(subor, "%c", &a) != EOF) {      //pocitanie blokov cez pocet vynechanych riadkov
            if (a == '\n') {
                fscanf(subor, "%c", &b);
                if (a == b) {
                    p_blokov++;
                }
            }
        }
        p_blokov++;                           //aby zapocital aj posledny volny riadok(blok)
        *pocet_riadkov = p_blokov;
        fseek(subor, 0, SEEK_SET);   //posunie sa v subore na zaciatok

       char retazec[100] = {};

       //dynamicka alokacia poli
        *pole_ID = (char**)malloc(p_blokov * sizeof(char*));
        *pole_poz = (char**)malloc(p_blokov * sizeof(char*));
        *pole_typ = (char**)malloc(p_blokov * sizeof(char*));
        *pole_hodnota = (char**)malloc(p_blokov * sizeof(char*));
        *pole_cas = (char**)malloc(p_blokov * sizeof(char*));
        *pole_datum = (char**)malloc(p_blokov * sizeof(char*));

        //vkladanie zaznamov do poli
        for (int i = 0; i < p_blokov; i++) {
            fscanf(subor, "%s", retazec);
            (*pole_ID)[i] = (char *)malloc(((strlen(retazec)) + 1) * sizeof(char));
            strcpy((*pole_ID)[i], retazec);

            fscanf(subor, "%s", retazec);
            (*pole_poz)[i] = (char *)malloc(((strlen(retazec)) + 1) * sizeof(char));
            strcpy((*pole_poz)[i], retazec);

            fscanf(subor, "%s", retazec);
            (*pole_typ)[i] = (char *)malloc(((strlen(retazec)) + 1)* sizeof(char));
            strcpy((*pole_typ)[i], retazec);

            fscanf(subor, "%s", retazec);
            (*pole_hodnota)[i] = (char *)malloc(((strlen(retazec)) + 1) * sizeof(char));
            strcpy((*pole_hodnota)[i], retazec);

            fscanf(subor, "%s", retazec);
            (*pole_cas)[i] = (char *)malloc(((strlen(retazec)) + 1)* sizeof(char));
            strcpy((*pole_cas)[i], retazec);

            fscanf(subor, "%s", retazec);
            (*pole_datum)[i] = (char *)malloc(((strlen(retazec)) + 1)* sizeof(char));
            strcpy((*pole_datum)[i], retazec);


        }

    }
    fseek(subor, 0, SEEK_SET);  //vratenie na zaciatok(kvoli opatovemu volaniu funkcie)
    //p_z = 0;
}


void prikaz_c(FILE *subor, char **pole_ID, char **pole_datum, int pocet_stlpcov, int p_z, int p_vym){

    if(pole_ID ==NULL || pole_datum == NULL){
        printf("Polia nie su vytvorene\n");
    }
    else{
        int Y = 0;  //pocet mesiacov
        printf("Zadaj Y:\n");
        scanf("%d", &Y);

        subor = fopen("ciachovanie.txt", "r");
        if (subor == NULL) {
            printf("Súbor neexistuje\n");
        }

        char **pole_ID_c = NULL;
        char **pole_datum_c = NULL;
        int p_blokov = 0;
        char a,b;
        char retazec[10] ={};

        while (fscanf(subor, "%c", &a) != EOF) {      //pocitanie blokov v subore ciachovanie.txt
            if (a == '\n') {
                fscanf(subor, "%c", &b);
                if (a == b) {
                    p_blokov++;
                }
            }
        }
        p_blokov++;                           //aby zapocital aj posledny volny riadok(blok)

        fseek(subor, 0, SEEK_SET);   //posunie sa v subore na zaciatok

        //vytvorenie dyn poli pre subor ciachovanie.txt
        pole_ID_c = (char**)malloc(p_blokov * sizeof(char*));
        pole_datum_c = (char**)malloc(p_blokov * sizeof(char*));

        for (int i = 0; i < p_blokov; i++){
            fscanf(subor, "%s", retazec);
            (pole_ID_c)[i] = (char *)malloc(((strlen(retazec)) + 1) * sizeof(char));
            strcpy((pole_ID_c)[i], retazec);

            fscanf(subor, "%s", retazec);
            (pole_datum_c)[i] = (char *)malloc(((strlen(retazec)) + 1) * sizeof(char));
            strcpy((pole_datum_c)[i], retazec);
        }

        if(p_z !=0){ //ak uz bol stlaceny prikaz z
            pocet_stlpcov = pocet_stlpcov-p_vym;
        }

        //pocitanie rozdielu v mesiacoch
        for(int i = 0; i < pocet_stlpcov;i++) {
            int p =0;
            for (int j = 0; j < p_blokov; j++) {
                if (strcmp(pole_ID_c[j], pole_ID[i]) == 0) {
                    p++;
                    if (strcmp(pole_datum_c[j], pole_datum[i]) != 0) {
                        int datum_c = atoi(pole_datum_c[j]);
                        int datum = atoi(pole_datum[i]);

                        int rok_c = datum_c / 10000;
                        int rok = datum / 10000;

                        int mesiac_c = (datum_c / 100) % 100;
                        int mesiac = (datum / 100) % 100;

                        int rozdiel_rokov = rok - rok_c;
                        int rozdiel_mesiacov = mesiac - mesiac_c;
                        int rozdiel_v_mesiacoch = rozdiel_rokov * 12 + rozdiel_mesiacov;

                        if (rozdiel_v_mesiacoch > Y) {
                            printf("ID mer. modulu [%s] ma %d mesiacov po ciachovani.\n", pole_ID[i], rozdiel_v_mesiacoch-1);
                        }
                    }
                }
            }
            if (p == 0) {
                printf("ID mer. modulu [%s] nie je ciachovany\n", pole_ID[i]);
            }
        }
        //uvolnenie pamate
        for (int i = 0; i < p_blokov; i++) {
            free(pole_ID_c[i]);
            free(pole_datum_c[i]);
        }
        free(pole_ID_c);
        free(pole_datum_c);

        fclose(subor);
    }
}

void prikaz_h(char **pole_typ, char **pole_hodnota,int pocet_stlpcov,int p_z, int p_vym){
    char *typy[]={"RD", "RM", "RO", "PI", "PE", "PA"};
    int p = 0;
    double min = atof(pole_hodnota[0]), max = atof(pole_hodnota[0]);
    if(pole_typ == NULL && pole_hodnota == NULL){
        printf("Polia nie su vytvorene\n");
    }
    else{
        printf("   Typ mer.vel.       Pocetnost          Minimum                 Maximum\n");
        if(p_z !=0) {
            pocet_stlpcov = pocet_stlpcov - p_vym;
        }
        //hladanie max a min hodnoty
        for(int i = 0; i < 6;i++){
            for(int j = 0; j<pocet_stlpcov;j++){
                if(strcmp(typy[i], pole_typ[j]) == 0){
                    p++; //pomocne pocitadlo
                    double hodnota = atof(pole_hodnota[j]);  //prekonvertuje na float
                    if(hodnota>max){
                        max = hodnota;
                    }
                    if(hodnota<min){
                        min = hodnota;
                    }
                }
            }
            if(p>0){
                printf("\t%s \t\t %d \t\t %g \t\t %g\n",typy[i],p,min,max);
                p =0;
                min = atof(pole_hodnota[0]);
                max = atof(pole_hodnota[0]);
            }

        }

    }

}

void prikaz_s(FILE *subor,char **pole_ID,char **pole_poz,char **pole_typ,char **pole_hodnota,char **pole_cas,char **pole_datum, int pocet_stlpcov) {

    if(pole_ID == NULL){
        printf("Polia nie su vytvorene\n");
        return;
    }

    //definujem pole retazcov, do ktoreho budem nacitam zadany mer.modul a typ mer. veliciny
    char **poleRetazcov = NULL;
    poleRetazcov = (char **) malloc(2 * sizeof(char *));

    char **poleHodnot = NULL;

//vkladam do pola retazcov hodnoty z klavesnice
    for (int i = 0; i < 2; i++) {
        char retazec[100];

        scanf("%s", retazec);

        poleRetazcov[i] = (char *) malloc((strlen(retazec) + 1) * sizeof(char));
        strcpy(poleRetazcov[i], retazec);
    }

    subor = fopen("vystup_S.txt", "w");
    if (subor == NULL) {
        printf("Súbor neexistuje\n");
    }

    //kontrolujem pocet zhodnych vyskytov
    int p = 0;  //pocet vypisov
    for (int i = 0; i < pocet_stlpcov; i++) {
        if ((strcmp(poleRetazcov[0], pole_ID[i]) == 0) && (strcmp(poleRetazcov[1], pole_typ[i])) == 0) {
            p++;
        }
    }


    int *pole_suradnic_vyskytov = NULL;
    pole_suradnic_vyskytov = (int *) malloc(p * sizeof(int));

    int poz = 0;  //pozicia v poli suradnic vyskytov
    for (int i = 0; i < pocet_stlpcov; i++) {
        if ((strcmp(poleRetazcov[0], pole_ID[i]) == 0) && (strcmp(poleRetazcov[1], pole_typ[i])) == 0) {
            pole_suradnic_vyskytov[poz] = i;
            poz++;
        }
    }
    /*for(int i =0; i<p;i++){
        printf("%d",pole_suradnic_vyskytov[i]);
    }*/

    char **pole_nove = NULL;
    pole_nove = (char **) malloc(p * sizeof(char));
    char retazec[13] = {};

    //kopirujem retazce datumov a casov na zistenych poziciach do noveho pola
    for (int i = 0; i < p; i++) {
        sprintf(retazec, "%s%s", pole_datum[pole_suradnic_vyskytov[i]], pole_cas[pole_suradnic_vyskytov[i]]);
        int a = strlen(pole_datum[pole_suradnic_vyskytov[i]]) + strlen(pole_cas[pole_suradnic_vyskytov[i]]);
        pole_nove[i] = (char *) malloc(a + 1 * sizeof(char));
        strcpy(pole_nove[i], retazec);
    }

    /*for (int i = 0; i < p; i++) {
        printf("%s\n", pole_nove[i]);
    }

    for (int i = 0; i < p; i++) {
        printf("%d\n", pole_suradnic_vyskytov[i]);
    }*/

    char docasny_r[15] = {};
    int docasna_sur =0;


    int nevymenene = 0;
    int true = 1;

    //zoradujem pole suradnic
    while(true ==1){
        for (int i = 0; i < p - 1; i++) {
            nevymenene = 0;
            for (int j = 0; j < p + 1; j++) {
                if (atoi(pole_nove[i]) > atoi(pole_nove[i + 1])){
                    nevymenene = 0;
                    strcpy(docasny_r,pole_nove[i]);
                    docasna_sur = pole_suradnic_vyskytov[i];

                    pole_nove[i] = pole_nove[i + 1];
                    pole_suradnic_vyskytov[i] = pole_suradnic_vyskytov[i + 1];

                    strcpy(pole_nove[i + 1],docasny_r);
                    pole_suradnic_vyskytov[i + 1] = docasna_sur;
                    break;
                }
                else{
                    nevymenene++;
                }

            }


        }
        if (nevymenene == p+1) {
            true = 0;
        }
        nevymenene = 0;
    }
    /*
    for (int i = 0; i < p - 1; i++) {
        nevymenene = 0;
        for (int j = 0; j < p +1; j++) {
            if (atoi(pole_nove[i]) > atoi(pole_nove[i + 1]))
                nevymenene = 0;
                strcpy(docasny_r,pole_nove[i]);
                docasna_sur[0] = pole_suradnic_vyskytov[i];

                pole_nove[i] = pole_nove[i + 1];
                pole_suradnic_vyskytov[i] = pole_suradnic_vyskytov[i + 1];

                strcpy(pole_nove[i + 1],docasny_r);
                pole_suradnic_vyskytov[i + 1] = docasna_sur[0];
                break;

                vymenene = 1;
            }
        else{
            vymenene = 1;

        }
        if (vymenene == 0) {
            break;

        }
    }*/
    /*for (int i = 0; i < p; i++) {
        printf("%d\n", pole_suradnic_vyskytov[i]);
    }*/

    poleHodnot = (char **) malloc(p * sizeof(char *));

//pridavam hodnoty do pola hodnot
    for(int i = 0; i<p; i++){
        poleHodnot[i] = (char *) malloc(strlen(pole_hodnota[pole_suradnic_vyskytov[i]]) * sizeof(char ));
        strcpy(poleHodnot[i], pole_hodnota[pole_suradnic_vyskytov[i]]);
    }

    for(int i = 0; i<p; i++){
        fprintf(subor,"%s%s\t%.5f\t%s\n",pole_datum[pole_suradnic_vyskytov[i]],pole_cas[pole_suradnic_vyskytov[i]], atof(pole_hodnota[pole_suradnic_vyskytov[i]]),pole_poz[pole_suradnic_vyskytov[i]]);
    }

    /*for (int i = 0; i < p; i++) {
        free((poleHodnot)[i]);
    }*/

    int zatvorenie = fclose(subor);

    if(zatvorenie !=0){
        printf("Pre dany vstup nie je vytvoreny txt subor\n");
    }
    else{
        printf("Pre dany vstup je vytvoreny txt subor\n");
    }

    /*for(int i=0; i<p; i++){
        printf("%s%s\t")
    }*/
    /*for (int i = 0; i < p; i++) {
        printf("%s\n", pole_nove[i]);
    }*/




}

void prikaz_z(char **pole_ID,char **pole_poz,char **pole_typ,char **pole_hodnota,char **pole_cas,char **pole_datum, int pocet_stlpcov,int *pocet_vym){

    if(pole_ID==NULL){
        printf("Polia nie su vytvorene\n");
    }
    else {


        char retazec[6] = {};
        printf("Nacitaj ID modulu:\n");
        scanf("%5s", retazec);
        int true = 1;
        int vyhadzovac = 0;
        int index = 0;
        int pocet_vymazanych = 0;

        //najde poziciu zaznamov na vyhodenie
        while (true == 1) {
            vyhadzovac = 0;
            for (int i = 0; i < pocet_stlpcov; i++) {
                if (strcmp(pole_ID[i],retazec) == 0) {
                    pocet_vymazanych++;
                    index = i;
                    break;
                }
                vyhadzovac++;
                if (vyhadzovac == pocet_stlpcov) {
                    true = 0;
                }
            }
/*
            free(pole_ID[index]);
            free(pole_poz[index]);
            free(pole_typ[index]);
            free(pole_hodnota[index]);
            free(pole_cas[index]);
            free(pole_datum[index]);
*/
//posunie zaznamy v poli
            for (int i = index; i < pocet_stlpcov - 1; i++) {
                pole_ID[i] = pole_ID[i + 1];
                pole_poz[i] = pole_poz[i + 1];
                pole_typ[i] = pole_typ[i + 1];
                pole_hodnota[i] = pole_hodnota[i + 1];
                pole_cas[i] = pole_cas[i + 1];
                pole_datum[i] = pole_datum[i + 1];
            }

            //reallokacia poli
            (pole_ID) = realloc(pole_ID, (pocet_stlpcov - 1) * sizeof(char *));
            (pole_poz) = realloc(pole_poz, (pocet_stlpcov - 1) * sizeof(char *));
            (pole_typ) = realloc(pole_typ, (pocet_stlpcov - 1) * sizeof(char *));
            (pole_hodnota) = realloc(pole_hodnota, (pocet_stlpcov - 1) * sizeof(char *));
            (pole_cas) = realloc(pole_cas, (pocet_stlpcov - 1) * sizeof(char *));
            (pole_datum) = realloc(pole_datum, (pocet_stlpcov - 1) * sizeof(char *));

        }
        printf("Vymazalo sa: %d zaznamov!\n", pocet_vymazanych);
        *pocet_vym = pocet_vymazanych;
    }
}

/*void prikaz_j(char **pole_ID, char **pole_typ,char **pole_hodnota, int pocet_stlpcov){
    char **poleRetazcov = NULL;
    poleRetazcov = (char **) malloc(2 * sizeof(char *));

    char **poleHodnot = NULL;

//vkladam do pola retazcov hodnoty z klavesnice
    for (int i = 0; i < 2; i++) {
        char retazec[100];

        scanf("%s", retazec);

        poleRetazcov[i] = (char *) malloc((strlen(retazec) + 1) * sizeof(char));
        strcpy(poleRetazcov[i], retazec);
    }

}*/


int main(){
    printf("Zadaj prikaz: \n");
    char prikaz;
    scanf(" %c", &prikaz);

    char **pole_ID = NULL;
    char **pole_poz = NULL;
    char **pole_typ = NULL;
    char **pole_hodnota = NULL;
    char **pole_cas = NULL;
    char **pole_datum = NULL;


    int p_blokov =0;
    int p_zaznamov =6;

    int pocet_z = 0;
    int pocet_vymazanych = 0;

    FILE *f = NULL;
    FILE *c = NULL;
    FILE *s = NULL;

    while (prikaz != '0') {
        switch (prikaz) {
            case 'v':
                prikaz_v(&f, pole_ID, pole_poz, pole_typ, pole_hodnota, pole_cas, pole_datum, p_blokov, p_zaznamov,pocet_z,pocet_vymazanych);
                break;
            case 'n':
                prikaz_n(f, &pole_ID, &pole_poz, &pole_typ, &pole_hodnota, &pole_cas, &pole_datum, &p_blokov,pocet_z,pocet_vymazanych);
                //pocet_z = 0;
                break;

            case 'c':
                prikaz_c(c,pole_ID, pole_datum,p_blokov, pocet_z,pocet_vymazanych);break;

            case 'h':
                prikaz_h(pole_typ,pole_hodnota,p_blokov,pocet_z,pocet_vymazanych);break;

            case 's':
                prikaz_s(s, pole_ID, pole_poz, pole_typ, pole_hodnota, pole_cas, pole_datum, p_blokov);break;

            case 'z':
                prikaz_z(pole_ID, pole_poz, pole_typ, pole_hodnota, pole_cas, pole_datum, p_blokov, &pocet_vymazanych);
                pocet_z++;
                break;

            //case 'j':
                //prikaz_j(pole_ID, pole_typ, pole_hodnota, p_blokov);break;


            case 'k':
                if (pole_ID != NULL) {
                    if(pocet_z ==0){
                        for (int i = 0; i < p_blokov; i++) {
                            free((pole_ID)[i]);
                            free((pole_poz)[i]);
                            free((pole_typ)[i]);
                            free((pole_hodnota)[i]);
                            free((pole_cas)[i]);
                            free((pole_datum)[i]);
                        }
                        free(pole_ID);
                        free(pole_poz);
                        free(pole_typ);
                        free(pole_hodnota);
                        free(pole_cas);
                        free(pole_datum);
                    }
                    else{
                        for (int i = 0; i < p_blokov-pocet_vymazanych; i++) {
                            free((pole_ID)[i]);
                            free((pole_poz)[i]);
                            free((pole_typ)[i]);
                            free((pole_hodnota)[i]);
                            free((pole_cas)[i]);
                            free((pole_datum)[i]);
                        }
                        free(pole_ID);
                        free(pole_poz);
                        free(pole_typ);
                        free(pole_hodnota);
                        free(pole_cas);
                        free(pole_datum);
                    }
                }

                if(f!= NULL){
                    fclose(f);
                }
                return 0;

        }
        scanf(" %c", &prikaz);
    }

}