#include <iostream>
#include "SkipList.hpp"

void printResult(const std::string& testName, bool passed) {
    std::cout << testName << ": " << (passed ? "PASS" : "FAIL") << "\n";
}

int main() {
    std::cout << "=== UNIT TESTS (T1 - T8) ===\n";
    SkipList sl(16, 0.5, 42);
    // T1: Search empty list
    printResult("T1 (Search empty list)", sl.search(10) == false);
    // T2: Insert 10, 20, 30
    bool t2 = sl.insert(10) && sl.insert(20) && sl.insert(30);
    printResult("T2 (Insert 10, 20, 30)", t2);
    // T3: Search 20
    printResult ("T3 (Search 20)", sl.search(20) == true);
    // T4: Search 99
    printResult("T4 (Search 99)", sl.search(99) == false);
    // T5: Delete 20
    printResult("T5 (Delete 20)", sl.deleteKey(20) == true);
    // T6: Search 20 after deletion
    printResult("T6 (Search 20 after delete)", sl.search(20) == false);
    // T7: Insert duplicate 10
    printResult("T7 (Insert duplicate 10 rejected)", sl.insert(10) == false);
    // T8: Delete from empty list
    SkipList emptyList(16, 0.5, 42);
    printResult("T8 (Delete from empty list safely)", emptyList.deleteKey(10) == false);

    std::cout << "\n=== HAND-TRACE VERIFICATION ===\n";
    SkipList traceList(16, 0.5, 42);
    traceList.insertWithLevel(10, 0);
    traceList.insertWithLevel(20, 1);
    traceList.insertWithLevel(30, 0);
    traceList.insertWithLevel(40, 2);
    traceList.insertWithLevel(50, 0);
    traceList.insertWithLevel(60, 1);
    traceList.display();
    traceList.search(50, true);
    return 0;
}