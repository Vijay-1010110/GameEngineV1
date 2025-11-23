#include "Camera.h"

namespace MyEngine {

    Camera::Camera(float fov, float aspectRatio, float nearClip, float farClip)
        : m_FOV(fov), m_AspectRatio(aspectRatio), m_NearClip(nearClip), m_FarClip(farClip)
    {
        RecalculateProjection();
        RecalculateView();
    }

    void Camera::SetAspectRatio(float aspectRatio) {
        m_AspectRatio = aspectRatio;
        RecalculateProjection();
    }

    void Camera::RecalculateProjection() {
        m_Projection = glm::perspective(glm::radians(m_FOV), m_AspectRatio, m_NearClip, m_FarClip);
        m_ViewProjection = m_Projection * m_View;
    }

    void Camera::RecalculateView() {
        // Simple look-at origin logic for now. 
        // In a real engine, you'd use rotation quaternions or Euler angles here.
        m_View = glm::translate(glm::mat4(1.0f), -m_Position);
        m_ViewProjection = m_Projection * m_View;
    }
}