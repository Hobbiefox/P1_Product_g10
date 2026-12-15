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
    // Indlæser griddet
    FILE *textfile = fopen("Indian Ocean grid2.txt", "r");

    if (textfile == NULL)
    {
        printf("kan ikke åbne filen\n");
    }

    int cellSize, rows, cols;
    Cell **grid = readFile(textfile, &cellSize, &rows, &cols);
    fclose(textfile);


    // Tænker at lave det som input fra tekstfilen
    double timeWeight = 0.2;
    double moneyWeight = 0.3;
    double co2Weight = 0.5;
    double velocityInKmPerHour = 16;
    double cellDistanceInKm = cellSize;


    Storm storms[NUM_STORMS];
    createStorms(storms, grid, rows, cols);

    drawStorms(storms, grid, rows, cols);

    int routeLength = 0;

    int **routeCords = Dijkstra(
        grid, rows, cols,
        22, 78, 93, 298,
        &routeLength,
        velocityInKmPerHour,
        cellDistanceInKm,
        timeWeight,
        moneyWeight,
        co2Weight
    );
    printf("Rows: %d\n", rows);
    printf("Cols: %d\n", cols);
    printf("Cell size: %d\n", cellSize);
    printf("%d",grid[22][78].terrain);
    printf("%d", grid[93][298].terrain);


    if (routeCords != NULL)
    {
        drawPath(grid, routeCords, cols, rows, routeLength);
    }
    else
    {
        printf("Ingen rute fundet.\n");
    }

    for (int i = 0; i < routeLength; i++)
    {
        free(routeCords[i]);
    }
    free(routeCords);

    for (int i = 0; i < rows; i++)
    {
        free(grid[i]);
    }
    free(grid);


    return 0;
}



