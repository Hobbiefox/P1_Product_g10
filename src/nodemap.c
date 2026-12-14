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

        // uden for kortet eller på land?
        if (newRow < 0 || newRow >= rows ||
            newCol < 0 || newCol >= cols ||
            grid[newRow][newCol].terrain != 0) {
            // blokeret: vælg en ny tilfældig retning (ikke 0,0) og bliv stående dette skridt
            do {
                storms[i].moveRow = rand() % 3 - 1;
                storms[i].moveCol = rand() % 3 - 1;
            } while (storms[i].moveRow == 0 && storms[i].moveCol == 0);
            } else {
                // vejen er fri: flyt stormen
                storms[i].row = newRow;
                storms[i].col = newCol;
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

void drawPath(Cell **grid,int** routeCords, int cols, int rows, int routeLength) {
    //køre hele griddet igennem
    for (int row = 0; row < rows; row++)
    {
        for (int col = 0; col < cols; col++)
        {
            //printer # hvis det er jord
           if (grid[row][col].terrain == 1) {
               printf("\033[0m#");
           }
           else {
               int isRoute = 0;

               // Tjekker om cellens koordinater findes i ruten
               for (int i = 0; i < routeLength; i++)
               {
                   if (routeCords[i][0] == row &&
                       routeCords[i][1] == col)
                   {
                       isRoute = 1;
                       break;
                   }
               }
               if (isRoute==1) {
                   printf("\033[31m.");
               }
               else {
                   printf("\033[0m.");
               }
           }

          }

        printf("\033[0m\n");

    }

    printf("\033[31mThis is RED text\n");
    printf("\033[32mThis is GREEN text\n");
    printf("\033[33mThis is YELLOW text\n");
    printf("\033[34mThis is BLUE text\n");
    printf("\033[35mThis is PURPLE text\n");
    printf("\033[36mThis is CYAN text\n");
    printf("\033[0mThis is the default colour\n");
}
