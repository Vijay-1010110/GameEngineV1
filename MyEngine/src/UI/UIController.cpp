#include "UIController.h"
#include <algorithm>

namespace MyEngine {

    UIController::UIController() {
    }

    UIController::~UIController() {
        for (auto& view : m_Views) {
            view->OnDetach();
        }
        m_Views.clear();
    }

    void UIController::OnUpdate(float ts) {
        for (auto& view : m_Views) {
            view->OnUpdate(ts);
        }
    }

    void UIController::OnImGuiRender() {
        for (auto& view : m_Views) {
            view->OnImGuiRender();
        }
    }

    void UIController::PushView(std::shared_ptr<UIView> view) {
        m_Views.push_back(view);
        view->SetContext(m_Framebuffer, m_Camera);
        view->OnAttach();
    }

    void UIController::PopView(std::shared_ptr<UIView> view) {
        auto it = std::find(m_Views.begin(), m_Views.end(), view);
        if (it != m_Views.end()) {
            (*it)->OnDetach();
            m_Views.erase(it);
        }
    }

    void UIController::SetContext(Framebuffer* fb, Camera* camera) {
        m_Framebuffer = fb;
        m_Camera = camera;
        // Update context for all existing views
        for (auto& view : m_Views) {
            view->SetContext(fb, camera);
        }
    }
}
