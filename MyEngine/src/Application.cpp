#include "Application.h"
#include "Core/Input.h"
#include "UI/EditorUI.h"
#include "Graphics/Renderer/Renderer.h"
#include "Graphics/RenderComponents/VertexArray.h"
#include "Graphics/RenderComponents/Buffer.h"
#include "Graphics/RenderComponents/Shader.h"
#include "Graphics/FrameBuffer/FrameBuffer.h"
#include "Core/Camera.h"
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
#include <GLFW/glfw3.h>
#include <iostream>

namespace MyEngine {

    Application* Application::s_Instance = nullptr;

    Application::Application() {
        s_Instance = this;
        m_Window = std::make_unique<Window>(WindowProps("My Game Engine"));
        Input::Init(m_Window->GetNativeWindow());
        MyEngine::Renderer::Init();

        // --- Rendering Setup ---
        m_VertexArray.reset(new VertexArray());

        float vertices[3 * 7] = {
            -0.5f, -0.5f, 0.0f, 0.8f, 0.2f, 0.8f, 1.0f,
             0.5f, -0.5f, 0.0f, 0.2f, 0.3f, 0.8f, 1.0f,
             0.0f,  0.5f, 0.0f, 0.8f, 0.8f, 0.2f, 1.0f
        };

        std::shared_ptr<VertexBuffer> vertexBuffer;
        vertexBuffer.reset(new VertexBuffer(vertices, sizeof(vertices)));
        BufferLayout layout = {
            { ShaderDataType::Float3, "a_Position" },
            { ShaderDataType::Float4, "a_Color" }
        };
        vertexBuffer->SetLayout(layout);
        m_VertexArray->AddVertexBuffer(vertexBuffer);

        uint32_t indices[3] = { 0, 1, 2 };
        std::shared_ptr<IndexBuffer> indexBuffer;
        indexBuffer.reset(new IndexBuffer(indices, sizeof(indices) / sizeof(uint32_t)));
        m_VertexArray->SetIndexBuffer(indexBuffer);

        std::string vertexSrc = R"(
            #version 330 core
            layout(location = 0) in vec3 a_Position;
            layout(location = 1) in vec4 a_Color;
            uniform mat4 u_ViewProjection;
            uniform mat4 u_Transform;
            out vec3 v_Position;
            out vec4 v_Color;
            void main() {
                v_Position = a_Position;
                v_Color = a_Color;
                gl_Position = u_ViewProjection * u_Transform * vec4(a_Position, 1.0);
            }
        )";

        std::string fragmentSrc = R"(
            #version 330 core
            layout(location = 0) out vec4 color;
            in vec3 v_Position;
            in vec4 v_Color;
            void main() {
                color = v_Color;
            }
        )";

        m_Shader.reset(new Shader(vertexSrc, fragmentSrc));

        // Framebuffer & Camera
        FramebufferSpecification fbSpec;
        fbSpec.Width = 1280;
        fbSpec.Height = 720;
        m_Framebuffer = std::make_shared<Framebuffer>(fbSpec);
        m_Camera = std::make_shared<Camera>(45.0f, 1.778f, 0.1f, 100.0f);

        // --- UI Setup ---
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO(); (void)io;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
        io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;

        ImGui::StyleColorsDark();

        ImGui_ImplGlfw_InitForOpenGL((GLFWwindow*)m_Window->GetNativeWindow(), true);
        ImGui_ImplOpenGL3_Init("#version 410");

        m_UIController = std::make_unique<UIController>();
        std::shared_ptr<EditorUI> editorView = std::make_shared<EditorUI>();
        m_UIController->PushView(editorView);
        
        // Pass context to UI
        m_UIController->SetContext(m_Framebuffer.get(), m_Camera.get());
    }

    Application::~Application() {
        MyEngine::Renderer::Shutdown();
        ImGui_ImplOpenGL3_Shutdown();
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
    }

    void Application::Run() {
        while (m_Running) {
            float time = (float)glfwGetTime();
            float timestep = time; 

            // Update
            m_Window->OnUpdate();
            if (glfwWindowShouldClose((GLFWwindow*)m_Window->GetNativeWindow()))
                m_Running = false;

            // Render Scene to Framebuffer
            m_Framebuffer->Bind();
            MyEngine::Renderer::SetClearColor({ 0.1f, 0.1f, 0.1f, 1.0f });
            MyEngine::Renderer::Clear();

            MyEngine::Renderer::BeginScene(m_Camera->GetViewProjection());
            MyEngine::Renderer::Submit(m_Shader, m_VertexArray);
            MyEngine::Renderer::EndScene();

            m_Framebuffer->Unbind();

            // Render UI
            m_UIController->OnUpdate(timestep);

            ImGui_ImplOpenGL3_NewFrame();
            ImGui_ImplGlfw_NewFrame();
            ImGui::NewFrame();

            m_UIController->OnImGuiRender();

            ImGui::Render();
            ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

            ImGuiIO& io = ImGui::GetIO();
            if (io.ConfigFlags & ImGuiConfigFlags_ViewportsEnable) {
                GLFWwindow* backup_current_context = glfwGetCurrentContext();
                ImGui::UpdatePlatformWindows();
                ImGui::RenderPlatformWindowsDefault();
                glfwMakeContextCurrent(backup_current_context);
            }
        }
    }
}