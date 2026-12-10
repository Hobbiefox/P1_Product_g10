//
// Created by Bruger on 10-12-2026.
//

#ifndef P1G10SOLUTION_EXPECTED_COST_H
#define P1G10SOLUTION_EXPECTED_COST_H

void expected_cost_test();

double expected_cost(double velocity, double cell_distance, Direction dir);

double CalculateDistanceInKm(double cellDistanceInKm, Direction direction);

double CalculateTravelTime(double velocityInKmPerHour, double gridDistanceInKm);

double CalculateCo2EquivalentEmissions(double TravelTimeSeconds, double DistanceInKm);

#endif //P1G10SOLUTION_EXPECTED_COST_H
