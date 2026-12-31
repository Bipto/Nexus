#pragma once

#include <string>

#include "Platform/OpenGL/ContextDescription.hpp"
#include "Platform/OpenGL/Surface/SurfaceOpenGL.hpp"

namespace Nexus::Graphics
{
    class SurfaceWebGL final : public SurfaceOpenGL
    {
      public:
        SurfaceWebGL(const std::string &canvasId, const GraphicsDeviceOpenGL *device);
        ~SurfaceWebGL() override = default;
        std::unique_ptr<GL::IViewContext> CreateOpenGLContext(GraphicsDeviceOpenGL *device,
                                                              const GL::ContextDescription &desc) const final;

      private:
        std::string m_CanvasId = {};
        const GraphicsDeviceOpenGL *m_Device = nullptr;
    };
} // namespace Nexus::Graphics