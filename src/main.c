//
// Created by pastry on 2026-11-16.
//
#include <stdio.h>
#include <stdlib.h>
#include "nodemap.h"
#include "cost.h"
#include "Dijkstra_pathfinding.h"

int main()
{
    // Åbner tekstfilen med griddet
    FILE *textfile = fopen("input.txt", "r");

    if (textfile == NULL)
    {
        printf("Kunne ikke åbne filen\n");
        return 1;
    }

    // Indlæser griddet
    int cellSize, rows, cols;
    Cell **grid = readFile(textfile, &cellSize, &rows, &cols);

    fclose(textfile);
    int routeLength=0;
    // Finder den billigste rute fra (0,0) til (5,5)
    int **routeCords =Dijkstra(grid, rows, cols, 1, 1, 5, 5, &routeLength);

    if (routeCords != NULL)
    {
        drawPath(grid, routeCords, cols, rows, routeLength);
    }
    else
    {
        printf("Ingen rute fundet.\n");
    }

    // Frigiver hukommelsen
    for (int i = 0; i < rows; i++)
    {
        free(grid[i]);
    }
    free(grid);

    /*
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

    // opret stormene én gang
    Storm storms[NUM_STORMS];
    createStorms(storms, grid, rows, cols);

    // kør nogle tidsskridt og print kortet hver gang
    for (int step = 0; step < 50; step++) {
        drawStorms(storms, grid, rows, cols);

        printf("Timestamp %d:\n", step);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (grid[i][j].terrain != 0) {
                    printf("#"); // land
                } else if (grid[i][j].storm < 1) {
                    printf("."); // vand
                } else {
                    int level = (int)grid[i][j].storm;
                    if (level > 9) level = 9;
                    printf("%d", level); // stormstyrke
                }
            }
            printf("\n");
        }
        printf("\n");

        moveStorms(storms, grid, rows, cols);
        // Skift timestamp
        printf("Press enter, to move to next time stamp!");
        getchar();
    }


    fclose(textfile);
*/
    return 0;
}



