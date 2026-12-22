Name: Mads Winther Nørgaard
KU-id: mkl213

*Project is structured to be usable for a bachelor project next semester as well*, so the renderer API is abstracted and written with modularity in mind, hence the amount of files and seperation of logic.

### Dependencies

Written with OpenGL in C++. Uses glfw3, glad, glm, imgui-docking and khr. glfw is taken from system if installed, if not found it's fetched by cmake.

### How To Run

Each branch designates a part of the assignment and my progress. A2 branch contains all of A1 + A2 work, etc.

Builds on Linux and Windows with CMake through the CMake-
Lists.txt, tested with gcc and msvc. When built, executable is found
inside **/build/bin/**. Shaders are loaded with a relative path so exe-
cutable must be run from output folder.

To build I used (linux, from project root):
```cmake -S . -B build
cmake --build build
cd build/bin
./graphics_course```

On Windows I had to specify Release config:
```cmake -S . -B build
cmake --build build --config Release```

### AI Usage

AI was used very scarcely and majority of its use was on superficial things (e.g. UI styling). Any use of it for real meaningful logic has been clearly marked with comments.