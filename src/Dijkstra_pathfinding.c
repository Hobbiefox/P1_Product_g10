#include "nodemap.h"
#include "Dijkstra_pathfinding.h"
#include "cost.h"

int** Dijkstra(Cell **grid, int rows, int cols,
               int startrow, int startcol,
               int endrow, int endcol,
               int *routeLength,
               double velocityInKmPerHour,
               double cellDistanceInKm,
               double timeWeight,
               double moneyWeight,
               double co2Weight) {
    //gemmer den billigste samlede omkosting fra start til celle
    double totalCost[rows][cols];
    //gemmer om cellen er blevet undersøgt
    int explored[rows][cols];
    //gemmer koordinaterne fra den tidligere celle
    int previousRow[rows][cols];
    int previousCol[rows][cols];


    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            //kunne nok godt have lagt dette ind under cell structen
            totalCost[row][col] = -1;
            explored[row][col] = 0;
            previousRow[row][col] = -1;
            previousCol[row][col] = -1;
        }
    }

    // første cellle har en cost  på 0
    totalCost[startrow][startcol] = 0;

    for (int step = 0; step < rows * cols; step++)
    {
        int closestRow = -1;
        int closestCol = -1;
        double shortest = -1;

        // Finder den ikke undersøgte celle med lavest distance
        for (int row = 0; row < rows; row++)
        {
            for (int col = 0; col < cols; col++)
            {
                if (explored[row][col] == 0 &&
                    smaller_than_m1inf(totalCost[row][col], shortest))
                {
                    shortest = totalCost[row][col];
                    closestRow = row;
                    closestCol = col;
                }
            }
        }

        // hvis der ikke er flere celler
        if (closestRow == -1) {
            break;
        }

        // Markere cellen som undersøgt
        explored[closestRow][closestCol] = 1;

        // Stop hvis vi har nået destinationen
        if (closestRow == endrow && closestCol == endcol) {
            break;
        }
        //bruger getNeighbors funktion til at finde naboer
        int count = 0;
        int **neighbours = getNeighbours(grid,closestRow,closestCol,rows,cols,&count);

        //går naboer igennem
        for (int i = 0; i < count; i++)
        {
            int nextRow = neighbours[i][0];
            int nextCol = neighbours[i][1];

            // Spring allerede undersøgte celler over
            if (explored[nextRow][nextCol] == 1) {
                continue;
            }

            // Finder retningen til naboen
            Direction direction = calculateDirection(closestRow, closestCol, nextRow, nextCol);
            double movementCost = cost(velocityInKmPerHour,cellDistanceInKm,direction,grid[nextRow][nextCol].storm,timeWeight,moneyWeight,co2Weight);

            // Beregner den samlede omkostning
            double newCost = totalCost[closestRow][closestCol] + movementCost;

            // Opdater hvis vi har fundet en billigere rute
            if (smaller_than_m1inf(newCost, totalCost[nextRow][nextCol]))
            {
                totalCost[nextRow][nextCol] = newCost;
                previousRow[nextRow][nextCol] = closestRow;
                previousCol[nextRow][nextCol] = closestCol;
            }
        }

    }

    // Hvis ingen rute blev fundet
    if (totalCost[endrow][endcol] == -1)
    {
        *routeLength = 0;
        return NULL;
    }

    // Tæl antallet af celler i ruten
    *routeLength = 0;

    int row = endrow;
    int col = endcol;

    while (row != -1 && col != -1)
    {
        (*routeLength)++;

        int oldRow = row;
        int oldCol = col;

        row = previousRow[oldRow][oldCol];
        col = previousCol[oldRow][oldCol];
    }

    // Alloker plads til rutens koordinater
    int **routeCords = malloc(*routeLength * sizeof(int *));

    for (int i = 0; i < *routeLength; i++)
    {
        routeCords[i] = malloc(2 * sizeof(int));
    }

    // Gem koordinaterne fra start til slut
    row = endrow;
    col = endcol;

    for (int i = *routeLength - 1; i >= 0; i--)
    {
        routeCords[i][0] = row;
        routeCords[i][1] = col;

        int oldRow = row;
        int oldCol = col;

        row = previousRow[oldRow][oldCol];
        col = previousCol[oldRow][oldCol];
    }

    // Returner ruten
    return routeCords;
}

int smaller_than_m1inf (double a, double b) //equivalent to the "smaller than" operator, except that -1 is treated as infinity.
{
    if (a == -1)
    {
        return 0;
    }
    if (b == -1)
    {
        return 1;
    }
    return a < b;
}

int** getNeighbours(Cell **grid, int row, int col, int rows, int cols, int *count) {
    // Starter med at tælle antallet af gyldige naboer
    *count = 0;
    if(row - 1 >= 0 && grid[row-1][col].terrain == 0) (*count)++;
    if(row + 1 < rows && grid[row+1][col].terrain == 0) (*count)++;
    if(col - 1 >= 0 && grid[row][col-1].terrain == 0) (*count)++;
    if(col + 1 < cols && grid[row][col+1].terrain == 0) (*count)++;
    if(row - 1 >= 0 && col - 1 >= 0 && grid[row-1][col-1].terrain == 0) (*count)++;
    if(row - 1 >= 0 && col + 1 < cols && grid[row-1][col+1].terrain == 0) (*count)++;
    if(row + 1 < rows && col - 1 >= 0 && grid[row+1][col-1].terrain == 0) (*count)++;
    if(row + 1 < rows && col + 1 < cols && grid[row+1][col+1].terrain == 0) (*count)++;

    // Allokerer plads baseret på antallet af gyldige naboer
    int **neighbours = malloc(*count * sizeof(int*));

    for(int i = 0; i < *count; i++)
    {
        neighbours[i] = malloc(2 * sizeof(int));
    }

    // Holder styr på hvilken plads det næste koordinatsæt skal gemmes på
    int indexRow = 0;

    // Nord nabo
    if(row - 1 >= 0 && grid[row-1][col].terrain == 0)
    {
        neighbours[indexRow][0] = row - 1;
        neighbours[indexRow][1] = col;
        indexRow++;
    }

    // Syd nabo
    if(row + 1 < rows && grid[row+1][col].terrain == 0)
    {
        neighbours[indexRow][0] = row + 1;
        neighbours[indexRow][1] = col;
        indexRow++;
    }

    // Vest nabo
    if(col - 1 >= 0 && grid[row][col-1].terrain == 0)
    {
        neighbours[indexRow][0] = row;
        neighbours[indexRow][1] = col - 1;
        indexRow++;
    }

    // Øst nabo
    if(col + 1 < cols && grid[row][col+1].terrain == 0)
    {
        neighbours[indexRow][0] = row;
        neighbours[indexRow][1] = col + 1;
        indexRow++;
    }

    // Nordvest nabo
    if(row - 1 >= 0 && col - 1 >= 0 && grid[row-1][col-1].terrain == 0)
    {
        neighbours[indexRow][0] = row - 1;
        neighbours[indexRow][1] = col - 1;
        indexRow++;
    }

    // Nordøst nabo
    if(row - 1 >= 0 && col + 1 < cols && grid[row-1][col+1].terrain == 0)
    {
        neighbours[indexRow][0] = row - 1;
        neighbours[indexRow][1] = col + 1;
        indexRow++;
    }

    // Sydvest nabo
    if(row + 1 < rows && col - 1 >= 0 && grid[row+1][col-1].terrain == 0)
    {
        neighbours[indexRow][0] = row + 1;
        neighbours[indexRow][1] = col - 1;
        indexRow++;
    }

    // Sydøst nabo
    if(row + 1 < rows && col + 1 < cols && grid[row+1][col+1].terrain == 0)
    {
        neighbours[indexRow][0] = row + 1;
        neighbours[indexRow][1] = col + 1;
        indexRow++;
    }

    return neighbours;
}

 Direction calculateDirection(int currentRow, int currentCol, int nextRow, int nextCol) {
    //laver et if statement til hver retning og retunere den hvis sand.
    if(nextRow < currentRow && nextCol == currentCol)
        return North;

    if(nextRow < currentRow && nextCol > currentCol)
        return Northeast;

    if(nextRow == currentRow && nextCol > currentCol)
        return East;

    if(nextRow > currentRow && nextCol > currentCol)
        return Southeast;

    if(nextRow > currentRow && nextCol == currentCol)
        return South;

    if(nextRow > currentRow && nextCol < currentCol)
        return Southwest;

    if(nextRow == currentRow && nextCol < currentCol)
        return West;

    if(nextRow < currentRow && nextCol < currentCol)
        return Northwest;

    return North; //skal have en uden for if statement men burde aldrig bruges

}