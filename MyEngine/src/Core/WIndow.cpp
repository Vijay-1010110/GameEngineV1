#include "Window.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>

namespace MyEngine {

    static bool s_GLFWInitialized = false;

    static void GLFWErrorCallback(int error, const char* description) {
        std::cerr << "GLFW Error (" << error << "): " << description << std::endl;
    }

    Window::Window(const WindowProps& props) {
        Init(props);
    }

    Window::~Window() {
        Shutdown();
    }

    void Window::Init(const WindowProps& props) {
        m_Data.Title = props.Title;
        m_Data.Width = props.Width;
        m_Data.Height = props.Height;

        std::cout << "Creating window " << props.Title << " (" << props.Width << ", " << props.Height << ")" << std::endl;

        if (!s_GLFWInitialized) {
            int success = glfwInit();
            if (!success) {
                std::cerr << "Could not initialize GLFW!" << std::endl;
                return;
            }
            glfwSetErrorCallback(GLFWErrorCallback);
            s_GLFWInitialized = true;
        }

        // Create Window
        m_Window = glfwCreateWindow((int)props.Width, (int)props.Height, m_Data.Title.c_str(), nullptr, nullptr);
        glfwMakeContextCurrent(m_Window);

        // Initialize GLAD
        int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
        if (!status) {
            std::cerr << "Failed to initialize GLAD!" << std::endl;
            return;
        }

        glfwSetWindowUserPointer(m_Window, &m_Data);
        SetVSync(true);

        // Default Resize Callback
        glfwSetFramebufferSizeCallback(m_Window, [](GLFWwindow* window, int width, int height) {
            WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
            data.Width = width;
            data.Height = height;
            glViewport(0, 0, width, height);
            });
    }

    void Window::Shutdown() {
        glfwDestroyWindow(m_Window);
        // Note: We usually don't terminate GLFW here if we plan to create multiple windows, 
        // but for a single-window engine, it's fine or can be moved to Application shutdown.
    }

    void Window::OnUpdate() {
        glfwPollEvents();
        glfwSwapBuffers(m_Window);
    }

    void Window::SetVSync(bool enabled) {
        if (enabled) glfwSwapInterval(1);
        else glfwSwapInterval(0);
        m_Data.VSync = enabled;
    }

    bool Window::IsVSync() const {
        return m_Data.VSync;
    }

    void Window::SetFramebufferSizeCallback(void(*callback)(GLFWwindow*, int, int)) {
        glfwSetFramebufferSizeCallback(m_Window, callback);
    }
}