// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Composition-based Design)
#pragma once

#include "components.hpp"
#include <memory>

using namespace std;

class TransitTrip {
    protected:
        shared_ptr<Citizen> citizen;
        shared_ptr<ITransitOperator> transitOperator;
        shared_ptr<ICitySubsidyPolicy> subsidyPolicy;
    public:
        TransitTrip(
            shared_ptr<Citizen> citizen,
            shared_ptr<ITransitOperator> transit,
            shared_ptr<ICitySubsidyPolicy> policy
        ) :
        citizen(citizen), transitOperator(transit), subsidyPolicy(policy) {}

        void setSubsidyPolicy(shared_ptr<ICitySubsidyPolicy> policy) {
            subsidyPolicy = policy;
        }

        FareResult calculateFare() {
            if (!citizen || !transitOperator || !subsidyPolicy) return {0, 0};

            FareResult res;

            double baseFare = transitOperator->getBaseFare(*citizen);

            res.citySubsidy = subsidyPolicy->calculateSubsidy(*citizen, baseFare);
            res.passengerFare = baseFare - res.citySubsidy;

            return res;
        }
};