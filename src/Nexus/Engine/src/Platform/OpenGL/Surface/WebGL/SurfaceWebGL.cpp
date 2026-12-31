#include "SurfaceWebGL.hpp"

#include "Platform/OpenGL/Context/WebGL/OffscreenContextWebGL.hpp"
#include "Platform/OpenGL/Context/WebGL/ViewContextWebGL.hpp"
#include "Platform/OpenGL/GL.hpp"

namespace Nexus::Graphics
{
    SurfaceWebGL::SurfaceWebGL(const std::string &canvasId, const GraphicsDeviceOpenGL *device)
        : m_CanvasId(canvasId), m_Device(device)
    {
    }

    std::unique_ptr<GL::IViewContext> SurfaceWebGL::CreateOpenGLContext(GraphicsDeviceOpenGL *device,
                                                                        const GL::ContextDescription &desc) const
    {
        auto context = std::make_unique<GL::ViewContextWebGL>(m_CanvasId, device, desc);
        return context;
    }
} // namespace Nexus::Graphics