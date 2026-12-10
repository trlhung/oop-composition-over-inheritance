// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Inheritance-based Design)

#include "inheritance_design.hpp"

// ============
// BUS
// ===========
double BusTrip::calculatePassengerFare() {
    return 0;
}

double BusPriorityTrip::calculateCitySubsidy() {
    return 0;
}

double BusStudentTrip::calculateCitySubsidy() {
    return 3000;
}

double BusAdultTrip::calculateCitySubsidy() {
    return 7000;
}

// ==========
// MRT
// ==========
MrtTrip::MrtTrip(int from, int to, double baseRouteFare) : 
    fromStation(from), toStation(to), baseRouteFare(baseRouteFare) {}

double MrtTrip::estimateRouteFare() {
    if (fromStation < toStation) {
        return (toStation - fromStation) * baseRouteFare;
    }
    return (fromStation - toStation) * baseRouteFare;
}

double MrtPriorityTrip::calculatePassengerFare() {
    return 0;
}

double MrtPriorityTrip::calculateCitySubsidy() {
    return estimateRouteFare();
}

double MrtStudentTrip::calculatePassengerFare() {
    return estimateRouteFare() * 0.5;
}

double MrtStudentTrip::calculateCitySubsidy() {
    return estimateRouteFare() * 0.5;
}

double MrtAdultTrip::calculatePassengerFare() {
    return estimateRouteFare();
}

double MrtAdultTrip::calculateCitySubsidy() {
    return 0;
}