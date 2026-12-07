#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>
#include <time.h>


int menu(){
    int players_amount;
    printf("=============================\n           MORPION\n=============================\n1. Joueur contre ordinateur\n2. Joueur contre joueur\n3. Quitter\nVotre choix : ");
    scanf("%d", &players_amount);
    if(players_amount > 0 && players_amount <= 3){ 
        return players_amount;
    }
    for(int attempts = 1; attempts <= 3 ; attempts++){
        printf("Please enter a valid value.( attempts n.%d )\nVotre choix : ", attempts);
        scanf("%d", &players_amount);
            if(players_amount > 0 && players_amount <= 3){
                return players_amount;
            }
    }
    printf("please enter waited values next time...\n");
    assert(1==0); // terrifiant
}


typedef struct{
    char pseudo[32];
    char symbol;
    int win;
    int loose;
} Player;


bool player_init(Player* p, bool is_bot, int p_num){
    if(is_bot){
        strcpy(p->pseudo, "Bot");
        p->symbol = 'o';
        p->win = 0;
        p->loose = 0;
        return true;
    }

    // pseudo
    printf("\nEnter your pseudo : ");
    scanf("%31s", p->pseudo);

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


void init_grid(char grid[3][3]){
    for(int l = 0; l < 3; l++){
        for(int col = 0; col < 3; col++){
            grid[l][col] = ' ';
        }
    }
}


bool check_round(Player* player, char grid[3][3]){
    // lignes et col
    char l;
    char c;
    char c2;
    bool l_good = true;
    bool c_good = true;

    for(int i = 0; i < 3; i++){
        l = grid[i][0];
        l_good = true;
        c_good = true;
        c = grid[0][i];

        for(int j = 0; j<3; j++){
            c2 = grid[j][i];

            if(c2 != c){
                c_good = false;
            }
            // on peut ne vérifier uniquement le dernier car pour != ' ' car il est censé etre comme les autres 
            // donc si le dernier est espace et que toutes les autres conditions sont remplies alors on refuse 
            else if(c2 == c && c_good && c2 != ' ' && j==2){
                printf("\nVictoire des %c !", c);
                // le dernier a avoir joué c'est celui qui gagne ( j'espère )
                printf("\nLe joueur %s a gagné", player->pseudo); 
                return true;
            }

            if(grid[i][j] != l){
                l_good = false;
            }
            else if(grid[i][j] == l && l_good && grid[i][j] != ' ' && j==2){
                printf("\nVictoire des %c !", l);
                printf("\nLe joueur %s a gagné", player->pseudo);
                return true;
            }
        }
    }


    // diagonales 
    int right_list[3];
    char right;
    char left;
    bool left_good = true;
    left = grid[0][0];

    for(int j = 0; j < 3; j++){
        // diag gauche
        if(left != grid[j][j]){
            left_good = false;
        }
        else if(left_good && left == grid[j][j] && j == 2 && grid[j][j] != ' '){
            printf("\nVictoire des %c !", left);
            printf("\nLe joueur %s a gagné", player->pseudo);
            return true;
        }

        // diag droite
        right = grid[j][2 - j];
        right_list[j] = right;
    }

    if(right_list[0] == right_list[1] && right_list[1] == right_list[2] && right != ' '){
        printf("\nVictoire des %c !", right);
        printf("\nLe joueur %s a gagné", player->pseudo);
        return true;
    }

    

    // match nul 
    bool nul = true ;
    for(int i = 0; i < 3; i++){
        for(int j = 0; j<3; j++){
            if(grid[i][j] == ' '){
                nul = false ;
                break;
            }
        }
        if(!nul){
            break;
        }
    }
    if(nul){
        printf("Match nul!");
        return true;
    }

    return false;
}


void display_grid(char grid[3][3]){
    printf("\n    1   2   3\n");
    for (int l = 0; l < 3; l++){
        printf("  +---+---+---+\n");
        printf("%d | %c | %c | %c |\n", l + 1, grid[l][0], grid[l][1], grid[l][2]);
    }
    printf("  +---+---+---+\n\n");
}


void play_round(Player* player, char grid[3][3]){
    int s1;
    int s2;
    bool played = false; 

    while(!played){
        printf("Au tour de %s\nYour symbol is %c\nPosition X Y (1 a 3) > ", player->pseudo, player->symbol);
        scanf("%d %d", &s1, &s2);

        if((s1 > 0 && s1 <= 3) && (s2 > 0 && s2 <= 3)){
            if(grid[s1-1][s2-1] == ' '){
                grid[s1-1][s2-1] = player->symbol;
                played = true;
            }
            else {
                printf("Case déjà occupée, choisissez une case libre.");
            }
        }
        else {
            printf("Invalid position : enter 2 numbers between 1 to 3.");
        }
    }
}


int play_bot(){
    srand((unsigned int)time(NULL));
    int tirage = rand() % 2 + 1;
    

    return 1;
}

int main(){

    int amount = menu();
    if(amount == 3) return 0;

    // ============ player initiation ============

    bool is_bot = false;

    Player player1;
    Player player2;
    player_init(&player1, is_bot, 1);

    if(amount == 1){
        is_bot = true;
        player_init(&player2, is_bot, -1);
    }else{ 
        player_init(&player2, is_bot, 2);
    }

    // ============ grid display ( 1st round ) ============ 

    char grid[3][3];
    init_grid(grid);
    display_grid(grid);

    // ============ true gaming (loop) ============

    srand((unsigned int)time(NULL)); // time(NULL) returns the timestamp
    int tirage = rand() % 2 + 1;

    Player *pt_active;

    if(tirage == 1){
        pt_active = &player1;
    }else{
        pt_active = &player2;
    }

    bool verif = false;
    while(!verif){
        play_round(pt_active, grid);
        display_grid(grid);
        verif = check_round(pt_active, grid); // j'aurais pu gérer l'affichage avec des magics numbers mais on va éviter..
        if(pt_active == &player1){
            pt_active = &player2;
        }else{
            pt_active = &player1;
        }
    }    

    // ============ end structure ============

    return 0;
}
