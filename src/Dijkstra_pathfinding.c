#include "nodemap.h"
#include "Dijkstra_pathfinding.h"

void Dijkstra(Cell *grid,int startrow, int startcol, int endrow, int endcol) {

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