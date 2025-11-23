#pragma once
#include <glm/glm.hpp>

struct GLFWwindow;

namespace MyEngine {

    class Input {
    public:
        static void Init(void* window); // Takes GLFWwindow*

        static bool IsKeyPressed(int keycode);
        static bool IsMouseButtonPressed(int button);
        static glm::vec2 GetMousePosition();
        static float GetMouseX();
        static float GetMouseY();

    private:
        static GLFWwindow* s_Window;
    };
}