//
// Created by pastry on 2026-11-16.
//
#include <stdio.h>
#include <stdlib.h>
#include "nodemap.h"

int main()
{
    int cols;
    int rows;
    int count;
    FILE *textfile=fopen("Indian Ocean grid2.txt","r");
    if(textfile==NULL) {
        printf("Error opening file");
        exit(EXIT_FAILURE);
    }
    int cellSize;
    Cell** grid =readFile(textfile,&cellSize,&rows,&cols);
    int **neighbours = getNeighbours(grid, 3, 0, rows, cols, &count);

    for(int i = 0; i < count; i++)
    {
        printf("%d %d\n",neighbours[i][0],neighbours[i][1]);
    }


    fclose(textfile);

    return 0;
}
