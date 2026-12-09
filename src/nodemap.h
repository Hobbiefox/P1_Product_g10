//
// Created by pastry on 2026-11-16.
//

#ifndef HANDIN4_NODEMAP_H
#define HANDIN4_NODEMAP_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef struct {
    int terrain; //0=vand 1=jord/sten/hvad ellers der ikke kan sejles
    double cost; //samlede pris for at nå denne celle
    double storm; //Værdi af storm
    int direction; //retning skib have ved ankomst af celle
} Cell;


//Læser fra fil og danner grid ud fra denne fil plus eventuelle variable informationer som størrelsen på cellerne
Cell** readFile(FILE *textfile, int* cellSize, int *rows, int *cols);

//udregner retningen af skibet baseret på nuværende posistion og næste position, givern ok mening at lave en enum type med retninger som retur
int calculateDirection(int currentX, int currentY, int nextX, int nextY);

//beregner ekstra omkostning ved at ændre retning
double turnPenalty(int oldDirection, int newDirection);

//beregner den omkostning vejeret har f.eks. storm,vindretning,vindstyrke,vandstrømme
double weatherCost(Cell *cell);

//generere en storm på en celle
void genStorms(Cell **grid, int rows, int cols);

//Samlet evaluering af omkostning som kan bruges af Dijkstra indrager de andre cost funktioner
//Mulighvis en fordel at tilføje flere hjælpefunktioner så den ikke bliver alt for stor
double evaluateRouteCost(double time,double cost, double environmnet);

//vores pathfinding alogirthme
void Dijkstra(Cell *grid,int startX, int startY, int endX, int endY);

//finder gyldige nabo posistioner som hjælpe funktion til dijkstra
int** getNeighbours(Cell **grid, int row, int col, int rows, int cols, int *count);

//genskaber den rute dijkstra har dannet som kan bruges til drawPath functionen
void reconstructPath(Cell *grid, int endX, int endY);

//tegner den fundne rute i konsollen
void drawPath(Cell *grid);


#endif //HANDIN4_NODEMAP_H