// Ho ten: Tran Le Hung
// MSSV: 25120332
// Part 3 - Fragile Base Class Problem: TransactionLedger (Inheritance Demo Driver)

#include <cmath>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

#include "transaction_inheritance.hpp"

using namespace std;

static void printTestResult(const string& label,
                            size_t storedCount, double storedVolume,
                            size_t auditedCount, double auditedVolume,
                            size_t expectedCount, double expectedVolume) {
    bool passed = (storedCount == expectedCount)
               && (auditedCount == expectedCount)
               && (fabs(storedVolume - expectedVolume) < 1e-9)
               && (fabs(auditedVolume - expectedVolume) < 1e-9);

    cout << left << setw(28) << label
         << right << setw(8) << storedCount
         << setw(12) << fixed << setprecision(2) << storedVolume
         << setw(10) << auditedCount
         << setw(12) << auditedVolume
         << "   " << (passed ? "[PASS]" : "[FAIL]") << "\n";
}

int main() {
    cout << "=============================================================================\n";
    cout << "  Student : Tran Le Hung\n";
    cout << "  MSSV    : 25120332\n";
    cout << "  Demo    : TransactionLedger - Fragile Base Class (Inheritance)\n";
    cout << "=============================================================================\n\n";

    vector<Transaction> batch = {
        {"TX01", 100.0},
        {"TX02", 200.0},
        {"TX03", 300.0}
    };
    const size_t expectedCount = 3;
    const double expectedVolume = 600.0;

    cout << "Batch input : 3 transactions (100.00 + 200.00 + 300.00)\n";
    cout << "Expected    : Count = " << expectedCount
         << ", Volume = " << fixed << setprecision(2) << expectedVolume << "\n\n";

    cout << left << setw(28) << "Test Case"
         << right << setw(8) << "Stored#"
         << setw(12) << "StoredVol"
         << setw(10) << "Audited#"
         << setw(12) << "AuditedVol"
         << "   Status\n";
    cout << "-----------------------------------------------------------------------------\n";

    AuditedLedgerV1 ledgerV1;
    ledgerV1.addBatch(batch);
    printTestResult("Inheritance + BaseLedgerV1",
                    ledgerV1.getCount(), ledgerV1.getTotalAmount(),
                    ledgerV1.getAuditedCount(), ledgerV1.getAuditedVolume(),
                    expectedCount, expectedVolume);

    AuditedLedgerV2 ledgerV2;
    ledgerV2.addBatch(batch);
    printTestResult("Inheritance + BaseLedgerV2",
                    ledgerV2.getCount(), ledgerV2.getTotalAmount(),
                    ledgerV2.getAuditedCount(), ledgerV2.getAuditedVolume(),
                    expectedCount, expectedVolume);

    cout << "-----------------------------------------------------------------------------\n";
    return 0;
}
