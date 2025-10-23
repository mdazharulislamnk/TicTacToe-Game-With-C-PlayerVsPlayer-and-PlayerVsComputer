
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void board();


char move[3][3];

int main()

{
     int i, j, k=49;// for assigning ASCII value
        for(i=0; i<3; i++)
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
