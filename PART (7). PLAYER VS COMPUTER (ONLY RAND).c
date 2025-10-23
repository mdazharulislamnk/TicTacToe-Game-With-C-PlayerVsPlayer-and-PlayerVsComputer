#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void introduction();
void board();
void delay(float t);



void hvc_choice(char *h, int randmove);  //human vs. computer choice

int varification();

int Computers_Move(int i, int randmove);


char move[3][3];


int main()
{
     //showing the profile
    delay(1.8);
    system("cls");


    char pvc;  //controls the loop & players introduction

    while(1)
    {
        int i, j, k=49;
        for(i=0; i<3; i++)  //assigning values in the box
            for(j=0; j<3; j++)
            {
                move[i][j]=k;
                k++;
            }
        introduction();

        char input;
        if(pvc!='y')  //input will be asked first time
        {
            delay(1.8);
            printf("\n* Player vs Computer\n\n");
            delay(0.8);
            printf("Press-1 for play \n\n");
            delay(0.5);
            printf("Selection- ");
            fflush(stdin);
            scanf("%c", &input);
            fflush(stdin);
            printf("\n");
        }

        if(input-48==1)
        {
           char p[8];  //name of player
           if(pvc!='y')  //input will be asked only first time
           {
               printf("* Enter your name: ");
               gets(p);
               printf("Your symbol is 'X'.\n");
               delay(0.5);
               printf("\nComputer's symbol is 'O'.\n");
               delay(0.9);
           }
int randmove;


           hvc_choice(p,randmove);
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
        scanf("%c", &pvc);
        delay(0.3);

        if(pvc!='n')
            system("cls");
        else break;
    }

    printf("\n\n\t*** GAME ENDS ***\n");delay(0.5);  //end view
    printf("\t     .\a");delay(0.5);printf("  .\a");delay(0.5);
    printf("  .\a\n");delay(0.8);printf("\n");delay(0.6);

    return 0;
}

/****/

void hvc_choice(char *h, int randmove)  //this function takes the input of the players & arranges other function works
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
        introduction();
        printf("\n##**HUMAN vs. COMPUTER\n\n");
        board();  //2nd function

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
                sel=Computers_Move(i,randmove);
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

        if(varification())
        {
            system("cls");  //this action makes a still screen
            introduction();
            board();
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
            introduction();
            board();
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


/****/

void board()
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

void introduction()  //this function prints the introduction of the game
{
    printf("\t\t*** TIC TAC TOE GAME ***\n\n\n");//still image

    printf("\t\t\## DEVELOPED BY CODE WARRIORS TEAM ## \n\n");


     printf("\t\t\a\a## DEDICATES TO  DR. AHMED WASIF REZA SIR ## \n");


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

int varification()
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


int Computers_Move(int i, int randmove)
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
