# Wind Chime Physics Demo
![Wind chimes demo](screenshot.png)
A C++ physics demo of wind chimes.

## Download
[Download the latest release](https://github.com/yoonjoonso/windchimes-demo/releases/latest) : unzip and run `windchimes-demo.exe`.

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
- [Rope Simulator in C++ (Medium)](https://medium.com/@szewczyk.franciszek02/rope-simulator-in-c-a595a3ef956c)
- [Capsule Collision Detection (Wicked Engine)](https://wickedengine.net/category/devblog/2020/04/26/capsule-collision-detection/index.html)
- [Chime sound (Pixabay)](https://pixabay.com/sound-effects/film-special-effects-chime-sound-7143/)
- [miniaudio](https://github.com/mackron/miniaudio)

## Acknowledgements
Claude (Anthropic) was used as a study aid for planning, explanations, and code review.
It also generated the vertex and normal data for shapes.
The rest of the code is my own, apart from a few small edits made with Claude's help.

## Future Improvements
- Physics for the holder disk, hanging from its own rope
- Unit tests (perhaps Google Test)
- Sound volume based on impact strength