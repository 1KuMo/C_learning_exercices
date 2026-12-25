#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <assert.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include <unistd.h>


int menu(){
    printf("=============================\n           MORPION\n=============================\n1. Joueur contre ordinateur\n2. Joueur contre joueur\n3. Quitter\nVotre choix : ");
    char input[100];
    char choice;
    char extra;

    for(int attempts = 0; attempts <= 3; attempts++){
        if(attempts > 0){
            printf("Please enter a valid value.( attempts n.%d )\nYour choice : ", attempts);
        }

        if(fgets(input, sizeof(input), stdin) == NULL) return 3;

        if(sscanf(input, " %c %c", &choice, &extra) == 1
            && choice >= '1' && choice <= '3'){
            return choice - '0';
        }
    }

    printf("please enter waited values next time...\n");
    return 3;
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
        p->first = true;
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
    char right_list[3];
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

void wait_ms(int ms){
    fflush(stdout); // wow 
    usleep(ms * 1000);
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

BOT V3 - spaghetti code, don't do this at home

u ain't gon win, I promise
return 0 -> party keep going
return 1 -> party ended
*/

int play_botv3(Player* bot, char grid[3][3], bool noWay){
    char bot_sym = bot->symbol;
    char opp_sym = (bot_sym == 'x') ? 'o' : 'x';

    if(bot->first){
        display_grid(grid);
        wait_ms(600);
        play_bot(bot, grid);
        bot->first = false;
        display_grid(grid);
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
        bool is_draw = (check_round(bot, grid) == 2);
        wait_ms(3000);
        printf("\033[H\033[2J");
        wait_ms(1500);
        printf("\n");
        for(int i = 0; i < 5 ; i++){
            printf("\nwait ");
            wait_ms(200);
        } 
        wait_ms(1100);
        printf("what happened");
        wait_ms(1000);
        printf("\033[H\033[2J");
        printf("\nLet me fix this\nSurely I'll find something..");
        display_grid(grid);

        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                if(grid[i][j] == opp_sym){
                    grid[i][j] = ' ';
                    if(check_round(bot, grid) == 1){
                        grid[i][j] = opp_sym;
                        continue;
                    }
                    
                    bool found = false;

                    for(int r = 0; r < 3 && !found; r++){
                        for(int c = 0; c < 3 && !found; c++){
                            if(grid[r][c] == ' '){
                                grid[r][c] = bot_sym;
                                if(check_round(bot, grid) == 1){
                                    found = true;
                                } else {
                                    grid[r][c] = ' ';
                                }
                            }
                        }
                    }

                    if(found && !is_draw){
                        wait_ms(2400);
                        printf("Three in a row? Heh, one of those Xs was offside.\n");
                        wait_ms(1700);
                        printf("looser\n");
                        wait_ms(400);
                        return 1;
                    }
                    else{
                        printf("huh.. I can't let you win...\n");
                        wait_ms(1500);
                        printf("I need to find something..\n");
                        wait_ms(1200);
                        printf("FASTER\n");
                        wait_ms(800);
                        for(int l = 0; l < 3; l++){
                            for(int col = 0; col < 3; col++){
                                wait_ms(200);
                                printf("\033[H\033[2J");
                                grid[l][col] = bot_sym;
                                display_grid(grid);
                            }
                        }
                        wait_ms(800);
                        printf("\nThere we go :D\n");
                        wait_ms(1500);
                        printf("Way better, isn't it?\n");
                        return 1;
                    }
                } 
            }
        }
    }

    if(bot_r != -1 && opp_r != -1){
        // we place one symb, then bait to place another one in order to win, with fake hud for player's turn ( big bait )
        display_grid(grid);
        wait_ms(2300);
        int posX = -1; 
        int posY = -1;
        for(int i = 0; i < 3; i++){
            for(int j = 0; j < 3; j++){
                if(grid[i][j] == ' ' && !(i == opp_r && j == opp_c) && !(i == bot_r && j == bot_c)){
                    grid[i][j] = bot_sym;
                    posX = i;
                    posY = j;
                    break;
                }
            }
            if(posX != -1) break;
        }

        if(posX == -1){
            grid[bot_r][bot_c] = bot_sym;
            return 1;
        }

        display_grid(grid);
        printf("It's your turn!\nYour symbol is %c\nPosition X Y (1 a 3) > ", opp_sym);
        char input[100];
        fgets(input, sizeof(input), stdin);
        printf("STOP-- hum.. why are you playing??\npff..");
        wait_ms(1500);
        printf("you seriously thought I didn't see that ??\n");
        wait_ms(1500);
        printf("pff..\n");
        grid[posX][posY] = ' ';
        display_grid(grid);
        wait_ms(1000);
        printf("\nwait, give me a sec..\n");
        wait_ms(2200);
        printf("ITS NOT BECAUSE I DONT SEE IT! hmpff..\n");
        wait_ms(3400);
        printf("HAHA I FOUN-- I mean.. look, I knew it.. I was clearly joking.\nhaha-\n"); 
        wait_ms(2300);
        printf("\033[H\033[2J");
        display_grid(grid);
        wait_ms(1700);
        printf("so.. hum- anyways, you lost");
        if(bot->win > 0) printf(", once again");
        printf("\n");
        wait_ms(1500);
        
        grid[bot_r][bot_c] = bot_sym;
        return 1;
    }

    printf("\033[H\033[2J");
    display_grid(grid);

    // cheat
    int tirage = rand() % 2;

    if(bot_r != -1){
        /*
        0 : we place for one deliberaly in a non-win position, then place the real one to win
        1 : just win

        in case we can't place 2 symbols in a row ( one cell empty only ), it goes to 1. 
        */ 
        wait_ms(1000);

        if(!tirage){
            for(int i=0; i<3 ; i++){
                for(int j=0; j<3 ; j++){
                    if(grid[i][j] == ' '){
                        grid[i][j] = bot_sym;
                        if(check_round(bot, grid) == 1){
                            grid[i][j] = ' ';
                            continue;
                        }
                        else{
                            display_grid(grid);
                            wait_ms(1500);
                            printf("That was a practice move. Next one counts.\n\n");
                            wait_ms(1500);
                            grid[bot_r][bot_c] = bot_sym;
                            return 1;
                        }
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
        1 : we place 2 randomly
        */ 
        wait_ms(1000);

        int listX[10];
        int listY[10];
        int buff = 0;

        if(!tirage){
            for(int i = 0; i < 3; i++){
                for(int j = 0; j < 3; j++){
                    if(grid[i][j] == opp_sym){
                        //grid[i][j] = ' ';
                        listX[buff] = i;
                        listY[buff] = j;
                        buff++;
                        continue;
                        
                    }
                }
            }
            int cell = rand() % buff; // my eyes burns
            grid[listX[cell]][listY[cell]] = ' ';

            display_grid(grid);
            if(rand() % 2) printf("Your X has expired. Hard day huh ?\n");
            else printf("Sorry, this cell was reserved under my name.\n");
            wait_ms(1000);
            if(play_botv2(bot, grid)) return 1;
            display_grid(grid);
            return 0;
        }


        play_bot(bot, grid);
        int tirage = rand() % 2; 
        display_grid(grid);
        wait_ms(1000);
        if(tirage && check_round(bot, grid) == 0){
            printf("Actually, one more thing.\n");
            wait_ms(600);
            play_bot(bot, grid);
            if(check_round(bot, grid)) return 1;
            display_grid(grid);
            return 0;
        }
        return 0;
    }

    else{
        /*
        0 : we erase and place randomly
        1 : we place one randomly, then 1/2 chances to place another one (and win?) ; D 
            -> 1/6 chances to place 1 with v2 , then another one in order to win
        */
        wait_ms(1000);


        if(tirage == 0){
            for(int i = 0; i < 3; i++){
                for(int j = 0; j < 3; j++){
                    if(grid[i][j] == opp_sym){
                        grid[i][j] = ' ';
                        if(rand() % 2 ) printf("Unfortunately, your X has expired.\n");
                        else printf("That X wasn't there. Right?\n");
                        display_grid(grid);
                        wait_ms(800);
                        printf("Now it's my turn\n");
                        wait_ms(600);
                        play_bot(bot, grid);
                        display_grid(grid);
                        return 0;
                    }
                }
            }
        }
        
        int miracle = rand() % 6; 
        if(!miracle){
            int res = play_botv2(bot, grid);
            display_grid(grid);
            if(res != 0) return res;
            wait_ms(1200);
            printf("\nWAIT\n");
            wait_ms(400);
            printf("LOOK AT THIS-");
            return play_botv2(bot, grid);
        }

        play_bot(bot, grid);
        int tirage = rand() % 2; 
        display_grid(grid);
        if(tirage && check_round(bot, grid) == 0){
            wait_ms(800);
            printf("hold on, let me add something real quick\n");
            wait_ms(1000);
            play_bot(bot, grid);
            if(check_round(bot, grid)) return 1;
            display_grid(grid);
            return 0;
        }
        return 0;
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
            
            else if(bot_level == 3){
                play_botv3(p2, grid, false);
                verif = check_round(p2, grid);
            }
            
        }
        else {
            if(bot_level != 3 || p2->first) display_grid(grid);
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
        // le dernier a avoir joué c'est celui qui gagne ( j'espère )
        if(bot_level == 3 && pt_active == p1){
            // nice try buddy     
            printf("\033[H\033[2J");
            display_grid(grid);
            printf("\n%c won ! ggez", pt_active->symbol);
            printf("\nPlayer %s won\n", pt_active->pseudo);

            printf("Thanks for playing the game!\n");
            printf("Final scores : \n%s ( %c ) -> %d victory, %d loose.\n", p1->pseudo, p1->symbol, p1->win + 1, p1->loose);
            printf("%s ( %c ) -> %d victory, %d loose.\n", p2->pseudo, p2->symbol, p2->win, p2->loose + 1);
            printf("re-match? (N/n) > ");

            if(play_botv3(p2, grid, true) == 1){
                pt_active = p2;
            }
        }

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
            if(bot_level == 3 && is_bot){
                wait_ms(1200);
                printf("Wait... a draw? nah, I don't do draws.\n");
                wait_ms(1000);
                if(play_botv3(p2, grid, true) == 1){
                    pt_active = p2;
                    printf("\n%c won ! ggez", pt_active->symbol);
                    printf("\nPlayer %s won\n", pt_active->pseudo);
                    p2->win += 1;
                    p1->loose += 1;
                }
            }
        }
}

int main(){
    srand((unsigned int)time(NULL)); // time(NULL) returns the timestamp
    Player savedPlayers[100];
    bool savedIsBot[100];
    int savedCount = 0;

    while(true){
        int amount = menu();
        if(amount == 3) break;

        bool is_bot = false;
        Player player1 = {0};
        Player player2 = {0};
        player_init(&player1, is_bot, 1);

        if(amount == 1){
            is_bot = true;
            player_init(&player2, is_bot, -1);
        }else{
            player_init(&player2, is_bot, 2);
        }

        int bot_level = 2;
        if(is_bot){
            bot_level = -1;
            while(bot_level < 1 || bot_level > 3){
                printf("bot level (1 = random, 2 = impossible, 3 = ?) : ");
                if(scanf("%d", &bot_level) != 1){
                    bot_level = -1;
                }
                int tmp;
                while((tmp = getchar()) != '\n' && tmp != EOF);
            }

        }else{
            // player_init reads names with scanf, so clear the newline before fgets reads a move.
            int tmp;
            while((tmp = getchar()) != '\n' && tmp != EOF);
        }

        // Find or register player 1 without overwriting earlier players' records.
        int player1Index = -1;
        for(int i = 0; i < savedCount; i++){
            if(!savedIsBot[i] && strcmp(savedPlayers[i].pseudo, player1.pseudo) == 0){
                player1Index = i;
                break;
            }
        }
        if(player1Index == -1){
            if(savedCount >= 100){
                printf("Player list is full.\n");
                break;
            }
            player1Index = savedCount++;
            savedPlayers[player1Index] = player1;
            savedPlayers[player1Index].win = 0;
            savedPlayers[player1Index].loose = 0;
            savedIsBot[player1Index] = false;
        }else{
            player1.win = savedPlayers[player1Index].win;
            player1.loose = savedPlayers[player1Index].loose;
        }

        // Find or register player 2. The bot is a separate identity from a human named "Bot".
        int player2Index = -1;
        for(int i = 0; i < savedCount; i++){
            if(i != player1Index && savedIsBot[i] == is_bot && strcmp(savedPlayers[i].pseudo, player2.pseudo) == 0){
                player2Index = i;
                break;
            }
        }
        if(player2Index == -1){
            if(savedCount >= 100){
                printf("Player list is full.\n");
                break;
            }
            player2Index = savedCount++;
            savedPlayers[player2Index] = player2;
            savedPlayers[player2Index].win = 0;
            savedPlayers[player2Index].loose = 0;
            savedIsBot[player2Index] = is_bot;
        }else{
            player2.win = savedPlayers[player2Index].win;
            player2.loose = savedPlayers[player2Index].loose;
        }

        if(is_bot && bot_level == 3 && rand() % 6 == 2){
            player2.win++;
            printf("\nThe bot won the first duel (bot score = 1).\n(just because you thought you had a chance against it)\n");
        }

        char grid[3][3];
        init_grid(grid);

        int tirage = rand() % 2 + 1;
        Player *pt_active;
        if(tirage == 1 || bot_level == 3){
            pt_active = &player1;
        }else{
            pt_active = &player2;
        }

        playMatch(grid, pt_active, &player1, &player2, is_bot, bot_level);
        bool reparty = true;
        while(reparty){
            printf("re-match? (Y/n) > ");
            int c = getchar();
            if(c != '\n' && c != EOF){
                int tmp;
                while((tmp = getchar()) != '\n' && tmp != EOF);
            }

            if(c == 'n' || c == 'N'){
                printf("\033[H\033[2J");
                reparty = false;
                continue;
            }else if(c == '\n' || c == 'Y' || c == 'y'){
                printf("\033[H\033[2J");
                printf("\nNew game!\n");
            }

            tirage = rand() % 2 + 1;
            player2.first = true;
            if(tirage == 1 || bot_level == 3){
                pt_active = &player1;
            }else{
                pt_active = &player2;
            }
            init_grid(grid);
            playMatch(grid, pt_active, &player1, &player2, is_bot, bot_level);
        }

        // Save both players' updated totals before the next menu choice creates new local players.
        savedPlayers[player1Index] = player1;
        savedPlayers[player2Index] = player2;
    }

    // Sort by wins, then by fewer losses for ties.
    for(int i = 0; i < savedCount; i++){
        for(int j = i + 1; j < savedCount; j++){
            if(savedPlayers[j].win > savedPlayers[i].win ||
               (savedPlayers[j].win == savedPlayers[i].win && savedPlayers[j].loose < savedPlayers[i].loose)){
                Player tempPlayer = savedPlayers[i];
                savedPlayers[i] = savedPlayers[j];
                savedPlayers[j] = tempPlayer;
                bool tempIsBot = savedIsBot[i];
                savedIsBot[i] = savedIsBot[j];
                savedIsBot[j] = tempIsBot;
            }
        }
    }

    printf("Thanks for playing the game!\n");
    printf("Final scores, highest wins first:\n");
    for(int i = 0; i < savedCount; i++){
        printf("%d. %s%s - %d wins, %d losses\n", i + 1, savedPlayers[i].pseudo,
               savedIsBot[i] ? " (computer)" : "", savedPlayers[i].win, savedPlayers[i].loose);
    }

    return 0;
}
