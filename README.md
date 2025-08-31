# EchoMaze - Skeleton

This is a compact skeleton for the EchoMaze project (C++ + OpenGL + GLFW + GLAD + ImGui).

## Build
- Ensure `external/` contains:
  - `glfw` (source or compiled)
  - `glad` (include + src)
  - `imgui` (core + backends)
  - `stb` (stb_image.h, stb_truetype.h)
- Configure & build with CMake:
```bash
mkdir build
cd build
cmake ..
cmake --build .
./EchoMaze
