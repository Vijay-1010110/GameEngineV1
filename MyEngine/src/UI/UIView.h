#pragma once
#include "Graphics/FrameBuffer/FrameBuffer.h"
#include "Core/Camera.h"

namespace MyEngine {

    class UIView {
    public:
        virtual ~UIView() = default;

        virtual void OnAttach() {}
        virtual void OnDetach() {}
        virtual void OnUpdate(float ts) {}
        
        // Render the UI layout (ImGui calls go here)
        virtual void OnImGuiRender() = 0;

        // Receive data from the engine
        virtual void SetContext(Framebuffer* fb, Camera* camera) {
            m_Framebuffer = fb;
            m_Camera = camera;
        }

    protected:
        Framebuffer* m_Framebuffer = nullptr;
        Camera* m_Camera = nullptr;
    };
}
