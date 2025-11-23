#pragma once
#include "Core/Window.h"
#include "UI/UIController.h"
#include "Graphics/RenderComponents/Shader.h"
#include "Graphics/RenderComponents/VertexArray.h"
#include "Graphics/FrameBuffer/FrameBuffer.h"
#include "Core/Camera.h"
#include <memory>

namespace MyEngine {

    class Application {
    public:
        Application();
        virtual ~Application();

        void Run();

        Window& GetWindow() { return *m_Window; }
        static Application& Get() { return *s_Instance; }

    private:
        std::unique_ptr<Window> m_Window;
        std::unique_ptr<UIController> m_UIController;
        bool m_Running = true;

        // Rendering Data
        std::shared_ptr<Shader> m_Shader;
        std::shared_ptr<VertexArray> m_VertexArray;
        std::shared_ptr<Framebuffer> m_Framebuffer;
        std::shared_ptr<Camera> m_Camera;

        static Application* s_Instance;
    };

    // To be defined in client
    Application* CreateApplication();
}
