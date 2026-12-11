// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 3 - Fragile Base Class Problem: TransactionLedger (Inheritance Design)
#pragma once

#include <cstddef>
#include <string>
#include <vector>

using namespace std;

struct Transaction {
    string id;
    double amount;
};

class BaseLedgerV1 {
    protected:
        vector<Transaction> entries;
    public:
        virtual void addEntry(const Transaction& tx);
        virtual void addBatch(const vector<Transaction>& batch);
        virtual size_t getCount() const;
        virtual double getTotalAmount() const;
        virtual void clear();

        virtual ~BaseLedgerV1() = default;
};

class AuditedLedgerV1 : public BaseLedgerV1 {
    private:
        size_t auditedCount = 0;
        double auditedVolume = 0.0;
    public:
        void addEntry(const Transaction& tx) override;
        void addBatch(const vector<Transaction>& batch) override;
        size_t getAuditedCount() const;
        double getAuditedVolume() const;
};

class BaseLedgerV2 {
    protected:
        vector<Transaction> entries;
    public:
        virtual void addEntry(const Transaction& tx);
        virtual void addBatch(const vector<Transaction>& batch);
        virtual size_t getCount() const;
        virtual double getTotalAmount() const;
        virtual void clear();

        virtual ~BaseLedgerV2() = default;
};

class AuditedLedgerV2 : public BaseLedgerV2 {
    private:
        size_t auditedCount = 0;
        double auditedVolume = 0.0;
    public:
        void addEntry(const Transaction& tx) override;
        void addBatch(const vector<Transaction>& batch) override;
        size_t getAuditedCount() const;
        double getAuditedVolume() const;
};
