#pragma once
#include "UIView.h"
#include <vector>
#include <memory>
#include "Graphics/FrameBuffer/FrameBuffer.h"
#include "Core/Camera.h"

namespace MyEngine {

    class UIController {
    public:
        UIController();
        ~UIController();

        void OnUpdate(float ts);
        void OnImGuiRender();

        // View Management
        void PushView(std::shared_ptr<UIView> view);
        void PopView(std::shared_ptr<UIView> view);
        
        // Switch the active main view (if you have modes like Game/Editor)
        void SwitchView(int index);

        // Data passing
        void SetContext(Framebuffer* fb, Camera* camera);

    private:
        std::vector<std::shared_ptr<UIView>> m_Views;
        Framebuffer* m_Framebuffer = nullptr;
        Camera* m_Camera = nullptr;
    };
}
