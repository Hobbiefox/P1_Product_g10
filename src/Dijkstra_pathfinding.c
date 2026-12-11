#include "nodemap.h"
#include "Dijkstra_pathfinding.h"

void Dijkstra(Cell *grid,int startrow, int startcol, int endrow, int endcol) {

}



int** getNeighbours(Cell **grid, int row, int col, int rows, int cols, int *count) {

    //starter med at tælle antal naboer
    *count = 0;
    if(row - 1 >= 0 && grid[row-1][col].terrain == 0) (*count)++;
    if(row + 1 < rows && grid[row+1][col].terrain == 0) (*count)++;
    if(col - 1 >= 0 && grid[row][col-1].terrain == 0) (*count)++;
    if(col + 1 < cols && grid[row][col+1].terrain == 0) (*count)++;
    if(row - 1 >= 0 && col - 1 >= 0 && grid[row-1][col-1].terrain == 0) (*count)++;
    if(row - 1 >= 0 && col + 1 < cols && grid[row-1][col+1].terrain == 0) (*count)++;
    if(row + 1 < rows && col - 1 >= 0 && grid[row+1][col-1].terrain == 0) (*count)++;
    if(row + 1 < rows && col + 1 < cols && grid[row+1][col+1].terrain == 0) (*count)++;

    //allokere plads baseret på antal naboer
    int **neighbours = malloc(*count * sizeof(int*));
    for(int i = 0; i < *count; i++)
    {
        neighbours[i] = malloc(2 * sizeof(int));
    }
    


    int inderow=0; //inderow til at sikre at hvert koordinatsæt er på ncol placering i retur tcolpen
    // Nord nabo
    if(row - 1 >= 0 && grid[row-1][col].terrain == 0)
    {
        neighbours[inderow][0] = row - 1;
        neighbours[inderow][1] = col;
        inderow++;
    }

    // Scold nabo
    if(row + 1 < rows && grid[row+1][col].terrain == 0)
    {
        neighbours[inderow][0] = row + 1;
        neighbours[inderow][1] = col;
        inderow++;
    }

    // Vest nabo
    if(col - 1 >= 0 && grid[row][col-1].terrain == 0)
    {
        neighbours[inderow][0] = row;
        neighbours[inderow][1] = col - 1;
        inderow++;
    }

    // Øst nabo
    if(col + 1 < cols && grid[row][col+1].terrain == 0)
    {
        neighbours[inderow][0] = row;
        neighbours[inderow][1] = col + 1;
        inderow++;
    }

    // Nordvest nabo
    if(row - 1 >= 0 && col - 1 >= 0 && grid[row-1][col-1].terrain == 0)
    {
        neighbours[inderow][0] = row - 1;
        neighbours[inderow][1] = col - 1;
        inderow++;
    }

    // Nordøst  nabo
    if(row - 1 >= 0 && col + 1 < cols && grid[row-1][col+1].terrain == 0)
    {
        neighbours[inderow][0] = row - 1;
        neighbours[inderow][1] = col + 1;
        inderow++;
    }

    // scoldvest nabo
    if(row + 1 < rows && col - 1 >= 0 && grid[row+1][col-1].terrain == 0)
    {
        neighbours[inderow][0] = row + 1;
        neighbours[inderow][1] = col - 1;
        inderow++;
    }

    // Scoldøst nabo
    if(row + 1 < rows && col + 1 < cols && grid[row+1][col+1].terrain == 0)
    {
        neighbours[inderow][0] = row + 1;
        neighbours[inderow][1] = col + 1;
        inderow++;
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