

void Dijkstra(Cell *grid,int startrow, int startcol, int endrow, int endcol);
int** getNeighbours(Cell **grid, int row, int col, int rows, int cols, int *count);
Direction calculateDirection(int currentRow, int currentCol, int nextRow, int nextCol);