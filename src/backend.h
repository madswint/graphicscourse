#pragma once

enum WindowMode;

namespace Backend {

bool Init(WindowMode);

bool WindowIsOpen();
}