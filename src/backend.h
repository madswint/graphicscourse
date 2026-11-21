#pragma once

#include "enum.h"

namespace Backend
{
    bool Init(WindowMode windowMode);

    bool WindowIsOpen();
    void BeginFrame();
    void EndFrame();
    void Shutdown();
}
