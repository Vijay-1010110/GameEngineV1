#pragma once
#include "../RenderComponents/VertexArray.h"
#include "../RenderComponents/Shader.h"
#include <glm/glm.hpp>
#include <memory>

namespace MyEngine {

    class Renderer {
    public:
        static void Init();
        static void Shutdown();

        static void BeginScene(const glm::mat4& viewProjectionMatrix); // TODO: Add Camera
        static void EndScene();

        static void Submit(const std::shared_ptr<Shader>& shader, const std::shared_ptr<VertexArray>& vertexArray, const glm::mat4& transform = glm::mat4(1.0f));

        // Low-level
        static void SetClearColor(const glm::vec4& color);
        static void Clear();

    private:
        struct SceneData {
            glm::mat4 ViewProjectionMatrix;
        };

        static SceneData* s_SceneData;
    };
}
