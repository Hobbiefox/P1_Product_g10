//
// Created by pastry on 2026-11-16.
//

#include "nodemap.h"
#include "cost.h"




Cell** readFile(FILE *textfile, double* cellSize, int *rows, int *cols, double *timeWeight, double *moneyWeight,
    double *co2Weight, double *velocity) {

    fscanf(textfile, "%lf", cellSize); //læser cell size fra første heltal i tekstfilen
    fscanf(textfile, "%lf", timeWeight) ;
    fscanf(textfile, "%lf", moneyWeight) ;
    fscanf(textfile, "%lf", co2Weight) ;
    fscanf(textfile, "%lf", velocity) ;
    *rows=0; //til at tælle rækker
    int maxCols=0; //heltal over række med flest kolonner så det er muligt også at lave grids der ikke er kvadratiske
    char line[1000]; //til at finde antal linjer i tekstfilen

    fgets(line, 1000, textfile); //fjerner resten af linjen med cell size altså bare \0
    while (fgets(line, 1000, textfile)!=NULL) {
        *rows+=1; //tilføjer 1 til række tælleren for hver linje der eksistere i filen efter cellsize

        *cols=0; //til at tælle antal kolonner i en række
        for (int i=0; line[i]!='\0'; i++){ //gøre gennem hver linje intil sidste plads{
            if (line[i]=='0'||line[i]=='1') {
                *cols+=1;//tæller 1 op på antal kolonner i rækken hvis det er et 0 eller 1 tal.
            }
        }
        if (*cols>maxCols) {
            maxCols=*cols; //sætter maxCols til antallet af kolloner i den række hvor der er flest
        }
    }

    //retunere kolonner som pointere
    *cols=maxCols;

    //laver plads til alle rækker i hukommelsen
    Cell **grid=malloc(sizeof(Cell*) * *rows);
    for (int i=0; i<*rows; i++) {
        //opretter plads til max antal kolonner i hver række
        grid[i]=malloc(sizeof(Cell) * maxCols);
    }
    //function til at gå tilbage til starten af filen
    rewind(textfile);
    //springer cellSize over
    fscanf(textfile, "%lf", cellSize);
    fscanf(textfile, "%lf", timeWeight) ;
    fscanf(textfile, "%lf", moneyWeight) ;
    fscanf(textfile, "%lf", co2Weight) ;
    fscanf(textfile, "%lf", velocity) ;

    //forløkke som går igennem hvor række og hver kolonne i hver række
    for (int i=0; i<*rows; i++) {
        for (int j=0; j<maxCols; j++) {
            //ligger værdien fra textfilen ind under terrain af cellen
            fscanf(textfile, "%d", &grid[i][j].terrain);
            //sætter værdierne fra de andre elementer af cellen til standart som kan ændres sneere i andre funktioner
            grid[i][j].shipDirection = North;
            grid[i][j].cost = 1;
            grid[i][j].storm = 0;
        }

    }
    return grid;
    }

//genererer tilfældige storme i griddet, som også påvirker nabocellerne svagere
void createStorms(Storm storms[], Cell **grid, int rows, int cols) {
    for (int i = 0; i < NUM_STORMS; i++) {
        int randrow, randcols;

        // find en tilfældig vandcelle
        do {
            randrow = rand() % rows;
            randcols = rand() % cols;
        } while (grid[randrow][randcols].terrain != 0);

        // gem position og styrke i stormen
        storms[i].row = randrow;
        storms[i].col = randcols;
        storms[i].strength = rand() % 10 + 1;

        // vælg en tilfældig retning, men ikke 0,0 (så står den stille)
        do {
            storms[i].moveRow = rand() % 3 - 1;
            storms[i].moveCol = rand() % 3 - 1;
        } while (storms[i].moveRow == 0 && storms[i].moveCol == 0);
    }
}

//tegner stormene ind i griddet
void drawStorms(Storm storms[], Cell **grid, int rows, int cols) {
    // nulstil alle celler først
    for (int row = 0; row < rows; row++) {
        for (int col = 0; col < cols; col++) {
            grid[row][col].storm = 0;
        }
    }

    // tegn hver storm
    for (int i = 0; i < NUM_STORMS; i++) {
        for (int rowOffset = -3; rowOffset <= 3; rowOffset++) {
            for (int colsOffset = -3; colsOffset <= 3; colsOffset++) {
                // naboens position = stormens centrum + forskydning
                int neighbourRow = storms[i].row + rowOffset;
                int neighbourCol = storms[i].col + colsOffset;

                // springer felter uden for kortet over
                if (neighbourRow < 0 || neighbourRow >= rows ||
                    neighbourCol < 0 || neighbourCol >= cols) continue;

                // svagere jo længere væk fra centrum
                int distfromcenter = (abs(rowOffset) > abs(colsOffset)) ? abs(rowOffset) : abs(colsOffset);
                grid[neighbourRow][neighbourCol].storm += storms[i].strength * pow(0.75, distfromcenter);
            }
        }
    }
}

//flytter hver storm ét skridt i sin retning
void moveStorms(Storm storms[], Cell **grid, int rows, int cols) {
    for (int i = 0; i < NUM_STORMS; i++) {
        // hvor stormen vil hen
        int newRow = storms[i].row + storms[i].moveRow;
        int newCol = storms[i].col + storms[i].moveCol;

        // uden for kortet eller på land
        if (newRow < 0 || newRow >= rows ||
            newCol < 0 || newCol >= cols ||
            grid[newRow][newCol].terrain != 0) {
            // vælg en ny tilfældig retning
            do {
                storms[i].moveRow = rand() % 3 - 1;
                storms[i].moveCol = rand() % 3 - 1;
            } while (storms[i].moveRow == 0 && storms[i].moveCol == 0);
            } else {
                // flyt stormen
                storms[i].row = newRow;
                storms[i].col = newCol;
            }
    }
}



void drawPath(Cell **grid, int **routeCords, int cols, int rows, int routeLength)
{
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            if (grid[row][col].terrain == 1)
            {
                printf(LAND_BG"#");
            }
            else
            {
                int isRoute = 0;

                for (int i = 0; i < routeLength; i++)
                {
                    if (routeCords[i][0] == row &&
                        routeCords[i][1] == col)
                    {
                        isRoute = 1;
                        break;
                    }
                }

                if (grid[row][col].storm >= 1)
                {
                    int level = (int)grid[row][col].storm;

                    if (level > 9)
                        level = 9;

                    if (isRoute == 1)
                    {
                        printf(ROUTE_BG"%d", level);
                    }
                    else
                    {
                        printf(STORM_BG"%d", level);
                    }
                }
                else
                {
                    if (isRoute == 1)
                    {
                        printf(ROUTE_BG".");
                    }
                    else
                    {
                        printf(WATER_BG".");
                    }
                }
            }
        }

        printf(RESET"\n");
    }
}

