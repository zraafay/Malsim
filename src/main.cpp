#include "../include/cli/DisplayManager.h"
#include <cstdlib>
#include <ctime>
#include <iostream>

int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    DisplayManager dashboard;
    dashboard.run();

    return 0;
}
