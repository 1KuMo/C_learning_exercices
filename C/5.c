#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>

/* 
Meilleur cours de l'histoire rien à redire 
https://openclassrooms.com/fr/courses/19980-apprenez-a-programmer-en-c/16421-manipulez-des-fichiers-a-l-aide-de-fonctionsa

r : lecture 
w : ecriture (Si le fichier n'existe pas, il sera créé)
a : append (Si le fichier n'existe pas, il sera créé)
a+ : ajout en lecture / écriture à la fin (Si le fichier n'existe pas, il sera créé)
r+ : lecture et écriture 
w+ : lecture et éctiture ( avec remplacement )

fputc écrit un caractère dans le fichier (UN SEUL caractère à la fois).

fputs écrit une chaîne dans le fichier.

fprintf écrit une chaîne formatée dans le fichier.
*/

#define MAX 1000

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

    /* EXERCICE 2 
    FILE * fic = NULL;
    fic = fopen("journal.txt", "a");

    if (fic!=NULL){
        char buf[MAX];
        fgets(buf, MAX, stdin);
        while (buf[0]!= '\n'){
            fputs(buf, fic);
            fgets(buf, MAX, stdin);
        }
        printf("added notes to your notebook successfully! ( hope so )");
    }
    */

    return 0;
}
