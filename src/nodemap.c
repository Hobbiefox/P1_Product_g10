//
// Created by pastry on 2026-11-16.
//

#include "nodemap.h"
#include "cost.h"


Cell** readFile(FILE *textfile, int* cellSize, int *rows, int *cols) {

    fscanf(textfile, "%d", cellSize); //læser cell size fra første heltal i tekstfilen

    *rows=0; //til at tælle rækker
    int maxCols=0; //heltal over række med flest kolonner så det er muligt også at lave grids der ikke er kvadratiske
    char line[1000]; //til at finde antal linjer i tekstfilen

    fgets(line, 1000, textfile); //fjerner resten af førsste linje med cell size altså bare \0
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
    fscanf(textfile, "%d", cellSize);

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

//genererer tilfældige storme i griddet, som også påvirker nabocellerne svagere (skal også bevæge sig rundt pr "time stamp"
void genStorms(Cell **grid, int rows, int cols) {
    for (int storm = 0; storm < 10; storm++) {
        int randrow, randcols;

        do {
            randrow = rand() % rows;
            randcols = rand() % cols;
        }   while (grid[randrow][randcols].terrain != 0);

        double strength = rand() % 10 + 1;
        grid[randrow][randcols].storm += strength;
        // spreder en svagere storm til de 8 nabofelter
        for (int rowOffset = -2; rowOffset <= 2; rowOffset++) {
            for (int colsOffset = -2; colsOffset <= 2; colsOffset++) {
                // springer selve stormfeltet over (har allerede fuld styrke)
                if (rowOffset == 0 && colsOffset == 0) continue;

                // naboens position = stormens position + forskydning
                int neighbourRow = randrow + rowOffset;
                int neighbourCol = randcols + colsOffset;

                // springer felter uden for kortet over
                if (neighbourRow < 0 || neighbourRow >= rows ||
                    neighbourCol < 0 || neighbourCol >= cols) continue;

                // Gør naboerne mindre
                grid[neighbourRow][neighbourCol].storm += ceil(strength / 2);

            }
        }

    }
}


void updateGrid(Cell **grid, int rows, int cols, double velocityInKmPerHour, double cellDistanceInKm, Direction direction){
    //køre igennem hele griddet
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            //kigger kun på vand
            if (grid[row][col].terrain == 0)
            { //bruger expected_cost functionen til at ændre værdien i cellen
                grid[row][col].cost = cost(
                    velocityInKmPerHour,
                    cellDistanceInKm,
                    direction
                );
            }
        }
    }
}

void drawPath(Cell **grid,int** routeCords, int cols, int rows) {
    //køre hele griddet igennem
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            //printer # hvis det er jord
           if (grid[row][col].terrain == 1) {
               printf("%c",'#');
           }

          //checker om en given celle er i den endelige rute og printer den med farven rød
          else if (routeCords[][]) {
              printf("\033[31m%c",' .');
          }
             //ellers printes der uden farvelægning
          else {
              printf("%c",' .');

          }
        }
        printf("\n");

    }

    printf("\033[31mThis is RED text\n");
    printf("\033[32mThis is GREEN text\n");
    printf("\033[33mThis is YELLOW text\n");
    printf("\033[34mThis is BLUE text\n");
    printf("\033[35mThis is PURPLE text\n");
    printf("\033[36mThis is CYAN text\n");
    printf("\033[0mThis is the default colour\n");
}
