// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Composition-based Demo Driver)

#include <iomanip>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

#include "TransitTrip.hpp"

struct DemoTripRow {
    std::string label;
    TransitTrip trip;
};

int main() {
    std::cout << "=================================================================\n";
    std::cout << "  Student : Tran Le Hung\n";
    std::cout << "  MSSV    : 25120332\n";
    std::cout << "  Demo    : HCMC Public Transit Fare & Subsidy (Composition)\n";
    std::cout << "=================================================================\n\n";

    // 1. Create 3 reusable Citizen entities (each can take multiple Bus & MRT trips)
    auto priorityCitizen = std::make_shared<Citizen>("079001", "Nguyen Van A", CitizenGroup::Priority);
    auto studentCitizen  = std::make_shared<Citizen>("079002", "Tran Thi B",   CitizenGroup::Student);
    auto adultCitizen    = std::make_shared<Citizen>("079003", "Le Van C",     CitizenGroup::Adult);

    // 2. Create Operators and City Subsidy Policies
    auto busOperator = std::make_shared<BusOperator>();
    auto busPolicy   = std::make_shared<BusFullSubsidyPolicy>();
    auto mrtPolicy   = std::make_shared<MrtPercentSubsidyPolicy>();

    // 3. Part A: Same 6 trips as Inheritance demo to verify identical settlement totals
    std::vector<DemoTripRow> trips;
    trips.push_back({"Bus - Priority (Group i)",    TransitTrip(priorityCitizen, busOperator, busPolicy)});
    trips.push_back({"Bus - Student  (Group ii)",   TransitTrip(studentCitizen,  busOperator, busPolicy)});
    trips.push_back({"Bus - Adult    (Group iii)",  TransitTrip(adultCitizen,    busOperator, busPolicy)});
    trips.push_back({"MRT - Priority (St. 1 -> 4)", TransitTrip(priorityCitizen, std::make_shared<MrtOperator>(1, 4, 5000.0), mrtPolicy)});
    trips.push_back({"MRT - Student  (St. 6 -> 2)", TransitTrip(studentCitizen,  std::make_shared<MrtOperator>(6, 2, 5000.0), mrtPolicy)});
    trips.push_back({"MRT - Adult    (St. 2 -> 5)", TransitTrip(adultCitizen,    std::make_shared<MrtOperator>(2, 5, 5000.0), mrtPolicy)});

    std::cout << "[Part A] Baseline Settlement (6 trips - identical to Inheritance demo)\n";
    std::cout << std::left << std::setw(32) << "Trip Type"
              << std::right << std::setw(16) << "Passenger (VND)"
              << std::setw(17) << "Subsidy (VND)" << "\n";
    std::cout << "-----------------------------------------------------------------\n";

    double totalPassengerFare = 0.0;
    double totalCitySubsidy = 0.0;

    std::cout << std::fixed << std::setprecision(0);
    for (auto& row : trips) {
        FareResult result = row.trip.calculateFare();
        totalPassengerFare += result.passengerFare;
        totalCitySubsidy += result.citySubsidy;

        std::cout << std::left << std::setw(32) << row.label
                  << std::right << std::setw(16) << result.passengerFare
                  << std::setw(17) << result.citySubsidy << "\n";
    }

    std::cout << "-----------------------------------------------------------------\n";
    std::cout << std::left << std::setw(32) << "TOTAL SETTLEMENT"
              << std::right << std::setw(16) << totalPassengerFare
              << std::setw(17) << totalCitySubsidy << "\n";
    std::cout << "=================================================================\n\n";

    // 4. Part B: Runtime flexibility advantages of Composition
    std::cout << "[Part B] Runtime Flexibility Demonstrations\n";
    std::cout << "-----------------------------------------------------------------\n";

    // Demo 1: Citizen role transition (Student graduates -> Adult) keeping same Citizen object
    FareResult beforeGrad = trips[4].trip.calculateFare();
    std::cout << "1) Citizen role update (" << studentCitizen->getName()
              << ", MRT St. 6 -> 2):\n";
    std::cout << "   Before graduation (Student): Passenger = " << beforeGrad.passengerFare
              << " VND | Subsidy = " << beforeGrad.citySubsidy << " VND\n";

    studentCitizen->setGroup(CitizenGroup::Adult);
    FareResult afterGrad = trips[4].trip.calculateFare();
    std::cout << "   After graduation  (Adult)  : Passenger = " << afterGrad.passengerFare
              << " VND | Subsidy = " << afterGrad.citySubsidy << " VND\n\n";

    // Demo 2: City changes Bus subsidy policy at runtime (Full Subsidy -> Percent Subsidy)
    FareResult beforePolicy = trips[2].trip.calculateFare();
    std::cout << "2) Runtime policy swap (Adult on Bus):\n";
    std::cout << "   Old policy (" << busPolicy->getPolicyName()
              << ")   : Passenger = " << beforePolicy.passengerFare
              << " VND | Subsidy = " << beforePolicy.citySubsidy << " VND\n";

    trips[2].trip.setSubsidyPolicy(mrtPolicy);
    FareResult afterPolicy = trips[2].trip.calculateFare();
    std::cout << "   New policy (" << mrtPolicy->getPolicyName()
              << "): Passenger = " << afterPolicy.passengerFare
              << " VND | Subsidy = " << afterPolicy.citySubsidy << " VND\n";
    std::cout << "=================================================================\n";

    return 0;
}
