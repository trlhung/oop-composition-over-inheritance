// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 3 - Fragile Base Class Problem: TransactionLedger (Inheritance Design)

#include "transaction_inheritance.hpp"

// ====================
// BaseLedgerV1
// ====================

void BaseLedgerV1::addEntry(const Transaction& tx) {
    if (tx.amount > 0) {
        this->entries.push_back(tx);
    }
}

void BaseLedgerV1::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        if (tx.amount > 0)
            this->entries.push_back(tx);
    }
}

size_t BaseLedgerV1::getCount() const {
    return this->entries.size();
}

double BaseLedgerV1::getTotalAmount() const {
    double total = 0;
    for (const auto& tx : this->entries)
        total += tx.amount;
    return total;
}

void BaseLedgerV1::clear() {
    entries.clear();
}

// ====================
// AuditedLedgerV1
// ====================

void AuditedLedgerV1::addEntry(const Transaction& tx) {
    if (tx.amount > 0) {
        auditedCount++;
        auditedVolume += tx.amount;
        BaseLedgerV1::addEntry(tx);
    }
}

void AuditedLedgerV1::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        if (tx.amount > 0) {
            auditedCount++;
            auditedVolume += tx.amount;
        }
    }

    BaseLedgerV1::addBatch(batch);
}

size_t AuditedLedgerV1::getAuditedCount() const {
    return auditedCount;
}

double AuditedLedgerV1::getAuditedVolume() const {
    return auditedVolume;
}

// ====================
// BaseLedgerV2
// ====================

void BaseLedgerV2::addEntry(const Transaction& tx) {
    if (tx.amount > 0) {
        entries.push_back(tx);
    }
}

void BaseLedgerV2::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        this->addEntry(tx);
    }
}

size_t BaseLedgerV2::getCount() const {
    return entries.size();
}

double BaseLedgerV2::getTotalAmount() const {
    double total = 0;
    for (const auto& tx : entries) {
        total += tx.amount;
    }
    return total;
}

void BaseLedgerV2::clear() {
    entries.clear();
}

// ====================
// AuditedLedgerV2
// ====================

void AuditedLedgerV2::addEntry(const Transaction& tx) {
    if (tx.amount > 0) {
        auditedCount++;
        auditedVolume += tx.amount;
        BaseLedgerV2::addEntry(tx);
    }
}

void AuditedLedgerV2::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        if (tx.amount > 0) {
            auditedCount++;
            auditedVolume += tx.amount;
        }
    }

    BaseLedgerV2::addBatch(batch);
}

size_t AuditedLedgerV2::getAuditedCount() const {
    return auditedCount;
}

double AuditedLedgerV2::getAuditedVolume() const {
    return auditedVolume;
}
