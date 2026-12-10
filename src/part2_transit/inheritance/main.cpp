// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Inheritance-based Demo Driver)

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "inheritance_design.hpp"

struct TripEntry {
    std::string label;
    std::unique_ptr<TransitTrip> trip;
};

int main() {
    std::cout << "=================================================================\n";
    std::cout << "  Student : Tran Le Hung\n";
    std::cout << "  MSSV    : 25120332\n";
    std::cout << "  Demo    : HCMC Public Transit Fare & Subsidy (Inheritance)\n";
    std::cout << "=================================================================\n\n";

    // Demo trips covering all 6 concrete leaf subclasses (2 modes x 3 citizen groups)
    // MRT unit fare per station: 5,000 VND (testing both from < to and from > to)
    std::vector<TripEntry> trips;
    trips.push_back({"Bus - Priority (Group i)",      std::make_unique<BusPriorityTrip>()});
    trips.push_back({"Bus - Student  (Group ii)",     std::make_unique<BusStudentTrip>()});
    trips.push_back({"Bus - Adult    (Group iii)",    std::make_unique<BusAdultTrip>()});
    trips.push_back({"MRT - Priority (St. 1 -> 4)",   std::make_unique<MrtPriorityTrip>(1, 4, 5000.0)});
    trips.push_back({"MRT - Student  (St. 6 -> 2)",   std::make_unique<MrtStudentTrip>(6, 2, 5000.0)});
    trips.push_back({"MRT - Adult    (St. 2 -> 5)",   std::make_unique<MrtAdultTrip>(2, 5, 5000.0)});

    std::cout << std::left << std::setw(32) << "Trip Type"
              << std::right << std::setw(16) << "Passenger (VND)"
              << std::setw(17) << "Subsidy (VND)" << "\n";
    std::cout << "-----------------------------------------------------------------\n";

    double totalPassengerFare = 0.0;
    double totalCitySubsidy = 0.0;

    std::cout << std::fixed << std::setprecision(0);
    for (const auto& entry : trips) {
        double passengerFare = entry.trip->calculatePassengerFare();
        double citySubsidy = entry.trip->calculateCitySubsidy();
        totalPassengerFare += passengerFare;
        totalCitySubsidy += citySubsidy;

        std::cout << std::left << std::setw(32) << entry.label
                  << std::right << std::setw(16) << passengerFare
                  << std::setw(17) << citySubsidy << "\n";
    }

    std::cout << "-----------------------------------------------------------------\n";
    std::cout << std::left << std::setw(32) << "TOTAL SETTLEMENT"
              << std::right << std::setw(16) << totalPassengerFare
              << std::setw(17) << totalCitySubsidy << "\n";
    std::cout << "=================================================================\n";

    return 0;
}
