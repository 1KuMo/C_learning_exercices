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
    if(players_amount > 0 && players_amount <= 3){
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
    char* pseudo;
    char* symbol;
    int win;
    int loose;
} Player;


void player_init(Player* p, int is_bot, int p_num){
    // pseudo ( and symbol for bot )
    if(is_bot){
        p->pseudo = "bot";
        p->symbol = 'o';
    }

    printf("\nEnter your pseudo : ");
    scanf("%s", p->pseudo);

    // symbol
    if(p_num == 1){
        p->symbol = 'x';
    } else if(p_num == 2){
        p->symbol = 'o';
    }

    printf("Your symbol is ' %c ' ! ", p->symbol);

    // win / loss 
    p->win = 0;
    p->loose = 0;

    printf("player initiated!");
}


int main(){
    int amount = menu();
    int is_bot = false;

    Player player1;
    Player player2;
    player_init(&player1, is_bot, 1);

    if(amount == 2){
        player_init(&player2, is_bot, 2);
    }else{ 
        is_bot = true;
        player_init(&player2, is_bot, -1);
    }


    return 0;
}
