/*
0 1 2
3 4 5
6 7 8
*/

#include <stdio.h>
#include <stdbool.h>


#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#include <stdarg.h>

// Web only: waits for one line typed into the page's terminal, copies it into buf
EM_ASYNC_JS(int, web_read_line, (char *buf, int size), {
    const line = await requestLineInput();
    const bytes = new TextEncoder().encode(line);
    const n = Math.min(bytes.length, size - 1);
    HEAPU8.set(bytes.subarray(0, n), buf);
    HEAPU8[buf + n] = 0;
    return n;
});

// Same job as scanf: read a line, then let sscanf parse it with your format
static int web_scanf(const char *fmt, ...) {
    char line[256];
    int blank;
    fflush(stdout);                     // pushes the prompt out now, no newline needed
    do {                                // skip empty lines, like " %d" skips whitespace
        web_read_line(line, sizeof line);
        blank = 1;
        for (char *p = line; *p; p++)
            if (*p != ' ' && *p != '\t' && *p != '\n' && *p != '\r') { blank = 0; break; }
    } while (blank);
    va_list args;
    va_start(args, fmt);
    int r = vsscanf(line, fmt, args);
    va_end(args);
    return r;
}
#define scanf web_scanf
#endif


void show();
void init();
void check();
bool move(int place,int player);
bool place_valid(int place);
bool occupied(int place);
bool checker(int place);
bool outtamoves();
//player1 is X +
//player2 is O @
bool gameover = false;
int winner;
int turn = 0; //counts turns (player 1 AND player 2 and can also be used with %2 to decide whose turn it is)
char grid[9];
char symbol[2] = {'X','O'};

int main(){
    init();
    show();
    do {
        if (outtamoves()){
            printf("\nIt is a draw! \n\n");
            break;
        }
        turn += 1;
        int playy = 0;
        if (turn%2 != 0){
            playy = 1;
        }
        else{
            playy = 2;
        }
        bool attempting_a_move = true;
        while (attempting_a_move){
            char player_move;
            printf("Turn-%d.Player %d enter the alphabet (in capital) where you want to place your '%c' -->",turn,playy,symbol[playy-1]);
            scanf(" %c",&player_move);
            int place = player_move-65;
            if(!place_valid(place)){
                printf("\n Invalid Input.Try Again\n");
            }
            else{//which means place IS valid and exists on the board.
                if(occupied(place)){
                    printf("\n Try a different spot\n");
                }
                else{//which means there was NO previous activity on that spot and it is still allowed to be used.
                    printf("\nValid Move.(%c --> %c)\n",grid[place],symbol[playy-1]);
                    bool resul = move(place,playy);
                    if (resul){//someone won with that move.
                        printf("\n Player %d wins this match in %d turns! \n",playy,turn);
                        gameover = true;
                    }
                    break;
                }
            }
        }
    } while (!gameover);
    return 0;
}

void init(){
    int count = 65;
    for (int i = 0;i<9;i++){
        grid[i] = count;
        count += 1;
    }
}

void show(){
     for (int i = 0;i<9;i++){
        if (i%3 == 0){
            printf("\n");
        }
        printf(" %c ",grid[i]);
}
printf("\n \n");
}

bool move(int place,int player){
            grid[place] = symbol[player-1];
            //show(); was for fixing floating point exception error.
            bool win = checker(place);
            show();
            if (win){
                return true;
            }
            else{
                return false;
            }
        
    
}

bool place_valid(int place){
    if (place > -1 && place < 9) {
        return true;
    }
    else{
        return false;
    }
}

bool occupied(int place){
    int val = grid[place]; // ASCII X = 88 and O = 79;
    if (val == 88 || val == 79){
        printf("\nPlace is Occupied!\n");
        return true;
    }
    else{
        return false;
    }
}


bool checker(int place){
    bool win=false;
    if(place == 0){//for 0 and 6. Diagonals involved.
        //row check for 0.
        if (grid[place] == grid[place+1] && grid[place] == grid[place+2]){
             win = true;
           }
        // column check for 0.
        if (grid[place] == grid[place+3] && grid[place] == grid[place+6]){
             win = true;
           }

        //diagonal check for 0
        if (grid[place] == grid[place+4] && grid[place] == grid[place+8]){
             win = true;
           }
    }
else{//division by zero or mod by zero was FAILING without if-else statement here! so we dealt with zero at top itself.
    if (7%place == 0){ //for 1 and 7
        //row check
        if (grid[place] == grid[place-1] && grid[place] == grid[place+1]){// common for both
            win = true;
        }
        //column check
        if (place == 1){ //for 1
            if (grid[place] == grid[place+3] && grid[place] == grid[place+6]){
            win = true;
        }
        }
        else { // for 7
              if (grid[place] == grid[place-3] && grid[place] == grid[place-6]){
            win = true;
            }
        }
    }
    else if (15%place == 0){//for 3 and 5
         //column check COMMON for 3 and 5.
         if (grid[place] == grid[place-3] && grid[place] == grid[place+3]){
                 win = true;
              }
        if (place == 3){//Had to add because of specific case like BACED and GAHBF as found by Claude, were SHOWING AS WINS even though they were not. This was because place 3 code ran the if case for place 5 and got win = true. Hence the specific condition.
         //row check for 3   
         if (grid[place] == grid[place+1] && grid[place] == grid[place+2]){
             win = true;
           }
        }
        else{
         //row check for 5  
         if (grid[place] == grid[place-1] && grid[place] == grid[place-2]){
             win = true;
           }  
        }
}
//for 0 2 4 6 8. Diagonals involved. 4 has row-column too.
    else if(place == 6){//for 6. Diagonals involved.
        //row check for 6.
        if (grid[place] == grid[place+1] && grid[place] == grid[place+2]){
             win = true;
           }

        // column check for 6.
        if (grid[place] == grid[place-3] && grid[place] == grid[place-6]){
             win = true;
           }

        //diagonal check for 6
        if (grid[place] == grid[place-2] && grid[place] == grid[place-4]){
             win = true;
        }
    }

    else if (place == 2 || place == 8){// for 2 and 8.Diagonals involved.
        //row check COMMON for 2 and 8.
            if (grid[place] == grid[place-1] && grid[place] == grid[place-2]){
                win = true;
           }

        //column check for 2
        if (grid[place] == grid[place+3] && grid[place] == grid[place+6]){
                win = true;
           }

        //column check for 8
        if (grid[place] == grid[place-3] && grid[place] == grid[place-6]){
                win = true;
           }
        
        //diagonal check for 2
        if (grid[place] == grid[place+2] && grid[place] == grid[place+4]){
             win = true;
           }

        //diagonal check for 8
        if (grid[place] == grid[place-4] && grid[place] == grid[place-8]){
             win = true;
           }
    }

    else{//4 is ONLY case left. 1and7,3and5,0and6,2and8 is done. 4 has EVERYTHING, row,column and diagonal.
        
        //row check for 4.
            if (grid[place] == grid[place-1] && grid[place] == grid[place+1]){
                win = true;
           }

        //column check for 4
        if (grid[place] == grid[place-3] && grid[place] == grid[place+3]){
                win = true;
           }
        
        //diagonal check for 2,4,6 diagonal.
        if (grid[place] == grid[place-2] && grid[place] == grid[place+2]){
             win = true;
           }
        
        //diagonal check for 0,4,8
        if (grid[place] == grid[place-4] && grid[place] == grid[place+4]){
             win = true;
    }
}
}
return win;
}

bool outtamoves(){
    if (turn == 9){//tic tac toe game can have MAXIMUM 9 turns, at which point full board is filled.
        return true;
    }
    else{
        return false;
    }
}