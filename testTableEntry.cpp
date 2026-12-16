#include <iostream>
#include "TableEntry.h"

int main() {
    TableEntry<int> e1;
    TableEntry<int> e2("Ten", 10);
    TableEntry<int> e3("Ten", 99);
    TableEntry<int> e4("Two");

    std::cout << std::boolalpha;
    std::cout << e1 << " | " << e2 << " | " << e3 << " | " << e4 << std::endl;
    std::cout << "e2 == e3: " << (e2 == e3) << std::endl;
    std::cout << "e2 != e4: " << (e2 != e4) << std::endl;
    std::cout << "e2 < e4:  " << (e2 < e4) << std::endl;
    std::cout << "e4 > e2:  " << (e4 > e2) << std::endl;
    return 0;
}
