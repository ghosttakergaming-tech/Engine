#pragma once

#include <GLFW/glfw3.h>

namespace Engine {

class DebugMenu {
public:
    bool Initialize(GLFWwindow* window);
    void Render(bool visible);
    void Shutdown();

private:
    bool initialized = false;
};

}
