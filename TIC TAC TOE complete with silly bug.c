#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void CODE_WARRIORS_INFO();
void BOARD();
void delay(float t);


void PVP_CHOICE(char *p1, char *p2);      //player vs. player choice
void PVC_CHOICE(char *h, int randmove);  //player vs. computer choice

int CHECK_WIN();

int COMPUTER_MOVE (int i, int randmove);


char move[3][3];


int main()
{
                        //showing the profile
    delay(1.8);
    system("cls");


    char p_again;  //controls the loop & players introduction

    while(1)
    {
        int i, j, k=49;
        for(i=0; i<3; i++)  //assigning values in the box
            for(j=0; j<3; j++)
            {
                move[i][j]=k;
                k++;
            }
        CODE_WARRIORS_INFO();

        char against;
        if(p_again!='y')  //input will be asked first time
        {
            delay(1.2);
            printf("\n* Whom do you want to play against?\n\n");
            delay(0.8);
            printf("Press-\t1.Against computer\n\n");
            delay(0.5);
            printf("\t2.Against human.\n\n");
            delay(0.5);
            printf("Select- ");
            fflush(stdin);
            scanf("%c", &against);
            fflush(stdin);
            printf("\n");
        }

        if(against-48==1)
        {
           char p[8];  //name of player
           if(p_again!='y')  //input will be asked only first time
           {
               printf("* Enter your name: ");
               gets(p);
               printf("Your symbol is 'X'.\n");
               delay(0.5);
               printf("\nComputer's symbol is 'O'.\n");
               delay(0.9);
           }

           int randmove;


           PVC_CHOICE (p, randmove);
        }


        else if(against-48==2)
        {
            char p1[8], p2[8];  //name of players
            if(p_again!='y')  //input will be asked only first time
            {
                printf("* Enter player-1 name: ");
                gets(p1);
                printf("%s's symbol is 'X'.\n\n", p1);
                delay(0.5);
                printf("* Enter player-2 name: ");
                gets(p2);
                printf("%s's symbol is 'O'.\n\n", p2);
                delay(.9);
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
        scanf("%c", &p_again);
        delay(0.3);

        if(p_again!='n')
            system("cls");
        else break;
    }

    printf("\n\n\t*** GAME ENDS ***\n");delay(0.5);  //end view
    printf("\t     .\a");delay(0.5);printf("  .\a");delay(0.5);
    printf("  .\a\n");delay(0.8);printf("\n");delay(0.6);

    return 0;
}

/****/

void PVC_CHOICE (char *h, int randmove)  //this function takes the input of the players & arranges other function works
{
    int p;

    while(1)
    {
        delay(0.4);
        printf("\n* Who will give first move?\n");
        delay(0.5);
        printf("* Press 1(human) or 2(computer): ");
        char ch;  //this technique prevents program crush when error is input
        fflush(stdin);
        scanf("%c", &ch);
        p=ch-48;

        if(p>2 || p<1) printf("\n**Wrong input!\a\n**Try again.\n");
        else break;
    }

    int sel;  //player's selection
    int i=0;
    while(i<9)  //the loop will give at most 9 chances
    {
        system("cls");  //this action makes a still screen
        CODE_WARRIORS_INFO();
        printf("\n##**HUMAN vs. COMPUTER\n\n");
        BOARD(); //2nd function

        int pl;
        char *name;
        if(i%2==0) pl=p;
        else pl=3-p;
        if(pl==1) name=h;
        else name="Computer";

        printf("## Player-%d: %s\n", pl, name);
        delay(0.35);

        while(1)  //the loop will assure valid choice
        {
            printf("Select a cell: ");

            if(pl==1)  //human choice
            {
                char ch;  //this technique prevents program crush when error is input
                fflush(stdin);
                scanf("%c", &ch);
                sel=ch-48;
            }
            else  //computer choice
            {
                sel=COMPUTER_MOVE(i, randmove);
                delay(0.5);
                printf("%d", sel);
                delay(0.9);
            }

            printf("\n");

            char matched=0;

            int i, j;
            for(i=0; i<3; i++)
            {
                for(j=0; j<3; j++)
                    if(move[i][j]-48==sel)
                    {
                        if(pl==1) move[i][j]='X';
                        else move[i][j]='O';
                        matched=1;
                        break;
                    }
                if(matched) break;
            }

            if(!matched)
            {
                printf("\n**Invalid move!\a\n");
                continue;
            }

            break;
        }

        if(CHECK_WIN())
        {
            system("cls");  //this action makes a still screen
           CODE_WARRIORS_INFO();
            BOARD();
            delay(0.4);
            printf("\n%c\t\a\a**## Player-%d: %s wins! ##**\n", 1, pl, name);
            delay(0.35);
            printf("\a");
            delay(0.6);
            printf("\a\a");
            break ;
        }
        else if(i==8)
        {
            system("cls");  //this action makes a still screen
            CODE_WARRIORS_INFO();
            BOARD();
            delay(0.4);
            printf("\a\n**The match is draw.\n");
            delay(0.2);
            printf("\a");
            delay(0.4);
            printf("\a");
            break ;
        }

        i++;
    }

}

void PVP_CHOICE(char *p1, char *p2)  //this function takes the input of the players & arranges other function works
{
    int p;
    while(1)  //the loop assures valid input
    {
        delay(0.4);
        printf("\n* Who will give first move?\n");
        delay(0.3);
        printf("* Press 1(player-1) or 2(player-2): ");

        char ch;  //this technique prevents program crush when error is input
        fflush(stdin);
        scanf("%c", &ch);
        p=ch-48;

        if(p>2 || p<1) printf("\n**Wrong input!\a\n**Try again.\n");
        else break;
    }

    int i=0;
    while(i<9)  //the loop will give at most 9 chances
    {
        system("cls");  //this action makes a still screen
        CODE_WARRIORS_INFO();
        printf("\n##**HUMAN vs. HUMAN\n\n");
        BOARD();  //2nd function

        int pl;
        char *name;
        if(i%2==0) pl=p;
        else pl=3-p;
        if(pl==1) name=p1;
        else name=p2;

        printf("## Player-%d: %s\n", pl, name);
        delay(0.35);

        while(1)  //the loop will assure valid choice
        {
            int sel;  //player's selection
            printf("Select a cell: ");

            char ch;  //this technique prevents program crush when error is input
            fflush(stdin);
            scanf("%c", &ch);
            sel=ch-48;

            printf("\n");

            char matched=0;

            int i, j;
            for(i=0; i<3; i++)
            {
                for(j=0; j<3; j++)
                    if(move[i][j]-48==sel)
                    {
                        if(pl==1)move[i][j]='X';
                        else move[i][j]='O';
                        matched=1;
                        break;
                    }
                if(matched) break;
            }

            if(!matched)
            {
                printf("\n**Invalid move!\a\n");
                continue;
            }

            break;
        }


        if(CHECK_WIN())
        {
            system("cls");  //this action makes a still screen
            CODE_WARRIORS_INFO();
            BOARD();
            delay(0.4);
            printf("\n%c\t\a\a**## Player-%d: %s wins! ##**\n", 1, pl, name);
            delay(0.35);
            printf("\a");
            delay(0.6);
            printf("\a\a");
            break ;
        }
        else if(i==8)
        {
            system("cls");  //this action makes a still screen
            CODE_WARRIORS_INFO();
            BOARD();
            delay(0.4);
            printf("\n\a**The match is draw.\n");
            delay(0.2);
            printf("\a");
            delay(0.4);
            printf("\a");
            break ;
        }

        i++;
    }
}

/****/

void BOARD()
{
    int i, j;
    printf("\n\n");
    for(i=0; i<3; i++)
    {
        if(i)
        {
            printf("\n  %c%c%c%c%c%c", 196,196,196,197,196,196);
            printf("%c%c%c%c%c\n", 196,197,196,196,196);
        }
        printf("  ");
        for(j=0;j<3;j++)
        {
            printf(" %c ", move[i][j]);
            if(j!=2) printf("%c", 179);
        }
    }
    printf("\n\n");
}

void CODE_WARRIORS_INFO()  //this function prints the introduction of the game
{
      printf("\t\t*** TIC TAC TOE GAME ***\n\n\n");//still image

    printf("\t\t ## DEVELOPED BY CODE WARRIORS TEAM ## \n\n");


     printf("\t\t\a\a## DEDICATES TO HONORABLE DR. AHMED WASIF REZA SIR ## \n");


    printf("\n\n\t\t ## TEAM MEMBERS :\n\n\t\t MD. MOTTAKIN RAHAT\n\t\t MD. AZHARUL ISLAM \n\t\t MD. IFTAKHER ALAM \n\n");

    return ;
}

void delay(float t)  //delays t seconds
{
    clock_t start=0;
    start=clock();

    while((clock()-start)<(t*1000));

    return ;
}

/****/

int CHECK_WIN()
{
    int i;

    for(i=0; i<3; i++)  //row & column match
    {
        if(move[i][0]==move[i][1] && move[i][0]==move[i][2]) return 1;
        if(move[0][i]==move[1][i] && move[0][i]==move[2][i]) return 1;
    }

    if(move[0][0]==move[1][1] && move[1][1]==move[2][2]) return 1;

    if(move[0][2]==move[1][1] && move[1][1]==move[2][0]) return 1;

    return 0;
}

/****/

int COMPUTER_MOVE (int i, int randmove)
{
    static int comp_sel;
    int s=1;


        if(randmove)
        {
            int sl=1;
            sl=((rand()%9)+1);

            comp_sel=sl;}

    return comp_sel;
}

