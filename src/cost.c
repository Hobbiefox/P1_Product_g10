#include <stdio.h>
#include <math.h>
#include "nodemap.h"
#include "cost.h"

void expected_cost_test() {

    printf("expected cost test");

    double testVelocityKmPerHour = 16;
    double testcellDistanceKm = 10;
    Direction dir = Northwest;

    double cellCost = cost(testVelocityKmPerHour,testcellDistanceKm, dir);

    printf("\ncost er %lf",cellCost);
}

double cost(double velocityInKmPerHour, double cellDistanceInKm, Direction direction) {

    double distanceKm = CalculateDistanceInKm(cellDistanceInKm, direction);
    double travelTime = CalculateTravelTime(velocityInKmPerHour, distanceKm);
    double co2EquivalentEmissions = CalculateCo2EquivalentEmissions(travelTime, velocityInKmPerHour);

    double expected_cost; //mangler funktionen


    return travelTime;
}

double CalculateDistanceInKm(double cellDistanceInKm, Direction direction) {

    // find ud af om skibet bevæger sig skråt eller ligeud i griddet
    int diagonaldirection = 0;
    switch (direction) {
        case Northeast:
        case Northwest:
        case Southeast:
        case Southwest:
            diagonaldirection = 1;
            break;
        default:
            break;
    }

    // hvis skibet sejler lige, skal distancen være cellens længde
    // hvis det sejler skråt, skal distancen være pythagoras af to cellers længde

    if (diagonaldirection == 0) {
        return cellDistanceInKm;

    } else if (diagonaldirection == 1) {

        return sqrt(pow(cellDistanceInKm,2)+pow(cellDistanceInKm,2));
    } else {
        printf("error in CalculateDistanceInKm");

        return 0;
    }
}

double CalculateTravelTime(double velocityInKmPerHour, double distanceInKm) {

    // Udregner tiden det tager at bevæge sig en celle via formlen: distance/velocity
    // tiden er i timer
    double TravelTimeHour = distanceInKm / velocityInKmPerHour;

    // omregner det om til sekunder
    return TravelTimeHour*60*60;

}

double CalculateCo2EquivalentEmissions(double TravelTimeSeconds, double velocityInKmPerH) {

    //først finder man fuel consumption gennem formlen: P_2 = P_1 * (v_2/v_1)^3
    // her benyttes en reference fra madrid maersk

    double fuel_consumption_per_day = 125.3 * pow(velocityInKmPerH/28.89, 3);

    //laves om til fuel consumption per minute
    double fuel_consumption_per_second = fuel_consumption_per_day * (60*60*24);

    // Omregnes til fuel emission per sec
    double fuel_emission_per_sec = fuel_consumption_per_second * 3.115;

    return fuel_emission_per_sec * TravelTimeSeconds;
}

