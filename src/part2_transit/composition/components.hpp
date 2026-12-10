// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Composition-based Design)

#pragma once
#include <string>

using namespace std;

// ===================
// CITIZEN
// ===================
enum class CitizenGroup {
    Priority,
    Student,
    Adult,
};

class Citizen {
    protected:
        string id;
        string name;
        CitizenGroup group;
    public:
        Citizen(string id, string name, CitizenGroup group);

        CitizenGroup getGroup() const;
        void setGroup(CitizenGroup group);

        string getName() const;
};

// ==================
// OPERATOR
// ==================
class ITransitOperator {
    public:
        virtual string getModeName() = 0;
        virtual double getBaseFare(const Citizen& citizen) = 0;

        virtual ~ITransitOperator() = default;
};

class BusOperator : public ITransitOperator {
    public:
        string getModeName() override;
        double getBaseFare(const Citizen& citizen) override;
};

class MrtOperator : public ITransitOperator {
    protected:
        int fromStation, toStation;
        double baseRouteFare;
    private:
        double estimateRouteFare();
    public:
        MrtOperator(int from, int to, double baseFare);
        string getModeName() override;
        double getBaseFare(const Citizen& citizen) override;
};

// =============
// SUBSIDY
// =============
class ICitySubsidyPolicy {
    public:
        virtual string getPolicyName() = 0;
        virtual double calculateSubsidy(const Citizen& citizen, double baseFare) = 0;

        virtual ~ICitySubsidyPolicy() = default;
};

class BusFullSubsidyPolicy : public ICitySubsidyPolicy {
    public:
        string getPolicyName() override;
        double calculateSubsidy(const Citizen& citizen, double baseFare) override;
};

class MrtPercentSubsidyPolicy : public ICitySubsidyPolicy {
    public:
        string getPolicyName() override;
        double calculateSubsidy(const Citizen& citizen, double baseFare) override;
};

struct FareResult {
    double passengerFare;
    double citySubsidy;
};