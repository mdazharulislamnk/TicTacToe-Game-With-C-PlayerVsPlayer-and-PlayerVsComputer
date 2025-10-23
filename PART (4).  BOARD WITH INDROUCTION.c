#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void introduction();
void board();
char move[3][3];

main()

{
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

void introduction()  //this function prints the introduction of the game
{
    printf("\t\t*** TIC TAC TOE GAME ***\n\n\n");  //still image

    printf("\t\t## DEVELOPED BY CODE WARRIORS TEAM ## \n\n");

     printf("\t\t## DEDICATES TO  DR. AHMED WASIF REZA SIR ## \n");

    printf("\n\n\t\t ## TEAM MEMBERS :\n\n\t\t MD. MOTTAKIN RAHAT\n\t\t MD. AZHARUL ISLAM \n\t\t MD. IFTAKHER ALAM \n\n");

    return ;
}
