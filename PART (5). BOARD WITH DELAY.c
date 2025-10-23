#include <stdio.h>
#include <stdlib.h>
#include <time.h>


void introduction();
void board();
void delay(float t);

char move[3][3];

main()

{
     delay(1);
introduction();


 int i, j, k=49;
        for(i=0; i<3; i++)  //assigning values in the box
            for(j=0; j<3; j++)
            {
                move[i][j]=k;
                k++;
           }
board();

}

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

void delay(float t)  //delays t seconds
{
    clock_t start=0;
    start=clock();

    while((clock()-start)<(t*1000));

    return ;
}

void introduction()  //this function prints the introduction of the game
{   delay(1);
    printf("\t\t*** TIC TAC TOE GAME ***\n\n\n");//still image

     delay(1);
    printf("\t\t\## DEVELOPED BY CODE WARRIORS TEAM ## \n\n");

    delay(1);
     printf("\t\t\a\a## DEDICATES TO  DR. AHMED WASIF REZA SIR ## \n");

     delay(1);
    printf("\n\n\t\t ## TEAM MEMBERS :\n\n\t\t MD. MOTTAKIN RAHAT\n\t\t MD. AZHARUL ISLAM \n\t\t MD. IFTAKHER ALAM \n\n");

    return ;
}

