//
// Created by Bruger on 10-12-2026.
//

#ifndef P1G10SOLUTION_EXPECTED_COST_H
#define P1G10SOLUTION_EXPECTED_COST_H

void expected_cost_test();

double cost(double velocityInKmPerHour, double cellDistanceInKm, Direction direction, double storm, double timeWeight, double moneyWeight, double co2Weight);

double CalculateDistanceInKm(double cellDistanceInKm, Direction direction);

double CalculateTravelTime(double velocityInKmPerHour, double gridDistanceInKm);

double CalculateCo2EquivalentEmissions(double fuelConsumption);

double calculateFuelConsumption(double travelTimeSeconds, double velocityInKmPerH);

#endif //P1G10SOLUTION_EXPECTED_COST_H
