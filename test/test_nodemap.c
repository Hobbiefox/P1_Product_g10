#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#include "nodemap.h"
#include "cost.h"
#include "Dijkstra_pathfinding.h"

#define NUM_TESTS 10
#define NUM_CONFIGS 4

typedef struct {
    double distance;
    double time;
    double money;
    double co2;
} Result;

double mean(double values[], int n)
{
    double sum = 0;

    for (int i = 0; i < n; i++)
        sum += values[i];

    return sum / n;
}

double standardDeviation(double values[], int n)
{
    double avg = mean(values, n);
    double sum = 0;

    for (int i = 0; i < n; i++)
        sum += (values[i] - avg) * (values[i] - avg);

    return sqrt(sum / (n - 1));
}

Result calculateRouteResult(
    Cell **grid,
    int **routeCords,
    int routeLength,
    double velocityInKmPerHour,
    double cellDistanceInKm)
{
    Result result = {0, 0, 0, 0};

    for (int i = 1; i < routeLength; i++)
    {
        int currentRow = routeCords[i - 1][0];
        int currentCol = routeCords[i - 1][1];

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

        fuelConsumption *=
            (1 + grid[nextRow][nextCol].storm * 0.5);

        double co2 = CalculateCo2EquivalentEmissions(
            fuelConsumption
        );
        double fuelPriceKronerPerTon = 2979;
        double money = fuelConsumption * fuelPriceKronerPerTon;

        result.distance += distance;
        result.time += travelTime;
        result.co2 += co2;
        result.money += money;
    }

    return result;
}

void freeRoute(int **routeCords, int routeLength)
{
    if (routeCords == NULL)
        return;

    for (int i = 0; i < routeLength; i++)
        free(routeCords[i]);

    free(routeCords);
}

int main()
{
    FILE *textfile = fopen("World grid.txt", "r");

    if (textfile == NULL)
    {
        printf("Kan ikke aabne filen\n");
        return 1;
    }

    int rows;
    int cols;

    double timeWeight;
    double moneyWeight;
    double co2Weight;

    double velocityInKmPerHour;
    double cellDistanceInKm;

    Cell **grid = readFile(
        textfile,
        &cellDistanceInKm,
        &rows,
        &cols,
        &timeWeight,
        &moneyWeight,
        &co2Weight,
        &velocityInKmPerHour
    );

    fclose(textfile);

    if (grid == NULL)
    {
        printf("Kunne ikke indlaese grid\n");
        return 1;
    }

    srand(time(NULL));

    double weights[NUM_CONFIGS][3] = {
        {1, 0, 0},
        {1, 20, 1},
        {1, 1, 20},
        {10, 1, 1}
    };

    const char *names[NUM_CONFIGS] = {
        "Baseline",
        "Money",
        "CO2",
        "All three"
    };

    Result results[NUM_CONFIGS][NUM_TESTS] = {0};

    for (int test = 0; test < NUM_TESTS; test++)
    {
        printf("\n====================================\n");
        printf("TEST %d/%d\n", test + 1, NUM_TESTS);
        printf("====================================\n");

        // Nulstil storme
        for (int row = 0; row < rows; row++)
        {
            for (int col = 0; col < cols; col++)
            {
                grid[row][col].storm = 0;
            }
        }

        // Generer nye storme
        Storm storms[NUM_STORMS];

        createStorms(storms, grid, rows, cols);
        drawStorms(storms, grid, rows, cols);

        // Test alle fire vaegtninger med samme storme
        for (int config = 0; config < NUM_CONFIGS; config++)
        {
            int routeLength = 0;

            int **routeCords = Dijkstra(
                grid,
                rows,
                cols,
                74, 73, 74, 136,
                &routeLength,
                velocityInKmPerHour,
                cellDistanceInKm,
                weights[config][0],
                weights[config][1],
                weights[config][2]
            );

            if (routeCords != NULL)
            {
                results[config][test] = calculateRouteResult(
                    grid,
                    routeCords,
                    routeLength,
                    velocityInKmPerHour,
                    cellDistanceInKm
                );

                printf("\n%s\n", names[config]);

                printf("Distance: %.2f km\n",
                       results[config][test].distance);

                printf("Time: %.2f hours\n",
                       results[config][test].time / 3600.0);

                printf("Money: %.2f DKK\n",
                       results[config][test].money);

                printf("CO2: %.2f ton\n",
                       results[config][test].co2);

                freeRoute(routeCords, routeLength);
            }
            else
            {
                printf("%s: Ingen rute fundet\n",
                       names[config]);

                for (int row = 0; row < rows; row++)
                    free(grid[row]);

                free(grid);
                return 1;
            }
        }
    }

    printf("\n\n====================================\n");
    printf("FINAL RESULTS - 10 TESTS\n");
    printf("====================================\n");

    for (int config = 0; config < NUM_CONFIGS; config++)
    {
        double distances[NUM_TESTS];
        double times[NUM_TESTS];
        double monies[NUM_TESTS];
        double emissions[NUM_TESTS];

        for (int test = 0; test < NUM_TESTS; test++)
        {
            distances[test] = results[config][test].distance;
            times[test] = results[config][test].time / 3600.0;
            monies[test] = results[config][test].money;
            emissions[test] = results[config][test].co2;
        }

        printf("\n%s\n", names[config]);

        printf("Distance: %.2f +/- %.2f km\n",
               mean(distances, NUM_TESTS),
               standardDeviation(distances, NUM_TESTS));

        printf("Time: %.2f +/- %.2f hours\n",
               mean(times, NUM_TESTS),
               standardDeviation(times, NUM_TESTS));

        printf("Money: %.2f +/- %.2f DKK\n",
               mean(monies, NUM_TESTS),
               standardDeviation(monies, NUM_TESTS));

        printf("CO2: %.2f +/- %.2f ton\n",
               mean(emissions, NUM_TESTS),
               standardDeviation(emissions, NUM_TESTS));
    }

    for (int i = 0; i < rows; i++)
        free(grid[i]);

    free(grid);

    return 0;
}