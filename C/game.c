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
    printf("please enter waited values next time...\n");
    assert(1==0); // terrifiant
}


typedef struct{
    char* pseudo;
    char* symbol;
    int win;
    int loose;
} Player;


bool player_init(Player* p, bool is_bot, int p_num){
    if(is_bot){
        p->pseudo = "bot";
        p->symbol = 'o';
        p->win = 0;
        p->loose = 0;
        return true;
    }

    // pseudo
    printf("\nEnter your pseudo : ");
    scanf("%s", p->pseudo);

    // symbol
    if(p_num == 1){
        p->symbol = 'x';
    } else if(p_num == 2){
        p->symbol = 'o';
    }

    printf("Player %d, your symbol is ' %c ' !\n", p_num, p->symbol);

    // win / loss 
    p->win = 0;
    p->loose = 0;

    printf("player %d initiated!\n", p_num);
    return true;
}


int** init_grid(){
    printf("uuuuuuu");
}


bool check_round(int** grid){
    
}


void display_grid(){
    printf("toadtoadtoad");
}


int play_round(){
    printf("aeiouy");
    return 0;
}


void 


int main(){

    int amount = menu();

    // ============ player initiation ============

    bool is_bot = false;
    if(amount == 2) is_bot = true;

    Player player1;
    Player player2;
    player_init(&player1, is_bot, 1);
    player_init(&player2, is_bot, 2);


    if(amount == 2){
        player_init(&player2, is_bot, 2);
    }else{ 
        is_bot = true;
        player_init(&player2, is_bot, -1);
    }

    // ============ grid display ============


    // ============ true gaming (loop) ============


    // ============ end structure ============

    return 0;
}
