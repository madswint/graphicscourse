#include <iostream>

#include "enum.h"
#include "backend.h"
#include "renderer.h"

int main()
{
    double lastTime = Backend::GetTime();

    if (!Backend::Init(WindowMode::Windowed))
    {
        std::cout << "Initialisation failed!" << std::endl;
        return -1;
    }

    // Render loop
    while (Backend::WindowIsOpen())
    {
        Backend::BeginFrame();

        double now = Backend::GetTime();
        float dt = (float)(now - lastTime);
        lastTime = now;

        //Renderer::Update(dt); //treat the renderer as a "game.cpp" for now
        Renderer::Render();


        Backend::EndFrame();
    }

    Backend::Shutdown();
    return 0;
}
