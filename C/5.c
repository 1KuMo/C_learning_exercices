#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>

int main(){

    // /*=============== LIRE ===============*/
    // // fopen -> fclose ( malloc -> free )
    // FILE * p=NULL;
    // p = fopen("text.txt", "r");

    // if(p!=NULL){
    //     /*
    //     int i;
    //     float f;
    //     if (fscanf(p, "%d %f", &i, &f) == 2){
    //         printf("%d %f\n", i , f);
    //     }
    //     */
    //     char chaine[20];
    //     if(fgets(chaine, 20, p)!=NULL){
    //         printf("%s", chaine);
    //     }
    //     fclose(p);
    // }
    // else {
    //     printf("echec ouverture");
    //     exit(1);
    // }


    // /*=============== ECRIRE ===============*/
    // FILE * fic=NULL;
    // fic = fopen("out.txt", "w");

    // if(fic!=NULL){
    //     /*
    //     int i = 10;
    //     float fl = 3.14;
    //     if(fprintf(fic, "%d %f", i, fl) == 2 ){
    //         printf("transfert reussi");
    //     }
    //     */
    //     char chaine[10] = "bonjour";

    //     if(fputs(chaine, fic) != EOF){
    //         printf("transferts reussi");
    //     }

    //     fclose(fic);
    // }

    // else {
    //     printf("echec ouverture");
    //     exit(1);
    // }

    return 0;
}
