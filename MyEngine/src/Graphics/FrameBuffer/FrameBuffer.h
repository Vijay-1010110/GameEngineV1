#pragma once
#include <cstdint> // For uint32_t

namespace MyEngine {

    struct FramebufferSpecification {
        uint32_t Width = 0, Height = 0;
        // We can add Multisample/Format options here later
    };

    class Framebuffer {
    public:
        Framebuffer(const FramebufferSpecification& spec);
        ~Framebuffer();

        void Invalidate(); // Creates/Recreates the buffer (handle resizing)
        void Bind();
        void Unbind();

        void Resize(uint32_t width, uint32_t height);

        uint32_t GetColorAttachmentRendererID() const { return m_ColorAttachment; }
        const FramebufferSpecification& GetSpecification() const { return m_Specification; }

    private:
        uint32_t m_RendererID = 0;
        uint32_t m_ColorAttachment = 0;
        uint32_t m_DepthAttachment = 0;
        FramebufferSpecification m_Specification;
    };
}