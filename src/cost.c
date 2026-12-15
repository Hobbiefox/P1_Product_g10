#include <stdio.h>
#include <math.h>
#include "nodemap.h"
#include "cost.h"


double cost(double velocityInKmPerHour, double cellDistanceInKm, Direction direction, double storm, double timeWeight, double moneyWeight, double co2Weight) {
    // Beregner distancen
    double distanceKm = CalculateDistanceInKm(cellDistanceInKm, direction);

    // Beregner rejsetiden i sekunder
    double travelTime = CalculateTravelTime(velocityInKmPerHour, distanceKm);

    // Beregner brændstofforbruget i Ton
    double fuelConsumption = calculateFuelConsumption(travelTime, velocityInKmPerHour);

    // Stormen øger brændstofforbruget skal finde en faktor
    fuelConsumption = fuelConsumption * (1 + storm * 0.5);

    // Beregner CO2-udledningen i (enhed=??)
    double co2EquivalentEmissions = CalculateCo2EquivalentEmissions(fuelConsumption);

    // Beregner økonomiske omkostninger ud fra brændstofforbruget (mangler værdi for dette)
    double fuelPriceKronerPerTon = 2979;
    double moneyCost = fuelConsumption * fuelPriceKronerPerTon;

    // objective scaling (er lidt usikker på tallene, tænker vi kan finde en aktuel rejse for et skib med daten og scalere dem så de svarer til 1 alle og bruge disse tal her)
    double scaledTime = travelTime / 3600.0;
    double scaledMoney = moneyCost / 1000.0;
    double scaledCO2 = co2EquivalentEmissions / 1.0;

    // Beregner den samlede vægtede omkostning
    double totalCost =(timeWeight * scaledTime) + (moneyWeight * scaledMoney) + (co2Weight * scaledCO2);

    return totalCost;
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

double CalculateCo2EquivalentEmissions(double fuelConsumption)
{
    return fuelConsumption * 3.115;
}

double calculateFuelConsumption(double travelTimeSeconds, double velocityInKmPerH) {
    //brændstof forbrug på 1 dag
    double fuel_consumption_per_day = 125.3 * pow(velocityInKmPerH / 28.89, 3);

    // Omregner fra ton pr. døgn til ton pr. sekund
    double fuel_consumption_per_second = fuel_consumption_per_day / (60.0 * 60.0 * 24.0);

    // Samlet brændstofforbrug i ton
    return fuel_consumption_per_second * travelTimeSeconds;
}
