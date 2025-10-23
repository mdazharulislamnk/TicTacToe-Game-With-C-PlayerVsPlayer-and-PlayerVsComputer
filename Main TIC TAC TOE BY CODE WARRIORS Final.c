#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

void CODE_WARRIORS_INFO();
void BOARD();
void delay(float t);

void PVP_CHOICE(char *p1, char *p2);      // player vs player
void PVC_CHOICE(char *h, int randmove);  // player vs computer
int CHECK_WIN();
int COMPUTER_MOVE();
char move[3][3];

int main()
{
    /* seed RNG once */
    srand((unsigned) time(NULL));

    delay(1.8);
    system("cls");

    char p_again = 'n';
    while(1)
    {
        int i, j, k = 49;
        for(i = 0; i < 3; i++)
            for(j = 0; j < 3; j++)
                move[i][j] = (char)k++;

        CODE_WARRIORS_INFO();

        char against;
        if(p_again != 'y')
        {
            delay(1.2);
            printf("\n* Whom do you want to play against?\n\n");
            delay(0.8);
            printf("Press-\t1. Against computer\n\n");
            delay(0.5);
            printf("\t2. Against human.\n\n");
            delay(0.5);
            printf("Select- ");
            fflush(stdin);
            scanf(" %c", &against);   /* skip whitespace/newlines */
            fflush(stdin);
            printf("\n");
        }

        if(against - '0' == 1)
        {
            char p[64];
            if(p_again != 'y')
            {
                printf("* Enter your name: ");
                fflush(stdin);
                if(fgets(p, sizeof(p), stdin) != NULL) {
                    size_t ln = strlen(p);
                    if(ln && p[ln-1] == '\n') p[ln-1] = '\0';
                } else p[0] = '\0';
                printf("Your symbol is 'X'.\n");
                delay(0.5);
                printf("\nComputer's symbol is 'O'.\n");
                delay(0.9);
            }
            int randmove = 1;
            PVC_CHOICE(p, randmove);
        }
        else if(against - '0' == 2)
        {
            char p1[64], p2[64];
            if(p_again != 'y')
            {
                printf("* Enter player-1 name: ");
                fflush(stdin);
                if(fgets(p1, sizeof(p1), stdin) != NULL) {
                    size_t ln = strlen(p1);
                    if(ln && p1[ln-1] == '\n') p1[ln-1] = '\0';
                } else p1[0] = '\0';
                printf("%s's symbol is 'X'.\n\n", p1);
                delay(0.5);

                printf("* Enter player-2 name: ");
                fflush(stdin);
                if(fgets(p2, sizeof(p2), stdin) != NULL) {
                    size_t ln = strlen(p2);
                    if(ln && p2[ln-1] == '\n') p2[ln-1] = '\0';
                } else p2[0] = '\0';
                printf("%s's symbol is 'O'.\n\n", p2);
                delay(0.9);
            }
            PVP_CHOICE(p1, p2);
        }
        else
        {
            printf("Wrong input!\n\a");
            delay(0.8);
            system("cls");
            continue;
        }

        printf("\n\n* Do you want to play again?\n");
        delay(0.5);
        printf("Press 'y'(yes) or 'n'(no): ");
        fflush(stdin);
        scanf(" %c", &p_again); /* skip whitespace */
        delay(0.3);

        if(p_again != 'n')
            system("cls");
        else break;
    }

    printf("\n\n\t*** GAME ENDS ***\n"); delay(0.5);
    printf("\t     .\a"); delay(0.5);
    printf("  .\a"); delay(0.5);
    printf("  .\a\n"); delay(0.8);
    printf("\n"); delay(0.6);

    return 0;
}

/**** PLAYER vs COMPUTER MODE ****/
void PVC_CHOICE(char *h, int randmove)
{
    int p;
    while(1)
    {
        delay(0.4);
        printf("\n* Who will give first move?\n");
        delay(0.5);
        printf("* Press 1(human) or 2(computer): ");
        char ch;
        fflush(stdin);
        scanf(" %c", &ch);      /* leading space skips newline */
        p = ch - '0';

        if(p > 2 || p < 1)
            printf("\n**Wrong input!\a\n**Try again.\n");
        else break;
    }

    int sel;
    int i = 0;
    while(i < 9)
    {
        system("cls");
        CODE_WARRIORS_INFO();
        printf("\n##**HUMAN vs. COMPUTER\n\n");
        BOARD();

        int pl;
        char *name;
        if(i % 2 == 0) pl = p;
        else pl = 3 - p;
        if(pl == 1) name = h;
        else name = "Computer";

        printf("## Player-%d: %s\n", pl, name);
        delay(0.35);

        int valid_move = 0;
        while(!valid_move)
        {
            printf("Select a cell: ");
            if(pl == 1)
            {
                char ch;
                fflush(stdin);
                scanf(" %c", &ch);   /* skip whitespace */
                sel = ch - '0';
            }
            else
            {
                sel = COMPUTER_MOVE();
                delay(0.5);
                printf("%d", sel);
                delay(0.9);
            }

            printf("\n");

            valid_move = 0;
            for(int r = 0; r < 3; r++)
            {
                for(int c = 0; c < 3; c++)
                {
                    if(move[r][c] - '0' == sel)
                    {
                        move[r][c] = (pl == 1) ? 'X' : 'O';
                        valid_move = 1;
                        break;
                    }
                }
                if(valid_move) break;
            }

            if(!valid_move)
            {
                printf("\n**Invalid move!\a\nTry again.\n");
                delay(0.8);
                /* do not increment i; same player retries */
                continue;
            }
        }

        if(CHECK_WIN())
        {
            system("cls");
            CODE_WARRIORS_INFO();
            BOARD();
            delay(0.4);
            printf("\n%c\t\a\a**## Player-%d: %s wins! ##**\n", 1, pl, name);
            delay(0.35);
            printf("\a");
            delay(0.6);
            printf("\a\a");
            break;
        }
        else if(i == 8)
        {
            system("cls");
            CODE_WARRIORS_INFO();
            BOARD();
            delay(0.4);
            printf("\a\n**The match is draw.\n");
            delay(0.2);
            printf("\a");
            delay(0.4);
            printf("\a");
            break;
        }

        i++; // only after a valid move
    }
}

/**** PLAYER vs PLAYER MODE ****/
void PVP_CHOICE(char *p1, char *p2)
{
    int p;
    while(1)
    {
        delay(0.4);
        printf("\n* Who will give first move?\n");
        delay(0.3);
        printf("* Press 1(player-1) or 2(player-2): ");
        char ch;
        fflush(stdin);
        scanf(" %c", &ch);
        p = ch - '0';

        if(p > 2 || p < 1)
            printf("\n**Wrong input!\a\n**Try again.\n");
        else break;
    }

    int i = 0;
    while(i < 9)
    {
        system("cls");
        CODE_WARRIORS_INFO();
        printf("\n##**HUMAN vs. HUMAN\n\n");
        BOARD();

        int pl;
        char *name;
        if(i % 2 == 0) pl = p;
        else pl = 3 - p;
        name = (pl == 1) ? p1 : p2;

        printf("## Player-%d: %s\n", pl, name);
        delay(0.35);

        int valid_move = 0;
        while(!valid_move)
        {
            int sel;
            printf("Select a cell: ");
            char ch;
            fflush(stdin);
            scanf(" %c", &ch);   /* leading space avoids leftover newline */
            sel = ch - '0';
            printf("\n");

            valid_move = 0;
            for(int r = 0; r < 3; r++)
            {
                for(int c = 0; c < 3; c++)
                {
                    if(move[r][c] - '0' == sel)
                    {
                        move[r][c] = (pl == 1) ? 'X' : 'O';
                        valid_move = 1;
                        break;
                    }
                }
                if(valid_move) break;
            }

            if(!valid_move)
            {
                printf("\n**Invalid move!\a\nTry again.\n");
                delay(0.8);
                continue; /* same player retries */
            }
        }

        if(CHECK_WIN())
        {
            system("cls");
            CODE_WARRIORS_INFO();
            BOARD();
            delay(0.4);
            printf("\n%c\t\a\a**## Player-%d: %s wins! ##**\n", 1, pl, name);
            delay(0.35);
            printf("\a");
            delay(0.6);
            printf("\a\a");
            break;
        }
        else if(i == 8)
        {
            system("cls");
            CODE_WARRIORS_INFO();
            BOARD();
            delay(0.4);
            printf("\n\a**The match is draw.\n");
            delay(0.2);
            printf("\a");
            delay(0.4);
            printf("\a");
            break;
        }

        i++; // only after valid move
    }
}

/**** SUPPORT FUNCTIONS ****/
void BOARD()
{
    int i, j;
    printf("\n\n");
    for(i = 0; i < 3; i++)
    {
        if(i)
        {
            printf("\n  %c%c%c%c%c%c", 196,196,196,197,196,196);
            printf("%c%c%c%c%c\n", 196,197,196,196,196);
        }
        printf("  ");
        for(j = 0; j < 3; j++)
        {
            printf(" %c ", move[i][j]);
            if(j != 2) printf("%c", 179);
        }
    }
    printf("\n\n");
}

void CODE_WARRIORS_INFO()
{
    printf("\t\t*** TIC TAC TOE GAME ***\n\n\n");
    printf("\t\t ## DEVELOPED BY CODE WARRIORS TEAM ## \n\n");
    printf("\t\t\a\a## DEDICATES TO HONORABLE DR. AHMED WASIF REZA SIR ## \n");
    printf("\n\n\t\t ## TEAM MEMBERS :\n\n\t\t MD. MOTTAKIN RAHAT\n\t\t MD. AZHARUL ISLAM \n\t\t MD. IFTAKHER ALAM \n\n");
}

void delay(float t)
{
    clock_t start = clock();
    /* original code used milliseconds; to be closer to seconds we convert using CLOCKS_PER_SEC */
    while((clock() - start) < (clock_t)(t * CLOCKS_PER_SEC));
}

/**** WIN CHECK ****/
int CHECK_WIN()
{
    int i;
    for(i = 0; i < 3; i++)
    {
        if(move[i][0] == move[i][1] && move[i][0] == move[i][2]) return 1;
        if(move[0][i] == move[1][i] && move[0][i] == move[2][i]) return 1;
    }
    if(move[0][0] == move[1][1] && move[1][1] == move[2][2]) return 1;
    if(move[0][2] == move[1][1] && move[1][1] == move[2][0]) return 1;
    return 0;
}

/**** COMPUTER MOVE - choose a random EMPTY cell only ****/
int COMPUTER_MOVE()
{
    int emptyCells[9], count = 0;
    for(int r = 0; r < 3; r++)
        for(int c = 0; c < 3; c++)
            if(move[r][c] >= '1' && move[r][c] <= '9')
                emptyCells[count++] = move[r][c] - '0';

    if(count == 0) return 1; /* fallback */

    int randIndex = rand() % count;
    return emptyCells[randIndex];
}
