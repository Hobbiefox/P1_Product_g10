#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "nodemap.h"
#include "cost.h"
#include "Dijkstra_pathfinding.h"

int main() {
    // Indlæser griddet
    FILE *textfile = fopen("World grid.txt", "r");
    if (textfile == NULL)
    {
        printf("kan ikke åbne filen\n");

    }

    int rows;
    int cols;
    double timeWeight;
    double moneyWeight;
    double co2Weight;
    double velocityInKmPerHour;
    double cellDistanceInKm;
    Cell **grid = readFile(textfile, &cellDistanceInKm, &rows, &cols, &timeWeight, &moneyWeight, &co2Weight, &velocityInKmPerHour);
    fclose(textfile);



    srand(time(NULL));

    Storm storms[NUM_STORMS];

    for (int test = 0; test < 10; test++)
    {
        printf(RESET"\nTest number %d\n", test + 1);

        createStorms(storms, grid, rows, cols);

        drawStorms(storms, grid, rows, cols);



            int routeLength = 0;

            int **routeCords = Dijkstra(
                grid, rows, cols,
                74, 73, 74, 140,
                &routeLength,
                velocityInKmPerHour,
                cellDistanceInKm,
                timeWeight,
                moneyWeight,
                co2Weight
            );

            if (routeCords != NULL)
            {
                double totalDistance = 0;
                double totalTime = 0;
                double totalFuel = 0;
                double totalCO2 = 0;
                double totalMoney = 0;

                for (int i = 1; i < routeLength; i++)
                {
                    int currentRow = routeCords[i-1][0];
                    int currentCol = routeCords[i-1][1];

                    int nextRow = routeCords[i][0];
                    int nextCol = routeCords[i][1];

                    Direction direction = calculateDirection(
                        currentRow, currentCol, nextRow, nextCol
                    );

                    double distance = CalculateDistanceInKm(
                        cellDistanceInKm, direction
                    );

                    double travelTime = CalculateTravelTime(
                        velocityInKmPerHour, distance
                    );

                    double fuelConsumption = calculateFuelConsumption(
                        travelTime, velocityInKmPerHour
                    );

                    fuelConsumption *= (1 + grid[nextRow][nextCol].storm * 0.5);

                    double co2 = CalculateCo2EquivalentEmissions(fuelConsumption);

                    double money = fuelConsumption * 4000;

                    totalDistance += distance;
                    totalTime += travelTime;
                    totalFuel += fuelConsumption;
                    totalCO2 += co2;
                    totalMoney += money;
                }
                /*
                printf(RESET"Route length: %d cells\n", routeLength);
                printf("Total distance: %.2f km\n", totalDistance);
                printf("Total travel time: %.2f hours\n", totalTime / 3600.0);
                printf("Total fuel consumption: %.2f ton\n", totalFuel);
                printf("Total CO2 emissions: %.2f ton\n", totalCO2);
                printf("Total cost: %.2f DKK\n", totalMoney);
                */
                drawPath(grid, routeCords, cols, rows, routeLength);
            }
            else
            {
                printf("Ingen rute fundet.\n");
            }

            for (int i = 0; i < routeLength; i++)
            {
                free(routeCords[i]);
            }
            free(routeCords);
        }

        for (int i = 0; i < rows; i++)
        {
            free(grid[i]);
        }
        free(grid);

        return 0;
    }

