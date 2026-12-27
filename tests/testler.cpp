#include "kumbarabank.hpp"

#include <cassert>
#include <iostream>

int main() {
    assert(banka::projeAdi() == "KumbaraBank");
    std::cout << "Tum testler gecti.\n";
    return 0;
}
