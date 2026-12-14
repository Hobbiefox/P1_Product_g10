//
// Created by pastry on 2026-11-16.
//
#include <stdio.h>
#include <stdlib.h>
#include "nodemap.h"
#include "expected_cost.h"
#include "Dijkstra_pathfinding.h"

int main()
{
    //dette er en test af expected cost funktionen fra main filen.
    int test_expected_cost = 0;

    if (test_expected_cost==1) {
        expected_cost_test();
        return 0;
    }

    srand(time(NULL));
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

    // Den nedstående kode kalder på stormfunktionen og printer et kort til visualisering
    genStorms(grid, rows, cols);
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (grid[i][j].terrain != 0) {
                printf("#"); // land
            } else if (grid[i][j].storm == 0) {
                printf("."); // vand
            } else {
                int level = (int)grid[i][j].storm;
                if (level > 9) level = 9;
                printf("%d", level); // stormstyrke
            }
        }
        printf("\n");
    }
    int **neighbours = getNeighbours(grid, 3, 0, rows, cols, &count);

    for(int i = 0; i < count; i++)
    {
        printf("%d %d\n",neighbours[i][0],neighbours[i][1]);
    }


    fclose(textfile);

    return 0;
}



