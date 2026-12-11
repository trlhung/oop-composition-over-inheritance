// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 3 - Fragile Base Class Problem: TransactionLedger (Composition Design)

#include "transaction_composition.hpp"
#include <utility>

// ====================
// LedgerV1
// ====================

void LedgerV1::addEntry(const Transaction& tx) {
    if (tx.amount > 0) {
        entries.push_back(tx);
    }
}

void LedgerV1::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        if (tx.amount > 0) {
            entries.push_back(tx);
        }
    }
}

size_t LedgerV1::getCount() const {
    return entries.size();
}

double LedgerV1::getTotalAmount() const {
    double total = 0;
    for (const auto& tx : entries) {
        total += tx.amount;
    }
    return total;
}

void LedgerV1::clear() {
    entries.clear();
}

// ====================
// LedgerV2
// ====================

void LedgerV2::addEntry(const Transaction& tx) {
    if (tx.amount > 0) {
        entries.push_back(tx);
    }
}

void LedgerV2::addBatch(const vector<Transaction>& batch) {
    for (const auto& tx : batch) {
        this->addEntry(tx);
    }
}

size_t LedgerV2::getCount() const {
    return entries.size();
}

double LedgerV2::getTotalAmount() const {
    double total = 0;
    for (const auto& tx : entries) {
        total += tx.amount;
    }
    return total;
}

void LedgerV2::clear() {
    entries.clear();
}

// ====================
// AuditedLedger (Wrapper + Forwarding)
// ====================

AuditedLedger::AuditedLedger(unique_ptr<ILedger> ledger)
    : inner(move(ledger)) {
}

void AuditedLedger::addEntry(const Transaction& tx) {
    if (inner && tx.amount > 0) {
        auditedCount++;
        auditedVolume += tx.amount;
        inner->addEntry(tx);
    }
}

void AuditedLedger::addBatch(const vector<Transaction>& batch) {
    if (inner) {
        double total = 0;
        for (const auto& tx : batch) {
            if (tx.amount > 0) {
                auditedCount++;
                total += tx.amount;
            }
        }
        auditedVolume += total;
        inner->addBatch(batch);
    }
}

size_t AuditedLedger::getCount() const {
    return inner ? inner->getCount() : 0;
}

double AuditedLedger::getTotalAmount() const {
    return inner ? inner->getTotalAmount() : 0.0;
}

void AuditedLedger::clear() {
    if (inner) {
        inner->clear();
    }
    auditedCount = 0;
    auditedVolume = 0.0;
}

size_t AuditedLedger::getAuditedCount() const {
    return auditedCount;
}

double AuditedLedger::getAuditedVolume() const {
    return auditedVolume;
}
