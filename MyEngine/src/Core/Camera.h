#pragma once
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

namespace MyEngine {

    class Camera {
    public:
        Camera(float fov, float aspectRatio, float nearClip, float farClip);

        // Called by EditorUI when viewport size changes
        void SetAspectRatio(float aspectRatio);

        // Getters for Renderer
        const glm::mat4& GetProjection() const { return m_Projection; }
        const glm::mat4& GetView() const { return m_View; }
        const glm::mat4& GetViewProjection() const { return m_ViewProjection; }
        const glm::vec3& GetPosition() const { return m_Position; }

        // Basic Transform Controls
        void SetPosition(const glm::vec3& position) { m_Position = position; RecalculateView(); }
        void Move(const glm::vec3& offset) { m_Position += offset; RecalculateView(); }

    private:
        void RecalculateProjection();
        void RecalculateView();

        glm::mat4 m_Projection = glm::mat4(1.0f);
        glm::mat4 m_View = glm::mat4(1.0f);
        glm::mat4 m_ViewProjection = glm::mat4(1.0f);

        glm::vec3 m_Position = { 0.0f, 0.0f, 5.0f }; // Default start position back a bit

        float m_FOV = 45.0f;
        float m_AspectRatio = 1.778f; // 16:9 default
        float m_NearClip = 0.1f;
        float m_FarClip = 100.0f;
    };
}