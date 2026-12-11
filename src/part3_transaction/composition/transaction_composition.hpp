// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 3 - Fragile Base Class Problem: TransactionLedger (Composition Design)
#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

using namespace std;

struct Transaction {
    string id;
    double amount;
};

class ILedger {
    public:
        virtual void addEntry(const Transaction& tx) = 0;
        virtual void addBatch(const vector<Transaction>& batch) = 0;
        virtual size_t getCount() const = 0;
        virtual double getTotalAmount() const = 0;
        virtual void clear() = 0;

        virtual ~ILedger() = default;
};

class LedgerV1 : public ILedger {
    private:
        vector<Transaction> entries;
    public:
        void addEntry(const Transaction& tx) override;
        void addBatch(const vector<Transaction>& batch) override;
        size_t getCount() const override;
        double getTotalAmount() const override;
        void clear() override;
};

class LedgerV2 : public ILedger {
    private:
        vector<Transaction> entries;
    public:
        void addEntry(const Transaction& tx) override;
        void addBatch(const vector<Transaction>& batch) override;
        size_t getCount() const override;
        double getTotalAmount() const override;
        void clear() override;
};

class AuditedLedger : public ILedger {
    private:
        unique_ptr<ILedger> inner;
        size_t auditedCount = 0;
        double auditedVolume = 0.0;
    public:
        explicit AuditedLedger(unique_ptr<ILedger> ledger);

        void addEntry(const Transaction& tx) override;
        void addBatch(const vector<Transaction>& batch) override;
        size_t getCount() const override;
        double getTotalAmount() const override;
        void clear() override;

        size_t getAuditedCount() const;
        double getAuditedVolume() const;
};
