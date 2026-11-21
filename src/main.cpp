#include <iostream>
#include "glad.h"
#include <GLFW/glfw3.h>
#include "enum.h"
#include "backend.h"

int main () {
    std::cout << "test" << std::endl;

    if (!Backend::Init(WindowMode::Windowed))
    {
        std::cout << "Initialisation failed!" << std::endl;
        return -1;
    }

    // Render loop
    while (Backend::WindowIsOpen()) {

    }
    //

    return 0;
}

