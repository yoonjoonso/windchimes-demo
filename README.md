# Wind Chime Physics Demo
A C++ physics demo of wind chimes.

## Controls
- WASD: rotate around the wind chime
- Mouse move and click: blow wind
- Esc: quit

## Building
Requires CMake 3.24+ and a C++20 compiler.
```
cmake -S . -B build
cmake --build build
```

## Credits
- [opengl-tutorial.org](https://www.opengl-tutorial.org)
- [GLFW](https://www.glfw.org)
- [glad](https://glad.dav1d.de)
- [GLM](https://github.com/g-truc/glm)

## Acknowledgements
Claude (Anthropic) was used as a study aid for planning, explanations, and code review.
The code is my own, apart from a few small edits made with Claude's help.

## Future Improvements
- Physics for the holder disk, hanging from its own rope
