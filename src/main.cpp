#include "app.h"

#include <iostream>
#include <stdexcept>

int main() {
    AppInit();
    try {
        AppRun();
    } catch (const std::exception &e) {
        std::cerr << e.what() << std::endl;
    }
    AppQuit();
    return 0;
}