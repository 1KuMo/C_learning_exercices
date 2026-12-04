#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>


int menu(){
    int players_amount;
    printf("=============================\n           MORPION\n=============================\n1. Joueur contre joueur\n2. Joueur contre ordinateur\n3. Quitter\nVotre choix : ");
    scanf("%d", &players_amount);
    if(players_amount > 0 && players_amount < 3){
        return players_amount;
    }
    for(int attempts = 1; attempts <= 3 ; attempts++){
        printf("Please enter a valid value.( attempts n.%d )\nVotre choix : ", attempts);
        scanf("%d", &players_amount);
            if(players_amount > 0 && players_amount < 3){
                return players_amount;
            }
    }
    printf("please enter waited values next time...");
    assert(1==0); // terrifiant
}


typedef struct{
    char pseudo[32];
    char symbol[1];
    int win;
    int loose;
} Player;


Player player_init(Player* p){
    printf("\nEnter your pseudo : ");
    scanf("%s", p->pseudo);
    
}


int main(){
    int amount = menu();

    Player player1 = player_init(&player1);

    if(amount == 2){
        Player player2 = player_init(&player2);
    }else{
        Player bot = {"bot", 'o', 0, 0};
    }

    return 0;
}
