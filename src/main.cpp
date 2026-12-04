#include <iostream>

#include "enum.h"
#include "backend.h"
#include "renderer.h"

int main()
{

    if (!Backend::Init(WindowMode::Windowed))
    {
        std::cout << "Initialisation failed!" << std::endl;
        return -1;
    }

    // Render loop
    while (Backend::WindowIsOpen())
    {
        Backend::BeginFrame();
        Renderer::Render();
        Backend::EndFrame();
    }

    Backend::Shutdown();
    return 0;
}
