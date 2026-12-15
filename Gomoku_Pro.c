#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

// Functions Declarations
void Board(char arr[10][10]);
void initBoard(char arr[10][10]);
int playGame();
void gameRules();
int intro();
void winnerChecker(char arr[10][10], int x, int y,int *gameOverchar,char  player1[20],char player2[20],int *moveCounter);
void play(char arr[10][10]);
void clearScreen();
void playCPU(char arr[10][10]);
int cpuChooseMove(char arr[10][10], int difficulty, int *bestX, int *bestY);
int cpuWindowScore(char arr[10][10], int x, int y, char stone);
int readInteger(int *value);
int readCoordinates(int *x, int *y);
int readText(char *text, int size);
int readCharacter(char *value);


// Safe input helpers. They prevent invalid input from breaking the game loop.
int readInteger(int *value){
    char line[128], extra;
    if(fgets(line, sizeof(line), stdin) == NULL) return 0;
    return sscanf(line, " %d %c", value, &extra) == 1;
}

int readCoordinates(int *x, int *y){
    char line[128], extra;
    if(fgets(line, sizeof(line), stdin) == NULL) return 0;
    return sscanf(line, " %d %d %c", x, y, &extra) == 2;
}

int readText(char *text, int size){
    size_t length;
    if(fgets(text, size, stdin) == NULL) return 0;
    length = strlen(text);
    if(length > 0 && text[length-1] == '\n') text[length-1] = '\0';
    else {
        int ch;
        while((ch = getchar()) != '\n' && ch != EOF) {}
    }
    return text[0] != '\0';
}

int readCharacter(char *value){
    char line[32];
    if(fgets(line, sizeof(line), stdin) == NULL) return 0;
    if(line[0] == '\n' || line[0] == '\0') return 0;
    *value = line[0];
    return 1;
}

int main(){

    char Gomuku[10][10];
    int play_game;
    int choice;
    int check=0;

    while(check==0){
        choice = intro();

        if(choice == 1){
            play_game = playGame();

            if(play_game == 1){

                initBoard(Gomuku);
                Board(Gomuku);
                play(Gomuku);
                check = 1;
            }

            else if(play_game == 2){

                initBoard(Gomuku);
                Board(Gomuku);
                playCPU(Gomuku);

                check = 1;
            }

            else if(play_game == 3){
                continue;  // Back to intro()
            }
        }
        else if(choice == 2){
            printf("\nHelp section coming soon.\n");
        }

        else if(choice == 3){
            gameRules();
        }
        else if(choice == 4){
            printf("\nThanks for playing Gomoku!\n");
            break;
        }
        else{
            printf("\nInvalid Choice!\n");
        }
    }

    return 0;
}

// Functions Bodies:

// Clear Screen (Clears screen everytime to create best visual):
void clearScreen(){
    printf("\033[2J\033[H");
    fflush(stdout);
}

// Initializing Board (to show board (10 x 10) Grid on Screen):
void initBoard(char arr[10][10]){
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            arr[i][j] = '.';
        }
    }
}

// gameRules :
void gameRules(){

    printf("\033[35m");
    printf("\n====================================\n");
    printf("             GAME RULES             \n");
    printf("====================================\n");

    printf("\033[36m");

    printf("\n1. The game is played on a 10x10 board.");

    printf("\n2. Two players take turns placing their stones.");

    printf("\n3. Player 1 uses X.");

    printf("\n4. Player 2 uses O.");

    printf("\n5. Each player can place only one stone per turn.");

    printf("\n6. A stone cannot be placed on an occupied position.");

    printf("\n7. Players must enter valid row and column numbers (1-10).");

    printf("\n8. The first player to make five consecutive stones wins.");

    printf("\n9. Five stones can be placed horizontally, vertically,");
    printf("\n   or diagonally.");

    printf("\n10. If the board becomes full without a winner,");
    printf("\n    the game ends in a draw.");

    printf("\033[35m");
    printf("\n\n====================================\n");
    printf("\033[0m");

}

// intro Function: For Welcome Screen (contains Options to be selected by Player):
int intro(){
    int choice;
    printf("\n\033[95m");
    printf("  ╔══════════════════════════════════════╗\n");
    printf("\033[96m  ║           WELCOME TO GOMOKU          ║\n");
    printf("\033[95m  ╠══════════════════════════════════════╣\n");
    printf("\033[96m  ║             FIVE IN A ROW            ║\n");
    printf("\033[95m  ╚══════════════════════════════════════╝\n\033[0m");
    printf("\033[92m\n1. Play Game\n2. Help\n3. Game Rules\n4. Exit\033[0m\n");
    printf("Choose an option: ");
    if(!readInteger(&choice)) return 0;
    return choice;
}

int playGame(){
    int choice;
    printf("\n1. Player vs Player\n2. Player vs CPU\n3. Back\n");
    printf("Choose a mode: ");
    if(!readInteger(&choice)) return 0;
    return choice;
}

// winnerChecker : Decides who will win game:
void winnerChecker(char arr[10][10], int x, int y, int *gameOver,
                   char player1[20], char player2[20], int *moveCounter){
    int directions[4][2] = {{0,1},{1,0},{1,1},{1,-1}};
    char stone = arr[x][y];

    if(stone == '.') return;

    for(int d=0; d<4; d++){
        int count = 1;
        int dx = directions[d][0];
        int dy = directions[d][1];

        for(int step=1; step<5; step++){
            int r = x + step*dx;
            int c = y + step*dy;
            if(r<0 || r>=10 || c<0 || c>=10 || arr[r][c] != stone) break;
            count++;
        }
        for(int step=1; step<5; step++){
            int r = x - step*dx;
            int c = y - step*dy;
            if(r<0 || r>=10 || c<0 || c>=10 || arr[r][c] != stone) break;
            count++;
        }

        if(count >= 5){
            *gameOver = 1;
            if(stone == 'X')
                printf("\n\033[92m%s WON THE GAME! (X)\033[0m\n", player2);
            else
                printf("\n\033[92m%s WON THE GAME! (O)\033[0m\n", player1);
            Board(arr);
            return;
        }
    }

    *gameOver = 0;
    if(*moveCounter >= 100) printf("\n\033[93mMATCH DRAW!\033[0m\n");
}

// play for player vs player:
void play(char arr[10][10]){
    char player1[20], player2[20], playAgain='N';
    int move_counter=0, x, y, gameOver=0, flag=0;

    Board(arr);
    printf("Enter Player 1 Name: ");
    if(!readText(player1, sizeof(player1))) strcpy(player1, "Player 1");
    printf("Enter Player 2 Name: ");
    if(!readText(player2, sizeof(player2))) strcpy(player2, "Player 2");

    do{
        if(playAgain=='Y' || playAgain=='y'){
            initBoard(arr);
            move_counter=0;
            gameOver=0;
            flag=0;
        }

        do{
            clearScreen();
            Board(arr);
            printf("\033[96m%s\033[0m (%c) - Enter row and column: ",
                   flag==0 ? player1 : player2, flag==0 ? 'O' : 'X');

            if(!readCoordinates(&x,&y)){
                printf("\033[91mInvalid input. Enter two numbers, e.g. 4 7.\033[0m\n");
                continue;
            }
            if(x<1 || x>10 || y<1 || y>10){
                printf("\033[91mCoordinates must be between 1 and 10.\033[0m\n");
                continue;
            }
            if(arr[x-1][y-1] != '.'){
                printf("\033[91mThat cell is already occupied.\033[0m\n");
                continue;
            }

            arr[x-1][y-1] = (flag==0) ? 'O' : 'X';
            move_counter++;
            winnerChecker(arr,x-1,y-1,&gameOver,player1,player2,&move_counter);
            flag = 1-flag;

        }while(move_counter<100 && gameOver==0);

        if(gameOver==1 || move_counter>=100){
            printf("\nPlay Again (Y/N): ");
            if(!readCharacter(&playAgain)) playAgain='N';
        }
    }while(playAgain=='Y' || playAgain=='y');
}

// Board Designing and Colors
void Board(char arr[10][10]){
    const char *cyan="\033[96m", *purple="\033[95m";
    const char *yellow="\033[93m", *green="\033[92m";
    const char *gray="\033[90m", *reset="\033[0m";

    printf("\n%s       G O M O K U  |  FIVE IN A ROW%s\n",purple,reset);
    printf("%s     +---------------------------------+%s\n",cyan,reset);
    printf("%s       ",cyan);
    for(int j=1;j<=10;j++) printf("%2d ",j);
    printf("%s\n",reset);
    printf("%s     +---------------------------------+%s\n",cyan,reset);
    for(int i=0;i<10;i++){
        printf("%s  %2d |%s",green,i+1,reset);
        for(int j=0;j<10;j++){
            if(arr[i][j]=='O') printf(" %sO%s ",cyan,reset);
            else if(arr[i][j]=='X') printf(" %sX%s ",yellow,reset);
            else printf(" %s.%s ",gray,reset);
        }
        printf("%s|%s\n",cyan,reset);
    }
    printf("%s     +---------------------------------+%s\n",cyan,reset);
    printf("       %sO Player%s          %sX Player / CPU%s\n\n",cyan,reset,yellow,reset);
}

// Evaluate five-cell windows that include the candidate move.
int cpuWindowScore(char arr[10][10], int x, int y, char stone){
    int directions[4][2]={{0,1},{1,0},{1,1},{1,-1}};
    int totalScore=0;
    for(int d=0;d<4;d++){
        int dx=directions[d][0], dy=directions[d][1];
        for(int offset=-4;offset<=0;offset++){
            int own=0, opponent=0, valid=1;
            int sx=x+offset*dx, sy=y+offset*dy;
            for(int k=0;k<5;k++){
                int r=sx+k*dx, c=sy+k*dy;
                if(r<0 || r>=10 || c<0 || c>=10){ valid=0; break; }
                if(r==x && c==y) own++;
                else if(arr[r][c]==stone) own++;
                else if(arr[r][c]!='.') opponent++;
            }
            if(valid && opponent==0){
                if(own==5) totalScore+=100000;
                else if(own==4) totalScore+=12000;
                else if(own==3) totalScore+=1200;
                else if(own==2) totalScore+=120;
                else if(own==1) totalScore+=10;
            }
        }
    }
    return totalScore;
}

int cpuChooseMove(char arr[10][10], int difficulty, int *bestX, int *bestY){
    int bestScore=-1, found=0;
    for(int i=0;i<10;i++){
        for(int j=0;j<10;j++){
            if(arr[i][j]!='.') continue;
            int attack=cpuWindowScore(arr,i,j,'X');
            int defense=cpuWindowScore(arr,i,j,'O');
            int score=0;
            int centerBonus=20-(abs(i-4)+abs(j-4));
            if(difficulty==1) score=attack+defense/3+centerBonus;
            else if(difficulty==2) score=attack+defense+centerBonus;
            else {
                score=attack+defense+centerBonus;
                if(attack>=100000) score+=1000000;
                if(defense>=12000) score+=500000;
            }
            for(int r=i-1;r<=i+1;r++){
                for(int c=j-1;c<=j+1;c++){
                    if(r>=0 && r<10 && c>=0 && c<10 &&
                       !(r==i && c==j) && arr[r][c]!='.') score+=3;
                }
            }
            if(!found || score>bestScore){
                bestScore=score; *bestX=i; *bestY=j; found=1;
            }
        }
    }
    return found;
}

// Player vs CPU Function:
void playCPU(char arr[10][10]){
    char player1[20], player2[20]="CPU", playAgain='N';
    int move_counter, x, y, gameOver, difficulty=2;
    int repeat_checker, cpuFound;

    printf("\n\033[96mPLAYER VS CPU\033[0m\n");
    printf("1. Easy\n2. Medium\n3. Hard\nSelect difficulty: ");
    if(!readInteger(&difficulty) || difficulty<1 || difficulty>3){
        difficulty=2;
        printf("Invalid choice. Medium selected.\n");
    }
    printf("Enter Your Name: ");
    if(!readText(player1,sizeof(player1))) strcpy(player1,"Player");

    do{
        initBoard(arr);
        move_counter=0; gameOver=0; playAgain='N';
        do{
            clearScreen();
            Board(arr);
            repeat_checker=0;
            do{
                printf("\n\033[96m%s\033[0m (O) - Enter row and column: ",player1);
                if(!readCoordinates(&x,&y)){
                    printf("\033[91mInvalid input. Enter two numbers, e.g. 4 7.\033[0m\n");
                    repeat_checker=1;
                }
                else if(x<1 || x>10 || y<1 || y>10){
                    printf("\033[91mCoordinates must be between 1 and 10.\033[0m\n");
                    repeat_checker=1;
                }
                else if(arr[x-1][y-1]!='.'){
                    printf("\033[91mThat cell is already occupied.\033[0m\n");
                    repeat_checker=1;
                }
            }while(repeat_checker);

            arr[x-1][y-1]='O';
            move_counter++;
            winnerChecker(arr,x-1,y-1,&gameOver,player1,player2,&move_counter);
            if(gameOver || move_counter>=100) break;

            cpuFound=cpuChooseMove(arr,difficulty,&x,&y);
            if(cpuFound){
                arr[x][y]='X';
                move_counter++;
                printf("\n\033[93mCPU played at row %d, column %d.\033[0m\n",x+1,y+1);
                winnerChecker(arr,x,y,&gameOver,player1,player2,&move_counter);
            }
        }while(move_counter<100 && gameOver==0);

        clearScreen();
        Board(arr);
        if(gameOver || move_counter>=100){
            printf("Play Again (Y/N): ");
            if(!readCharacter(&playAgain)) playAgain='N';
        }
    }while(playAgain=='Y' || playAgain=='y');
}
