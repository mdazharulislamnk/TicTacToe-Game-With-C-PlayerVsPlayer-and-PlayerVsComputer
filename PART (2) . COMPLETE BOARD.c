#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void board();


char move[3][3];

main()

{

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
        printf("  ");//creating space for vertical line
        for(j=0;j<3;j++)
        {
            printf(" %c ", move[i][j]);//for creating vertical line in that space

            if(j!=2) printf("%c",179);//for adjust vertical line
        }
    }
    printf("\n\n");
}
