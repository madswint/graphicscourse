#pragma once

#include "enum.h"

namespace Backend
{
    bool Init(WindowMode windowMode);
    double GetTime();

    bool WindowIsOpen();
    void BeginFrame();
    void EndFrame();
    void Shutdown();
    
}
