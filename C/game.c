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
        printf("Please enter a valid value.( attempts n.%d )\nYour choice : ", attempts);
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
    bool first;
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


int check_round(Player* player, char grid[3][3]){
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
                return 1;
            }

            if(grid[i][j] != l){
                l_good = false;
            }
            else if(grid[i][j] == l && l_good && grid[i][j] != ' ' && j==2){
                return 1;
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
            return 1;
        }

        // diag droite
        right = grid[j][2 - j];
        right_list[j] = right;
    }

    if(right_list[0] == right_list[1] && right_list[1] == right_list[2] && right != ' '){
        return 1;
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
        return 2;
    }

    return 0;
}


void display_grid(char grid[3][3]){
    printf("\n     X=1 X=2 X=3\n");
    for (int l = 0; l < 3; l++){
        printf("    +---+---+---+\n");
        printf("Y=%d | %c | %c | %c |\n", l + 1, grid[l][0], grid[l][1], grid[l][2]);
    }
    printf("    +---+---+---+\n\n");
}


void play_round(Player* player, char grid[3][3]){
    int s1;
    int s2;
    bool played = false; 
    char input[100];
    char extra;

    while(!played){
        printf("It's %s turn!\nYour symbol is %c\nPosition X Y (1 a 3) > ", player->pseudo, player->symbol);
        // ============================= 
        // https://www.w3schools.com/c/ref_stdio_sscanf.php
        // https://www.geeksforgeeks.org/c/fgets-function-in-c/
        // ============================= 

        if(fgets(input, sizeof(input), stdin) == NULL){
            return;
        }

        
        if(sscanf(input, "%d %d %c", &s1, &s2, &extra) != 2){
            printf("Invalid input! Please enter two digits.\n");
            continue;
        }

        if((s1 > 0 && s1 <= 3) && (s2 > 0 && s2 <= 3)){
            if(grid[s2-1][s1-1] == ' '){
                grid[s2-1][s1-1] = player->symbol;
                played = true;
            }
            else {
                printf("Cell already filled, choose a free cell.");
            }
        }
        else {
            printf("Invalid position : enter 2 numbers between 1 to 3.");
        }
    }
}

// v1 
void play_bot(Player* bot, char grid[3][3]){
    int X = rand() % 3;
    int Y = rand() % 3;
    while(grid[Y][X] != ' '){
        X = rand() % 3;
        Y = rand() % 3;
    }
    grid[Y][X] = bot->symbol;    
}

// v2 
int play_botv2(Player* bot, char grid[3][3]){
    /*
    On va utiliser la fonction checkround pour implémenter l'exemple ( à ma manière ): 
    https://bjc.berkeley.edu/bjc-r/cur/programming/5-algorithms/6-tic-tac-toe/4-making-computer-player-strategic.html
    
1. On liste toutes les cases vides 
2. on regarde pour chacune des cases vides, si, une par une remplie ( en vidant à chaque fois celle d'avant ),
       on trouve un coup gagnant pour le bot.
3. Si on ne trouve aucun coup gagnant, on fait le même procédé pour l'adversaire. 
       Si on trouve un coup gagnant : on le joue.
4. Si on a rien, on joue un coin ou le milieu, si aucun n'est disponible, un coté quelconque ( optimisable à mort )
    */

    char bot_symbol = bot->symbol;
    char opponent_symbol = (bot_symbol == 'x') ? 'o' : 'x'; // wtf 

    // hurting
    int emptyX[10];
    int emptyY[10];
    int k = 0;
    for(int i = 0; i < 3 ; i++ ){
        for(int j = 0; j < 3; j++){
            if(grid[i][j] == ' '){
                emptyX[k] = i;
                emptyY[k] = j;
                k++;
            }
        }
    }

    // checks the bot possible win
    for(int i = 0; i < k ; i++){
        grid[emptyX[i]][emptyY[i]] = bot_symbol;
        int test = check_round(bot, grid);
        if(test == 1){
            return 1;
        }
        if(test == 2){
            return 2;
        }
        grid[emptyX[i]][emptyY[i]] = ' ';
    }

    // checks the player possible win
    for(int i = 0; i < k ; i++){
        grid[emptyX[i]][emptyY[i]] = opponent_symbol;
        int test = check_round(bot, grid);
        if(test == 1){
            grid[emptyX[i]][emptyY[i]] = bot_symbol;
            return 0; 
        }
        grid[emptyX[i]][emptyY[i]] = ' ';
    }

    // corners and middle
    int cornersX[] = {1, 0, 0, 2, 2};
    int cornersY[] = {1, 0, 2, 0, 2};
    for(int k = 0; k < 5; k++){
        if(grid[cornersX[k]][cornersY[k]] == ' '){
            // on prend le premier qui passe
            grid[cornersX[k]][cornersY[k]] = bot_symbol;
            return 0;
        }
    }

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3 ; j++){
            if(grid[i][j] == ' '){
                // same
                grid[i][j] = bot_symbol;
                return 0;
            }
        }
    }

}



/*

BOT V3

return 1 -> party ended
*/

int play_botv3(Player* bot, char grid[3][3], bool noWay){
    char bot_sym = bot->symbol;
    char opp_sym = (bot_sym == 'x') ? 'o' : 'x';

    if(bot->first){
        play_bot(bot, grid);
        bot->first = false;
        return 0;
    }

    // analyse grid
    int bot_r = -1;
    int bot_c = -1;
    int opp_r = -1;
    int opp_c = -1;

    for(int i = 0; i < 3; i++){
        for(int j = 0; j < 3; j++){
            if(grid[i][j] == ' '){
                // coup gagnant du bot
                grid[i][j] = bot_sym;
                if(check_round(bot, grid) == 1){
                    bot_r = i;
                    bot_c = j;
                }
                grid[i][j] = ' ';

                // test menace adverse (si l'adversaire a 2 alignes)
                grid[i][j] = opp_sym;
                if(check_round(bot, grid) == 1){
                    opp_r = i;
                    opp_c = j;
                }
                grid[i][j] = ' ';
            }
        }
    }

    if(noWay){
        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                if(grid[i][j] == opp_sym){
                    grid[i][j] = ' ';
                    if(check_round(bot, grid)){
                        grid[i][j] = opp_sym;
                        continue;
                    }
                    printf("\nThat move was not included in the free plan\n");
                    //waiting time
                    display_grid(grid);
                    grid[bot_r][bot_c] = bot_sym;
                    //waiting time
                    display_grid(grid);
                    printf("\nWay better");
                    return 1;
                } 
            }
        }
    }

    // cheat
    int tirage = rand() % 2;

    if(bot_r != -1){
        /*
        0 : we place for one deliberaly in a non-win position, then place the real one to win
        1 : just win

        in case we can't place 2 symbols in a row ( one cell empty only ), it goes to 1. 
        */ 
        if(!tirage){
            for(int i=0; i<3 ; i++){
                for(int j=0; j<3 ; j++){
                    if(grid[i][j] == ' ')
                        grid[i][j] = bot_sym;
                        if(check_round(bot, grid)){
                            grid[i][j] = ' ';
                            continue;
                        }
                        else{
                            display_grid(grid);
                            // sleep timer ( oops ) 
                            printf("\nActually, one more thing..");
                            grid[bot_r][bot_c] = bot_sym;
                            display_grid(grid);
                            printf("\nNow we're good.");
                            return 1;
                        }
                }
            }
        }
        grid[bot_r][bot_c] = bot_sym;
        return 1;
    }

    else if(opp_r != -1){
        /*
        0 : we erase one opp symb and place ours randomly
        1 : we place one symb, then bait to place another one in order to win, with fake hud for player's turn ( big bait )
            
        0 with winnable bot condition : we let him play, then erases his move to play ours in order to win 
        */ 
        if(tirage==0){
            // erase + place randomly
            for(int i = 0; i < 3; i++){
                for(int j = 0; j < 3; j++){
                    grid[i][j] = bot_sym;
                    if(check_round(bot, grid)){ // no draw here #ff
                        grid[i][j] = ' ';
                        continue;
                    }
                    grid[i][j] = ' ';
                    play_bot(bot, grid);
                    return 0;
                }
            }
        }

        char input[100];
        if(scanf("%s", &input) != NULL){
            return;
        }

    }
    else{
        /*
        0 : we erase and place randomly
        1 : we place one randomly, then 1/3 chances to place another one (and win?) ; D 
            -> 1/6 chances to place 1 with v2 , then another one in order to win
        */
        if(tirage == 0){
            for(int i = 0; i < 3; i++){
                for(int j = 0; j < 3; j++){
                    if(grid[i][j] == opp_sym){
                        grid[i][j] = ' ';
                    }
                }
            }
            play_bot(bot, grid);
            return 0;
        }
        
        int miracle = rand() % 6; 
        if(!miracle){
            (void)play_botv2(bot, grid);
            //waiting time
            (void)play_botv2(bot, grid);
            return 0;
        }

        play_bot(bot, grid);
        int tirage = rand() % 3; 
        if(tirage == 2){
            //waiting time
            play_bot(bot, grid);
        }
        
    }

}


void playMatch(char grid[3][3], Player* pt_active, Player* p1, Player* p2, bool is_bot, int bot_level){
    // playMatch ne fait qu'une manche, le reste de la boucle se fait dans le main
    
    int verif = 0;
    while(verif == 0){
        if(pt_active == p2 && is_bot){
            if(bot_level == 1){
                play_bot(p2, grid);
                verif = check_round(pt_active, grid);
            }
            else if(bot_level == 2) verif = play_botv2(p2, grid);
            
            if(bot_level == 3) verif = play_botv3(p2, grid, false);
            else display_grid(grid);
            

        }
        else {
            display_grid(grid);
            play_round(pt_active, grid);
            verif = check_round(pt_active, grid);
        }
        
        // on va utiliser les magics numbers!!
        // 0 -> on continue ; 1 -> victoire du dernier joueur qui a joué ; 2 -> match nul 
        if(verif == 0){
            if(pt_active == p1){
                pt_active = p2;
            }else{
                pt_active = p1;
            }
        } 
    }   
    if(verif == 1){
        if(bot_level == 3 && pt_active == p1){
            // nice try buddy 
            assert(play_botv3(p2, grid, true)); // no way player wins
        }
        // le dernier a avoir joué c'est celui qui gagne ( j'espère )
        display_grid(grid);
        printf("\n%c won ! ggez", pt_active->symbol);
        printf("\nPlayer %s won\n", pt_active->pseudo);
        if(pt_active == p1){
            p1->win += 1 ;
            p2->loose += 1 ;
        }else{
            p2->win += 1 ;
            p1->loose += 1 ;
        }
    }
    else if(verif == 2){
        display_grid(grid);
        printf("\nDraw !\n");
    }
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
    
    int bot_level = 2;

    if(is_bot){
        printf("bot level (1 = random, 2 = impossible, 3 = ?) : ");
        scanf("%d", &bot_level);
        if(bot_level == 3 && rand() % 6 == 2){
            player2.win++;
            printf("\nThe bot won the first duel (bot score = 1).\n You really tought you had a chance against it?\n");
        }

    }
  
    // from the name scan 
    int c = getchar();
    while(c != '\n' && c != EOF){
        c = getchar();
    }

    // ============ grid init ( 1st round ) ============ 

    char grid[3][3];
    init_grid(grid);

    // ============ true gaming (loop) ============

    srand((unsigned int)time(NULL)); // time(NULL) returns the timestamp
    int tirage = rand() % 2 + 1;

    Player *pt_active;

    if(tirage == 1){
        pt_active = &player1;
    }else{
        pt_active = &player2;
    }
    

    playMatch(grid, pt_active, &player1, &player2, is_bot, bot_level);
    bool reparty = true;

    while(reparty){
        printf("re-match? (Y/n) > ");

        // on vide le buffer d'input : ' ' ; '\n' ; EOF 
        while(c != '\n' && c != EOF){
            c = getchar();
        }

        c = getchar();
        if(c == 'n' || c == 'N'){
            reparty = false;
            continue;
        }else if(c == '\n' || c == 'Y' || c == 'y'){
            printf("\nNew game!\n");
        }

        tirage = rand() % 2 + 1;

        if(tirage == 1){
            pt_active = &player1;
        }else{
            pt_active = &player2;
        }
        
        init_grid(grid);
        playMatch(grid, pt_active, &player1, &player2, is_bot, bot_level);
    }

    // ============ end structure ============

    printf("Thanks for playing the game!\n");
    printf("Final scores : \n%s ( %c ) -> %d victory, %d loose.\n", player1.pseudo, player1.symbol, player1.win, player1.loose);
    printf("%s ( %c ) -> %d victory, %d loose.\n", player2.pseudo, player2.symbol, player2.win, player2.loose);

    return 0;
}
