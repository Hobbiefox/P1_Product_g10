

int** Dijkstra(Cell **grid, int rows, int cols,int startrow, int startcol,int endrow, int endcol,int *routeLength,double velocityInKmPerHour,double cellDistanceInKm,double timeWeight,double moneyWeight,double co2Weight);
int smaller_than_m1inf (double a, double b);
int** getNeighbours(Cell **grid, int row, int col, int rows, int cols, int *count);
Direction calculateDirection(int currentRow, int currentCol, int nextRow, int nextCol);