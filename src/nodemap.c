//
// Created by pastry on 2026-11-16.
//

#include "nodemap.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>


Cell** readFile(FILE *textfile, int* cellSize) {

    fscanf(textfile, "%d", cellSize); //læser cell size fra første heltal i tekstfilen

    int rows=0; //til at tælle rækker
    int maxCols=0; //heltal over række med flest kolonner så det er muligt også at lave grids der ikke er kvadratiske
    char line[100]; //til at finde antal linjer i tekstfilen

    fgets(line, 100, textfile); //fjerner resten af førsste linje med cell size altså bare \0
    while (fgets(line, 100, textfile)!=NULL) {
        rows+=1; //tilføjer 1 til række tælleren for hver linje der eksistere i filen efter cellsize

        int cols=0; //til at tælle antal kolonner i en række
        for (int i=0; line[i]!='\0'; i++){ //gøre gennem hver linje intil sidste plads{
            if (line[i]=='0'||line[i]=='1') {
                cols+=1;//tæller 1 op på antal kolonner i rækken hvis det er et 0 eller 1 tal.
            }
        }
        if (cols>maxCols) {
            maxCols=cols; //sætter maxCols til antallet af kolloner i den række hvor der er flest
        }
    }

    //laver plads til alle rækker i hukommelsen
    Cell **grid=malloc(sizeof(Cell*) * rows);
    for (int i=0; i<rows; i++) {
        //opretter plads til max antal kolonner i hver række
        grid[i]=malloc(sizeof(Cell) * maxCols);
    }
    //function til at gå tilbage til starten af filen
    rewind(textfile);
    //springer cellSize over
    fscanf(textfile, "%d", cellSize);

    //forløkke som går igennem hvor række og hver kolonne i hver række
    for (int i=0; i<rows; i++) {
        for (int j=0; j<maxCols; j++) {
            //ligger værdien fra textfilen ind under terrain af cellen
            fscanf(textfile, "%d", &grid[i][j].terrain);
            //sætter værdierne fra de andre elementer af cellen til standart som kan ændres sneere i andre funktioner
            grid[i][j].shipHere=0;
            grid[i][j].direction=0;
            grid[i][j].cost=1;

            //midlertidige print funktioner for at kunne se effekten
            printf("%d ",grid[i][j].terrain);
            printf("%.1lf ",grid[i][j].cost);
        }
        printf("\n");
    }

    }




