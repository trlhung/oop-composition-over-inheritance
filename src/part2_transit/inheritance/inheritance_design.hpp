// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 2 - Scenario 3: HCMC Public Transit Fare & Subsidy System (Inheritance-based Design)

#pragma once

class TransitTrip {
    public:
        virtual double calculatePassengerFare() = 0;
        virtual double calculateCitySubsidy() = 0;

        virtual ~TransitTrip() = default;
};

class BusTrip : public TransitTrip {
    public:
        double calculatePassengerFare() override;
};

class MrtTrip : public TransitTrip {
    protected:
        int fromStation;
        int toStation;

        double baseRouteFare;
    public:
        MrtTrip(int from, int to, double baseRouteFare);

        double estimateRouteFare();
};

class BusPriorityTrip : public BusTrip {
    public:
        double calculateCitySubsidy() override;
};

class BusStudentTrip : public BusTrip {
    public:
        double calculateCitySubsidy() override;
};

class BusAdultTrip : public BusTrip {
    public:
        double calculateCitySubsidy() override;
};

class MrtPriorityTrip : public MrtTrip {
    public:
        using MrtTrip::MrtTrip;

        double calculatePassengerFare() override;
        double calculateCitySubsidy() override;
};

class MrtStudentTrip : public MrtTrip {
    public:
        using MrtTrip::MrtTrip;
        
        double calculatePassengerFare() override;
        double calculateCitySubsidy() override;
};

class MrtAdultTrip : public MrtTrip {
    public:
        using MrtTrip::MrtTrip;
        
        double calculatePassengerFare() override;
        double calculateCitySubsidy() override;
};