#include <iostream>

#include "enum.h"
#include "backend.h"
#include "renderer.h"

#include "trace_vertex.h"

int main()
{
    // for question 1
    TraceVertex::ComputeAndPrint();
    //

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
