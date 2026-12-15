//
// Created by pastry on 2026-11-16.
//

#ifndef HANDIN4_NODEMAP_H
#define HANDIN4_NODEMAP_H

// Colors
#define LAND_BG   "\033[42;32m"    // grøn baggrund, grøn tekst
#define WATER_BG  "\033[44;34m"    // blå baggrund, blå tekst
#define STORM_BG  "\033[103;30m"   // gul baggrund, sort tal
#define ROUTE_BG  "\033[41;37m"    // rød baggrund
#define RESET "\033[0m" //Nulstiller

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

typedef enum {
    North=0, Northeast=45, East=90, Southeast=135, South=180, Southwest=225, West=270, Northwest=315
} Direction;

typedef struct {
    int terrain; //0=vand 1=jord/sten/hvad ellers der ikke kan sejles
    double cost; //samlede pris for at nå denne celle
    double storm; //Værdi af storm
    Direction shipDirection; //retning skib have ved ankomst af celle
} Cell;

#define NUM_STORMS 20
typedef struct {
    int row; // Stormens centrum
    int col;
    double strength;
    int moveRow; // Hvor meget stormen flytter sig pr timestamp
    int moveCol;
}Storm;

Cell** readFile(FILE *textfile, double* cellSize, int *rows, int *cols, double *timeWeight, double *moneyWeight,
    double *co2Weight, double* velocity);


void createStorms(Storm storms[], Cell **grid, int rows, int cols);

void drawStorms(Storm storms[], Cell **grid, int rows, int cols);

//tegner den fundne rute i konsollen
void drawPath(Cell **grid, int **routeCords, int cols, int rows, int routeLength);



#endif //HANDIN4_NODEMAP_H