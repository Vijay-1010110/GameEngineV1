#pragma once
#include "UIView.h"
#include "Graphics/FrameBuffer/FrameBuffer.h"
#include "Core/Camera.h"
#include "imgui.h"
#include <glm/glm.hpp>

namespace MyEngine {

    class EditorUI : public UIView {
    public:
        EditorUI() = default;
        virtual ~EditorUI() = default;

        virtual void OnAttach() override;
        virtual void OnImGuiRender() override;

    private:
        // Internal helpers
        void BeginDockspace();
        void EndDockspace();
        void SetupDockSpace(unsigned int dockspaceId);
        
        void DrawViewport();
        void DrawOutliner();
        void DrawProperties();
        void DrawConsole();
        void DrawContentBrowser();

        glm::vec2 m_ViewportSize = { 0.0f, 0.0f };
    };
}