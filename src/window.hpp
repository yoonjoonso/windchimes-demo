
#pragma once
#include <glad/glad.h>
#include <GLFW/glfw3.h>

class Window
{
public:
    Window(int width, int height, const char* title);
    ~Window();

    bool isOpen() const;
    void clear() const;
    void swap() const;
    GLFWwindow* get() const { return window; }

private:
    GLFWwindow* window = nullptr;
};