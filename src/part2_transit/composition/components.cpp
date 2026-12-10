// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Composition-based Design)

#include "components.hpp"

// =================

Citizen::Citizen(string id, string name, CitizenGroup group) :
    id(id), name(name), group(group) {}

CitizenGroup Citizen::getGroup() const {
    return this->group;
}

void Citizen::setGroup(CitizenGroup group) {
    this->group = group;
}

string Citizen::getName() const {
    return this->name;
}

// =========================

string BusOperator::getModeName() {
    return "[MODE] BUS";
}

double BusOperator::getBaseFare(const Citizen& citizen) {
    switch (citizen.getGroup())
    {
    case CitizenGroup::Priority:
        return 0;
    case CitizenGroup::Student:
        return 3000;
    case CitizenGroup::Adult:
        return 7000;
    }
    return 0;
}

MrtOperator::MrtOperator(int from, int to, double baseFare) :
    fromStation(from), toStation(to), baseRouteFare(baseFare) {}

double MrtOperator::estimateRouteFare() {
    if (fromStation > toStation) {
        return (fromStation - toStation) * baseRouteFare;
    }
    return (toStation - fromStation) * baseRouteFare;
}

string MrtOperator::getModeName() {
    return "[MODE] MRT";
}

double MrtOperator::getBaseFare(const Citizen& /*citizen*/) {
    return estimateRouteFare();
}

// =============================

string BusFullSubsidyPolicy::getPolicyName() {
    return "[BUS] Full subsidy";
}

double BusFullSubsidyPolicy::calculateSubsidy(const Citizen& /*citizen*/, double baseFare) {
    return baseFare;
}

string MrtPercentSubsidyPolicy::getPolicyName() {
    return "[MRT] Percent subsidy";
}

double MrtPercentSubsidyPolicy::calculateSubsidy(const Citizen& citizen, double baseFare) {
    switch (citizen.getGroup())
    {
    case CitizenGroup::Priority:
        return baseFare;
    case CitizenGroup::Student:
        return baseFare * 0.5;
    case CitizenGroup::Adult:
        return 0;
    }
    return 0;
}

// =================