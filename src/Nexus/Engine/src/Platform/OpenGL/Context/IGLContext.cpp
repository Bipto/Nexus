#include "IGLContext.hpp"

#include "Nexus-Core/Utils/Utils.hpp"
#include "Platform/OpenGL/DeviceBufferOpenGL.hpp"
#include "Platform/OpenGL/GL.hpp"

#if defined(__EMSCRIPTEN__)
#include <GLES3/gl3.h>
#include <emscripten.h>
#include <emscripten/html5.h>

EM_JS(void, enableiOES, (GLenum target, GLuint index), {
    const gl = GLctx;
    const ext = gl.getExtension('OES_draw_buffers_indexed');

    if (!ext)
    {
        console.error('OES_draw_buffers_indexed unavailable');
        return;
    }

    ext.enableiOES(target, index);
});

EM_JS(void, disableiOES, (GLenum target, GLuint index), {
    const gl = GLctx;
    const ext = gl.getExtension('OES_draw_buffers_indexed');

    if (!ext)
    {
        console.error('OES_draw_buffers_indexed unavailable');
        return;
    }

    ext.disableiOES(target, index);
});

EM_JS(void, blendEquationiOES, (GLuint buf, GLenum mode), {
    const gl = GLctx;
    const ext = gl.getExtension('OES_draw_buffers_indexed');

    if (!ext)
    {
        console.error('OES_draw_buffers_indexed unavailable');
        return;
    }

    ext.blendEquationiOES(buf, mode);
});

EM_JS(void, blendEquationSeparateiOES, (GLuint buf, GLenum modeRGB, GLenum modeAlpha), {
    const gl = GLctx;
    const ext = gl.getExtension('OES_draw_buffers_indexed');

    if (!ext)
    {
        console.error('OES_draw_buffers_indexed unavailable');
        return;
    }

    ext.blendEquationSeparateiOES(buf, modeRGB, modeAlpha);
});

EM_JS(void, blendFunciOES, (GLuint buf, GLenum src, GLenum dst), {
    const gl = GLctx;
    const ext = gl.getExtension('OES_draw_buffers_indexed');

    if (!ext)
    {
        console.error('OES_draw_buffers_indexed unavailable');
        return;
    }

    ext.blendFunciOES(buf, src, dst);
});

EM_JS(void, blendFuncSeparateiOES, (GLuint buf, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha), {
    const gl = GLctx;
    const ext = gl.getExtension('OES_draw_buffers_indexed');

    if (!ext)
    {
        console.error('OES_draw_buffers_indexed unavailable');
        return;
    }

    ext.blendFuncSeparateiOES(buf, srcRGB, dstRGB, srcAlpha, dstAlpha);
});

EM_JS(void, colorMaskiOES, (GLuint buf, GLboolean r, GLboolean g, GLboolean b, GLboolean a), {
    const gl = GLctx;
    const ext = gl.getExtension('OES_draw_buffers_indexed');

    if (!ext)
    {
        console.error('OES_draw_buffers_indexed unavailable');
        return;
    }

    ext.colorMaskiOES(buf, r, g, b, a);
});

#endif

namespace Nexus::GL
{
    IGLContext::~IGLContext()
    {
#if !defined(__EMSCRIPTEN__)
        gladLoaderUnloadGLContext(&m_Context);
#endif
    }

    bool IGLContext::LoadFunctions()
    {
#if !defined(__EMSCRIPTEN__)
        return gladLoaderLoadGLContext(&m_Context);
#else
        return true;
#endif
    }

    std::expected<uint32_t, std::string> IGLContext::CreateTexture(GLenum textureType)
    {
        MakeCurrent();

        GLuint textureHandle = 0;

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CreateTextures)
        {
            m_Context.CreateTextures(textureType, 1, &textureHandle);
        }
        else
        {
            m_Context.GenTextures(1, &textureHandle);
            m_Context.BindTexture(textureType, textureHandle);
        }
#else
        glGenTextures(1, &textureHandle);
        glBindTexture(textureType, textureHandle);
#endif

        return textureHandle;
    }

    void IGLContext::DestroyTexture(uint32_t handle)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.DeleteTextures(1, &handle);
#else
        glDeleteTextures(1, &handle);
#endif
    }

    void IGLContext::BindTexture(GLenum textureType, GLuint handle, GLuint slot)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.BindTextureUnit != nullptr)
        {
            glCall(m_Context.BindTextureUnit(slot, handle));
        }
        else
        {
            glCall(m_Context.ActiveTexture(GL_TEXTURE0 + slot));
            glCall(m_Context.BindTexture(textureType, handle));
        }
#else
        glActiveTexture(GL_TEXTURE0 + slot);
        glBindTexture(textureType, handle);
#endif
    }

    void IGLContext::TextureParameteri(GLuint texture, GLenum textureType, GLenum pname, GLint param)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureParameteri)
        {
            m_Context.TextureParameteri(texture, pname, param);
        }
        else
        {
            m_Context.BindTexture(textureType, texture);
            m_Context.TexParameteri(textureType, pname, param);
        }
#else
        glBindTexture(textureType, texture);
        glTexParameteri(textureType, pname, param);
#endif
    }

    bool IGLContext::IsTextureTypeSupported(Graphics::TextureType type, uint32_t arrayLayers)
    {

#if !defined(__EMSCRIPTEN__)
        switch (type)
        {
        case Graphics::TextureType::Texture1D:
            if (arrayLayers > 1)
            {
                return m_Context.VERSION_3_0;
            }
            else
            {
                return m_Context.VERSION_1_0;
            }
        case Graphics::TextureType::Texture2D: {
            if (arrayLayers > 1)
            {
                return m_Context.VERSION_3_0 || m_Context.ES_VERSION_3_0;
            }
            else
            {
                return m_Context.VERSION_1_0 || m_Context.ES_VERSION_2_0;
            }
        }
        case Graphics::TextureType::Texture3D: {
            if (arrayLayers > 1)
            {
                return m_Context.VERSION_4_0;
            }
            else
            {
                return m_Context.VERSION_1_2 || m_Context.ES_VERSION_3_0;
            }
        }
        case Graphics::TextureType::TextureCube: {
            if (arrayLayers > 1)
            {
                return m_Context.VERSION_4_0 || m_Context.ES_VERSION_3_2;
            }
            else
            {
                return m_Context.VERSION_1_3 || m_Context.ES_VERSION_2_0;
            }
        }
        default:
            return false;
        }
#else
        switch (type)
        {
        case Graphics::TextureType::Texture1D:
            if (arrayLayers > 1)
            {
                return false;
            }
            else
            {
                return true;
            }
        case Graphics::TextureType::Texture2D: {
            return true;
        }
        case Graphics::TextureType::Texture3D: {
            if (arrayLayers > 1)
            {
                return false;
            }
            else
            {
                return true;
            }
        }
        case Graphics::TextureType::TextureCube: {
            if (arrayLayers > 1)
            {
                return false;
            }
            else
            {
                return true;
            }
        }
        default:
            return false;
        }
#endif
    }

    GLuint IGLContext::CreateShader(GLenum shaderType)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        return m_Context.CreateShader(shaderType);
#else
        return glCreateShader(shaderType);
#endif
    }

    void IGLContext::DeleteShader(GLuint shader)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.DeleteShader(shader);
#else
        glDeleteShader(shader);
#endif
    }

    void IGLContext::ShaderSource(GLuint shader, GLsizei count, const GLchar **string, const GLint *length)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.ShaderSource(shader, count, string, length);
#else
        glShaderSource(shader, count, string, length);
#endif
    }

    void IGLContext::CompileShader(GLuint shader)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.CompileShader(shader);
#else
        glCompileShader(shader);
#endif
    }

    void IGLContext::GetShaderiv(GLuint shader, GLenum pname, GLint *params)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.GetShaderiv(shader, pname, params);
#else
        glGetShaderiv(shader, pname, params);
#endif
    }

    void IGLContext::GetShaderInfoLog(GLuint shader, GLsizei maxLength, GLsizei *length, GLchar *infoLog)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.GetShaderInfoLog(shader, maxLength, length, infoLog);
#else
        glGetShaderInfoLog(shader, maxLength, length, infoLog);
#endif
    }

    void IGLContext::CompressedTexSubImage1D(GLuint texture, GLenum textureType, GLint level, GLint xoffset,
                                             GLsizei width, GLenum format, GLsizei imageSize, const GLvoid *data)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CompressedTextureSubImage1D)
        {
            glCall(m_Context.CompressedTextureSubImage1D(texture, level, xoffset, width, format, imageSize, data));
        }
        else
        {
            glCall(m_Context.BindTexture(textureType, texture));
            glCall(m_Context.CompressedTexSubImage1D(textureType, level, xoffset, width, format, imageSize, data));
        }
#else
        throw std::runtime_error("Compressed texture1Ds are not supported in WebGL2");
#endif
    }

    void IGLContext::TexSubImage1D(GLuint texture, GLenum textureType, GLint level, GLint xoffset, GLsizei width,
                                   GLenum format, GLenum type, const GLvoid *pixels)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureSubImage1D)
        {
            glCall(m_Context.TextureSubImage1D(texture, level, xoffset, width, format, type, pixels));
        }
        else
        {
            glCall(m_Context.BindTexture(textureType, texture));
            glCall(m_Context.TexSubImage1D(textureType, level, xoffset, width, format, type, pixels));
        }
#else
        throw std::runtime_error("1D textures are not supported by WebGL");
#endif
    }

    void IGLContext::CompressedTexSubImage2D(GLuint texture, GLenum textureType, GLint level, GLint xoffset,
                                             GLint yoffset, GLsizei width, GLsizei height, GLenum format,
                                             GLsizei imageSize, const void *data)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CompressedTextureSubImage2D)
        {
            glCall(m_Context.CompressedTextureSubImage2D(texture, level, xoffset, yoffset, width, height, format,
                                                         imageSize, data));
        }
        else
        {
            glCall(m_Context.BindTexture(textureType, texture));
            glCall(m_Context.CompressedTexSubImage2D(textureType, level, xoffset, yoffset, width, height, format,
                                                     imageSize, data));
        }
#else
        throw std::runtime_error("Compressed texture2Ds are not supported in WebGL2");
#endif
    }

    void IGLContext::TexSubImage2D(GLuint texture, GLenum textureType, GLint level, GLint xoffset, GLint yoffset,
                                   GLsizei width, GLsizei height, GLenum format, GLenum type, const GLvoid *pixels)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureSubImage2D)
        {
            glCall(m_Context.TextureSubImage2D(texture, level, xoffset, yoffset, width, height, format, type, pixels));
        }
        else
        {
            glCall(m_Context.BindTexture(textureType, texture));
            glCall(m_Context.TexSubImage2D(textureType, level, xoffset, yoffset, width, height, format, type, pixels));
        }
#else
        glBindTexture(textureType, texture);
        glTexSubImage2D(textureType, level, xoffset, yoffset, width, height, format, type, pixels);
#endif
    }

    void IGLContext::CompressedTexSubImage3D(GLuint texture, GLenum textureType, GLint level, GLint xoffset,
                                             GLint yoffset, GLint zoffset, GLsizei width, GLsizei height, GLsizei depth,
                                             GLenum format, GLsizei imageSize, const void *data)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CompressedTextureSubImage3D)
        {
            glCall(m_Context.CompressedTextureSubImage3D(texture, level, xoffset, yoffset, zoffset, width, height,
                                                         depth, format, imageSize, data));
        }
        else
        {
            glCall(m_Context.BindTexture(textureType, texture));
            glCall(m_Context.CompressedTexSubImage3D(textureType, level, xoffset, yoffset, zoffset, width, height,
                                                     depth, format, imageSize, data));
        }
#else
        throw std::runtime_error("Compressed texture3Ds are not supported in WebGL2");
#endif
    }

    void IGLContext::TexSubImage3D(GLuint texture, GLenum textureType, GLint level, GLint xoffset, GLint yoffset,
                                   GLint zoffset, GLsizei width, GLsizei height, GLsizei depth, GLenum format,
                                   GLenum type, const void *pixels)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureSubImage3D)
        {
            glCall(m_Context.TextureSubImage3D(texture, level, xoffset, yoffset, zoffset, width, height, depth, format,
                                               type, pixels));
        }
        else
        {
            glCall(m_Context.BindTexture(textureType, texture));
            glCall(m_Context.TexSubImage3D(textureType, level, xoffset, yoffset, zoffset, width, height, depth, format,
                                           type, pixels));
        }
#else
        glBindTexture(textureType, texture);
        glTexSubImage3D(textureType, level, xoffset, yoffset, zoffset, width, height, depth, format, type, pixels);
#endif
    }

    void IGLContext::TexStorage1D(GLuint texture, GLenum textureType, GLsizei levels, GLenum internalformat,
                                  GLsizei width)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureStorage1D)
        {
            m_Context.TextureStorage1D(texture, levels, internalformat, width);
        }
        else
        {
            m_Context.BindTexture(textureType, texture);
            m_Context.TexStorage1D(textureType, levels, internalformat, width);
        }
#else
        throw std::runtime_error("1D textures are not supported by WebGL");
#endif
    }

    void IGLContext::TexStorage2D(GLuint texture, GLenum textureType, GLsizei levels, GLenum internalformat,
                                  GLsizei width, GLsizei height)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureStorage2D)
        {
            m_Context.TextureStorage2D(texture, levels, internalformat, width, height);
        }
        else
        {
            m_Context.BindTexture(textureType, texture);
            m_Context.TexStorage2D(textureType, levels, internalformat, width, height);
        }
#else
        glBindTexture(textureType, texture);
        glTexStorage2D(textureType, levels, internalformat, width, height);
#endif
    }

    void IGLContext::TexStorage2DMultisample(GLuint texture, GLenum textureType, GLsizei samples, GLenum internalformat,
                                             GLsizei width, GLsizei height, GLboolean fixedsamplelocations)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureStorage2DMultisample)
        {
            m_Context.TextureStorage2DMultisample(texture, samples, internalformat, width, height,
                                                  fixedsamplelocations);
        }
        else
        {
            m_Context.BindTexture(textureType, texture);
            m_Context.TexStorage2DMultisample(textureType, samples, internalformat, width, height,
                                              fixedsamplelocations);
        }
#else
        throw std::runtime_error("Multisampled texture2Ds are not supported by WebGL2");
#endif
    }

    void IGLContext::TexStorage3D(GLuint texture, GLenum textureType, GLsizei levels, GLenum internalformat,
                                  GLsizei width, GLsizei height, GLsizei depth)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureStorage3D)
        {
            m_Context.TextureStorage3D(texture, levels, internalformat, width, height, depth);
        }
        else
        {
            m_Context.BindTexture(textureType, texture);
            m_Context.TexStorage3D(textureType, levels, internalformat, width, height, depth);
        }
#else
        glBindTexture(textureType, texture);
        glTexStorage3D(textureType, levels, internalformat, width, height, depth);
#endif
    }

    void IGLContext::TexStorage3DMultisample(GLuint texture, GLenum textureType, GLsizei samples, GLenum internalformat,
                                             GLsizei width, GLsizei height, GLsizei depth,
                                             GLboolean fixedsamplelocations)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureStorage3DMultisample)
        {
            m_Context.TextureStorage3DMultisample(texture, samples, internalformat, width, height, depth,
                                                  fixedsamplelocations);
        }
        else
        {
            m_Context.BindTexture(textureType, texture);
            m_Context.TexStorage3DMultisample(textureType, samples, internalformat, width, height, depth,
                                              fixedsamplelocations);
        }
#else
        throw std::runtime_error("Multisampled texture3Ds are not supported by WebGL2");
#endif
    }

    void IGLContext::TextureView(GLuint texture, GLenum target, GLuint origtexture, GLenum internalformat,
                                 GLuint minlevel, GLuint numlevels, GLuint minlayer, GLuint numlayers)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.TextureView(texture, target, origtexture, internalformat, minlevel, numlevels, minlayer, numlayers);
#else
        throw std::runtime_error("TextureViews are not supported by WebGL2");
#endif
    }

    bool IGLContext::IsSparseBindingSupported()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.ARB_sparse_texture;
#else
        return false;
#endif
    }

    std::expected<uint32_t, std::string> IGLContext::CreateTexelBuffer(const Graphics::TexelBufferDescription &desc)
    {
        MakeCurrent();

        GLenum internalFormat = GL::GetSizedInternalFormat(desc.Format);
        const Graphics::DeviceBufferOpenGL *buffer = desc.Buffer.AsDerived<const Graphics::DeviceBufferOpenGL>();

        NX_VALIDATE(buffer, "Invalid buffer supplied when attempting to create texel buffer");

        uint32_t handle = 0;

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CreateTextures != nullptr && m_Context.TextureBufferRange != nullptr)
        {
            m_Context.CreateTextures(GL_TEXTURE_BUFFER, 1, &handle);
            m_Context.TextureBufferRange(handle, internalFormat, buffer->GetHandle(), desc.Offset, desc.SizeInBytes);
        }
        else if (m_Context.TexBufferRangeEXT != nullptr)
        {
            m_Context.GenTextures(1, &handle);
            m_Context.BindTexture(GL_TEXTURE_BUFFER, handle);
            m_Context.TexBufferRangeEXT(GL_TEXTURE_BUFFER, internalFormat, buffer->GetHandle(), desc.Offset,
                                        desc.SizeInBytes);
        }
        else
        {
            return std::unexpected("Texel buffers are not supported");
        }
#else
        throw std::runtime_error("Texel buffers are not supported by WebGL2");
#endif

        return handle;
    }

    void IGLContext::DestroyTextureBuffer(uint32_t handle)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DeleteTextures(1, &handle));
#else
        glDeleteTextures(1, &handle);
#endif
    }

    std::expected<void, std::string> IGLContext::CreateBuffer(GLuint &buffer, GLenum target, GLsizeiptr size,
                                                              const GLvoid *data, GLbitfield mapFlags,
                                                              GLenum bufferUsage, const std::string &debugName,
                                                              bool &supportsPersistentMapping)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        // try to use persistent mapping if the functionality is available
        if (m_Context.ARB_buffer_storage || m_Context.VERSION_4_4)
        {
            // use DSA if available
            if (m_Context.ARB_direct_state_access || m_Context.VERSION_4_5)
            {
                glCall(m_Context.CreateBuffers(1, &buffer));
                glCall(m_Context.NamedBufferStorage(buffer, size, data, mapFlags));
            }
            // or fall back to buffer storage with binding
            else
            {
                glCall(m_Context.GenBuffers(1, &buffer));
                glCall(m_Context.BindBuffer(GL_COPY_READ_BUFFER, buffer));
                glCall(m_Context.BufferStorage(GL_COPY_READ_BUFFER, size, data, mapFlags));
            }

            // tell the user that persistent mapping is available
            supportsPersistentMapping = true;
        }
        // fall back to legacy BufferData and binding
        else
        {
            glCall(m_Context.GenBuffers(1, &buffer));
            glCall(m_Context.BindBuffer(GL_COPY_READ_BUFFER, buffer));
            glCall(m_Context.BufferData(GL_COPY_READ_BUFFER, size, nullptr, bufferUsage));

            // tell the user that persistent mapping is NOT available
            supportsPersistentMapping = false;
        }

        // assign a debug name if available
        if (m_Context.KHR_debug)
        {
            glCall(m_Context.ObjectLabelKHR(GL_BUFFER, buffer, debugName.size(), debugName.c_str()));
        }

        return std::expected<void, std::string>{};
#else
        glGenBuffers(1, &buffer);
        glBindBuffer(GL_COPY_READ_BUFFER, buffer);
        glBufferData(GL_COPY_READ_BUFFER, size, nullptr, bufferUsage);
        return std::expected<void, std::string>{};
#endif
    }

    void IGLContext::DeleteBuffers(GLsizei n, const GLuint *buffers)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DeleteBuffers(n, buffers));
#else
        glDeleteBuffers(n, buffers);
#endif
    }

    void IGLContext::CopyBufferSubData(GLuint readBuffer, GLuint writeBuffer, GLintptr readOffset, GLintptr writeOffset,
                                       GLsizei size)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        // use DSA if it is available
        if (m_Context.ARB_direct_state_access || m_Context.EXT_direct_state_access)
        {
            // execute copy operation
            glCall(m_Context.CopyNamedBufferSubData(readBuffer, writeBuffer, readOffset, writeOffset, size));
        }
        // we need to use legacy binding
        else
        {
            // bind the target buffers
            glCall(m_Context.BindBuffer(GL_COPY_READ_BUFFER, readBuffer));
            glCall(m_Context.BindBuffer(GL_COPY_WRITE_BUFFER, writeBuffer));

            // execute the copy operation
            glCall(
                m_Context.CopyBufferSubData(GL_COPY_READ_BUFFER, GL_COPY_WRITE_BUFFER, readOffset, writeOffset, size));

            // unbind the target buffers
            glCall(m_Context.BindBuffer(GL_COPY_READ_BUFFER, 0));
            glCall(m_Context.BindBuffer(GL_COPY_WRITE_BUFFER, 0));
        }
#else
        throw std::runtime_error("CopyBufferSubData is not supported");
#endif
    }

    void IGLContext::BufferSubData(GLuint buffer, GLenum target, GLintptr offset, GLsizeiptr size, const void *data)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.NamedBufferSubData)
        {
            glCall(m_Context.NamedBufferSubData(buffer, offset, size, data));
        }
        else
        {
            glCall(m_Context.BindBuffer(target, buffer));
            glCall(m_Context.BufferSubData(target, offset, size, data));
        }
#else
        glBindBuffer(target, buffer);
        glBufferSubData(target, offset, size, data);
#endif
    }

    void IGLContext::GetBufferSubData(GLuint buffer, GLintptr offset, GLsizeiptr size, GLvoid *data)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.GetNamedBufferSubData)
        {
            glCall(m_Context.GetNamedBufferSubData(buffer, offset, size, data));
        }
        else if (m_Context.GetBufferSubData)
        {
            glCall(m_Context.BindBuffer(GL_COPY_READ_BUFFER, buffer));
            glCall(m_Context.GetBufferSubData(GL_COPY_READ_BUFFER, offset, size, data));
        }
        else
        {
            glCall(m_Context.BindBuffer(GL_COPY_READ_BUFFER, buffer));

            void *mappedData = m_Context.MapBufferRange(GL_COPY_READ_BUFFER, offset, size, GL_MAP_READ_BIT);
            if (mappedData)
            {
                memcpy(data, mappedData, size);
            }

            m_Context.UnmapBuffer(GL_COPY_READ_BUFFER);
        }
#else
        glCall(glBindBuffer(GL_COPY_READ_BUFFER, buffer));
        glCall(glGetBufferSubData(GL_COPY_READ_BUFFER, offset, size, data));
#endif
    }

    void *IGLContext::MapBufferRange(GLuint buffer, GLintptr offset, GLsizei length, GLbitfield access)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.MapNamedBufferRange)
        {
            return m_Context.MapNamedBufferRange(buffer, offset, length, access);
        }
        else
        {
            glCall(m_Context.BindBuffer(GL_COPY_READ_BUFFER, buffer));
            return m_Context.MapBufferRange(GL_COPY_READ_BUFFER, offset, length, access);
        }
#else
        glBindBuffer(GL_COPY_READ_BUFFER, buffer);
        return glMapBufferRange(GL_COPY_READ_BUFFER, offset, length, access);
#endif
    }

    GLuint IGLContext::CreateFramebuffer()
    {
        MakeCurrent();

        GLuint framebuffer = 0;

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CreateFramebuffers)
        {
            glCall(m_Context.CreateFramebuffers(1, &framebuffer));
        }
        else
        {
            glCall(m_Context.GenFramebuffers(1, &framebuffer));
        }
#else
        glCall(glGenFramebuffers(1, &framebuffer));
#endif

        if (framebuffer == 0)
        {
            NX_ERROR("Failed to create framebuffer");
        }

        return framebuffer;
    }

    void IGLContext::DestroyFramebuffer(GLuint framebuffer)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DeleteFramebuffers(1, &framebuffer));
#else
        glCall(glDeleteFramebuffers(1, &framebuffer));
#endif
    }

    void IGLContext::FramebufferTexture1D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture,
                                          GLint level)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.FramebufferTexture1D(target, attachment, textarget, texture, level));
#else
        throw std::runtime_error("1D textures are not supported by WebGL2");
#endif
    }

    void IGLContext::FramebufferTexture2D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture,
                                          GLint level)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.FramebufferTexture2D(target, attachment, textarget, texture, level));
#else
        glFramebufferTexture2D(target, attachment, textarget, texture, level);
#endif
    }

    void IGLContext::FramebufferTexture3D(GLenum target, GLenum attachment, GLenum textarget, GLuint texture,
                                          GLint level, GLint layer)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.FramebufferTexture3D(target, attachment, textarget, texture, level, layer));
#else
        throw std::runtime_error("3D textures are not supported by WebGL2");
#endif
    }

    void IGLContext::FramebufferTextureLayer(GLenum target, GLenum attachment, GLuint texture, GLint level, GLint layer)
    {
#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.FramebufferTextureLayer(target, attachment, texture, level, layer));
#else
        glFramebufferTextureLayer(target, attachment, texture, level, layer);
#endif
    }

    void IGLContext::FramebufferTextureMultiviewOVR(GLenum target, GLenum attachment, GLuint texture, GLint level,
                                                    GLint baseViewIndex, GLsizei numViews)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.FramebufferTextureMultiviewOVR(target, attachment, texture, level, baseViewIndex, numViews));
#else
        throw std::runtime_error("This extension has not been implemented here for WebGL2");
#endif
    }

    GLenum IGLContext::CheckFramebufferStatus(GLuint framebuffer, GLenum target)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CheckNamedFramebufferStatus)
        {
            return m_Context.CheckNamedFramebufferStatus(framebuffer, target);
        }
        else
        {
            BindFramebuffer(target, framebuffer);
            return m_Context.CheckFramebufferStatus(target);
        }
#else
        BindFramebuffer(target, framebuffer);
        return glCheckFramebufferStatus(target);
#endif
    }

    void IGLContext::ReadBuffer(GLuint framebuffer, GLenum target, GLenum mode)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.NamedFramebufferReadBuffer)
        {
            m_Context.NamedFramebufferReadBuffer(framebuffer, mode);
        }
        else
        {
            BindFramebuffer(target, framebuffer);
            m_Context.ReadBuffer(mode);
        }
#else
        BindFramebuffer(target, framebuffer);
        glReadBuffer(mode);
#endif
    }

    void IGLContext::ReadPixels(GLint x, GLint y, GLsizei width, GLsizei height, GLenum format, GLenum type,
                                GLvoid *data)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.ReadPixels(x, y, width, height, format, type, data);
#else
        glReadPixels(x, y, width, height, format, type, data);
#endif
    }

    void IGLContext::BlitFramebuffer(GLuint readFramebuffer, GLuint drawFramebuffer, GLint srcX0, GLint srcY0,
                                     GLint srcX1, GLint srcY1, GLint dstX0, GLint dstY0, GLint dstX1, GLint dstY1,
                                     GLbitfield mask, GLenum filter)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.BlitNamedFramebuffer)
        {
            m_Context.BlitNamedFramebuffer(readFramebuffer, drawFramebuffer, srcX0, srcY0, srcX1, srcY1, dstX0, dstY0,
                                           dstX1, dstY1, mask, filter);
        }
        else
        {
            m_Context.BindFramebuffer(GL_READ_FRAMEBUFFER, readFramebuffer);
            m_Context.BindFramebuffer(GL_DRAW_FRAMEBUFFER, drawFramebuffer);

            m_Context.BlitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);

            m_Context.BindFramebuffer(GL_READ_FRAMEBUFFER, 0);
            m_Context.BindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
        }
#else
        glBindFramebuffer(GL_READ_FRAMEBUFFER, readFramebuffer);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, drawFramebuffer);

        glBlitFramebuffer(srcX0, srcY0, srcX1, srcY1, dstX0, dstY0, dstX1, dstY1, mask, filter);

        glBindFramebuffer(GL_READ_FRAMEBUFFER, 0);
        glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
#endif
    }

    void IGLContext::CopyImageSubData(GLuint srcName, GLenum srcTarget, GLint srcLevel, GLint srcX, GLint srcY,
                                      GLint srcZ, GLuint dstName, GLenum dstTarget, GLint dstLevel, GLint dstX,
                                      GLint dstY, GLint dstZ, GLsizei srcWidth, GLsizei srcHeight, GLsizei srcDepth)
    {
#if !defined(__EMSCRIPTEN__)
        m_Context.CopyImageSubData(srcName, srcTarget, srcLevel, srcX, srcY, srcZ, dstName, dstTarget, dstLevel, dstX,
                                   dstY, dstZ, srcWidth, srcHeight, srcDepth);
#else
#endif
    }

    bool IGLContext::SupportsCopyImageSubData()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.CopyImageSubData != nullptr;
#else
        return false;
#endif
    }

    std::expected<uint32_t, std::string> IGLContext::CreateSampler(const Graphics::SamplerDescription &desc)
    {
        MakeCurrent();

        uint32_t handle = 0;

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CreateSamplers)
        {
            glCall(m_Context.CreateSamplers(1, &handle));
        }
        else
        {
            glCall(m_Context.GenSamplers(1, &handle));
            glCall(m_Context.BindSampler(0, handle));
        }

        if (m_Context.KHR_debug)
        {
            // the sampler must have been bound at least once to name it
            glCall(m_Context.ObjectLabelKHR(GL_SAMPLER, handle, -1, desc.DebugName.c_str()));
        }

        bool useMips = desc.MinimumLOD != 0 || desc.MaximumLOD != 0;

        GLenum min, max;
        GL::GetSamplerFilter(desc.SampleFilter, min, max, useMips);

        // texture sampling options
        glCall(m_Context.SamplerParameteri(handle, GL_TEXTURE_MIN_FILTER, min));
        glCall(m_Context.SamplerParameteri(handle, GL_TEXTURE_MAG_FILTER, max));
        glCall(m_Context.SamplerParameteri(handle, GL_TEXTURE_WRAP_S, GL::GetSamplerAddressMode(desc.AddressModeU)));
        glCall(m_Context.SamplerParameteri(handle, GL_TEXTURE_WRAP_T, GL::GetSamplerAddressMode(desc.AddressModeV)));
        glCall(m_Context.SamplerParameteri(handle, GL_TEXTURE_WRAP_R, GL::GetSamplerAddressMode(desc.AddressModeW)));

        // texture anisotropy
        if (desc.SampleFilter == Graphics::SamplerFilter::Anisotropic)
        {
            glCall(m_Context.SamplerParameterf(handle, GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, desc.MaximumAnisotropy));
        }

        const glm::vec4 color = Nexus::Utils::ColourFromBorderColour(desc.TextureBorderColor);

        // border colour
        GLfloat border[] = {color.r, color.g, color.b, color.a};
        glCall(m_Context.SamplerParameterfv(handle, GL_TEXTURE_BORDER_COLOR, border));

        // LOD
        glCall(m_Context.SamplerParameterf(handle, GL_TEXTURE_MIN_LOD, desc.MinimumLOD));
        glCall(m_Context.SamplerParameterf(handle, GL_TEXTURE_MAX_LOD, desc.MaximumLOD));

        if (m_Context.EXT_texture_lod_bias)
        {
            glCall(m_Context.SamplerParameterf(handle, GL_TEXTURE_LOD_BIAS_EXT, desc.LODBias));
        }

        // texture comparison
        if (desc.SamplerComparisonFunction != Graphics::ComparisonFunction::Never)
        {
            auto comparisonFunction = GL::GetComparisonFunction(desc.SamplerComparisonFunction);
            glCall(m_Context.SamplerParameteri(handle, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE));
            glCall(m_Context.SamplerParameteri(handle, GL_TEXTURE_COMPARE_FUNC, comparisonFunction));
        }
#else
        glCall(glGenSamplers(1, &handle));
        glCall(glBindSampler(0, handle));

        bool useMips = desc.MinimumLOD != 0 || desc.MaximumLOD != 0;

        GLenum min, max;
        GL::GetSamplerFilter(desc.SampleFilter, min, max, useMips);

        // texture sampling options
        glCall(glSamplerParameteri(handle, GL_TEXTURE_MIN_FILTER, min));
        glCall(glSamplerParameteri(handle, GL_TEXTURE_MAG_FILTER, max));
        glCall(glSamplerParameteri(handle, GL_TEXTURE_WRAP_S, GL::GetSamplerAddressMode(desc.AddressModeU)));
        glCall(glSamplerParameteri(handle, GL_TEXTURE_WRAP_T, GL::GetSamplerAddressMode(desc.AddressModeV)));
        glCall(glSamplerParameteri(handle, GL_TEXTURE_WRAP_R, GL::GetSamplerAddressMode(desc.AddressModeW)));

        // texture anisotropy
        if (desc.SampleFilter == Graphics::SamplerFilter::Anisotropic)
        {
            glCall(glSamplerParameterf(handle, GL_MAX_TEXTURE_MAX_ANISOTROPY_EXT, desc.MaximumAnisotropy));
        }

        const glm::vec4 color = Nexus::Utils::ColourFromBorderColour(desc.TextureBorderColor);

        // border colour
        GLfloat border[] = {color.r, color.g, color.b, color.a};
        glCall(glSamplerParameterfv(handle, GL_TEXTURE_BORDER_COLOR, border));

        // LOD
        glCall(glSamplerParameterf(handle, GL_TEXTURE_MIN_LOD, desc.MinimumLOD));
        glCall(glSamplerParameterf(handle, GL_TEXTURE_MAX_LOD, desc.MaximumLOD));

        // texture comparison
        if (desc.SamplerComparisonFunction != Graphics::ComparisonFunction::Never)
        {
            auto comparisonFunction = GL::GetComparisonFunction(desc.SamplerComparisonFunction);
            glCall(glSamplerParameteri(handle, GL_TEXTURE_COMPARE_MODE, GL_COMPARE_REF_TO_TEXTURE));
            glCall(glSamplerParameteri(handle, GL_TEXTURE_COMPARE_FUNC, comparisonFunction));
        }
#endif

        return handle;
    }

    void IGLContext::DestroySampler(uint32_t handle)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DeleteSamplers(1, &handle));
#else
        glCall(glDeleteSamplers(1, &handle));
#endif
    }

    void IGLContext::BindSampler(uint32_t handle, uint32_t slot)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindSampler(slot, handle));
#else
        glCall(glBindSampler(slot, handle));
#endif
    }

    std::expected<GLsync, std::string> IGLContext::CreateFence(const Graphics::FenceDescription &desc)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        GLsync handle = m_Context.FenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);

        // wait for the new fence to be signalled
        if (desc.Signalled)
        {
            GLenum result = WaitForFence(handle, 0);
            if (result == GL_WAIT_FAILED)
            {
                throw std::runtime_error("Failed to wait for fence");
            }
        }

        if (m_Context.KHR_debug)
        {
            m_Context.ObjectPtrLabelKHR(handle, -1, desc.DebugName.c_str());
        }
#else
        GLsync handle = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);

        // wait for the new fence to be signalled
        if (desc.Signalled)
        {
            GLenum result = WaitForFence(handle, 0);
            if (result == GL_WAIT_FAILED)
            {
                throw std::runtime_error("Failed to wait for fence");
            }
        }
#endif

        return handle;
    }

    void IGLContext::DestroyFence(GLsync handle)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.DeleteSync(handle);
#else
        glDeleteSync(handle);
#endif
    }

    bool IGLContext::IsSignalled(GLsync handle)
    {
        MakeCurrent();

        GLint status = -1;

#if !defined(__EMSCRIPTEN__)
        m_Context.GetSynciv(handle, GL_SYNC_STATUS, sizeof(status), nullptr, &status);
#else
        glGetSynciv(handle, GL_SYNC_STATUS, sizeof(status), nullptr, &status);
#endif
        return status == GL_SIGNALED;
    }

    GLenum IGLContext::WaitForFence(GLsync handle, uint64_t timeout)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        return m_Context.ClientWaitSync(handle, GL_SYNC_FLUSH_COMMANDS_BIT, timeout);
#else
        return glClientWaitSync(handle, GL_SYNC_FLUSH_COMMANDS_BIT, timeout);
#endif
    }

    uint32_t IGLContext::CreateProgram()
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        return m_Context.CreateProgram();
#else
        return glCreateProgram();
#endif
    }

    void IGLContext::AttachShaderModule(uint32_t program, uint32_t shader)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.AttachShader(program, shader));
#else
        glCall(glAttachShader(program, shader));
#endif
    }

    void IGLContext::LinkProgram(uint32_t program)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.LinkProgram(program));
#else
        glCall(glLinkProgram(program));
#endif
    }

    int IGLContext::GetProgramiv(uint32_t program, GLenum parameter)
    {
        MakeCurrent();
        int returnValue = 0;

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.GetProgramiv(program, parameter, &returnValue));
#else
        glCall(glGetProgramiv(program, parameter, &returnValue));
#endif

        return returnValue;
    }

    void IGLContext::GetProgramInfoLog(uint32_t program, GLsizei maxLength, GLsizei *length, GLchar *infoLog)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.GetProgramInfoLog(program, maxLength, nullptr, infoLog));
#else
        glCall(glGetProgramInfoLog(program, maxLength, nullptr, infoLog));
#endif
    }

    void IGLContext::DetachShader(uint32_t program, uint32_t shader)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DetachShader(program, shader));
#else
        glCall(glDetachShader(program, shader));
#endif
    }

    void IGLContext::UseShader(uint32_t program)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.UseProgram(program));
#else
        glCall(glUseProgram(program));
#endif
    }

    // pipeline state
    void IGLContext::EnableCapability(GLenum capability, bool enable)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        enable ? glCall(m_Context.Enable(capability) : m_Context.Disable(capability));
#else
        enable ? glCall(glEnable(capability) : glDisable(capability));
#endif
    }

    void IGLContext::SetStencilMask(uint32_t mask)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.StencilMask(mask));
#else
        glCall(glStencilMask(mask));
#endif
    }

    void IGLContext::SetStencilOp(GLenum face, GLenum sfail, GLenum dpfail, GLenum dppass)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.StencilOpSeparate(face, sfail, dpfail, dppass));
#else
        glCall(glStencilOpSeparate(face, sfail, dpfail, dppass));
#endif
    }

    void IGLContext::SetStencilFunc(GLenum face, GLenum func, GLint ref, GLuint mask)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.StencilFuncSeparate(face, func, ref, mask));
#else
        glCall(glStencilFuncSeparate(face, func, ref, mask));
#endif
    }

    void IGLContext::EnableDepthMask(bool enable)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DepthMask(enable ? GL_TRUE : GL_FALSE));
#else
        glCall(glDepthMask(enable ? GL_TRUE : GL_FALSE));
#endif
    }

    bool IGLContext::IsDepthBoundsSupported()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.DepthBoundsEXT != nullptr;
#else
        return false;
#endif
    }

    void IGLContext::SetDepthBounds(float min, float max)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.DepthBoundsEXT)
        {
            glCall(m_Context.DepthBoundsEXT(min, max));
        }
#endif
    }

    void IGLContext::SetDepthMask(bool enabled)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DepthMask(enabled ? GL_TRUE : GL_FALSE));
#else
        glCall(glDepthMask(enabled ? GL_TRUE : GL_FALSE));
#endif
    }

    void IGLContext::SetDepthFunction(GLenum func)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DepthFunc(func));
#else
        glCall(glDepthFunc(func));
#endif
    }

    void IGLContext::SetFaceCulling(GLenum cullMode)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.CullFace(cullMode));
#else
        glCall(glCullFace(cullMode));
#endif
    }

    bool IGLContext::IsDepthClampSupported()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.EXT_depth_clamp == 1;
#else
        return false;
#endif
    }

    void IGLContext::SetPolygonMode(GLenum face, GLenum mode)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.PolygonMode(face, mode));
#endif
    }

    void IGLContext::SetFrontFace(GLenum face)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.FrontFace(face));
#else
        glCall(glFrontFace(face));
#endif
    }

    bool IGLContext::SupportsPerTargetColourMask()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.ColorMaski != nullptr;
#else
        return true;
#endif
    }

    void IGLContext::SetColourMask(GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.ColorMask(red, green, blue, alpha));
#else
        glCall(glColorMask(red, green, blue, alpha));
#endif
    }

    void IGLContext::SetColourMaski(uint32_t index, GLboolean red, GLboolean green, GLboolean blue, GLboolean alpha)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.ColorMaski(index, red, green, blue, alpha));
#else
        glCall(glColorMaski(index, red, green, blue, alpha));
#endif
    }

    bool IGLContext::SupportsPerTargetBlendFunction()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.BlendFunci != nullptr;
#else
        return true;
#endif
    }

    void IGLContext::SetBlendFunction(GLenum sfactor, GLenum dfactor)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendFunc(sfactor, dfactor));
#else
        glCall(glBlendFunc(sfactor, dfactor));
#endif
    }

    void IGLContext::SetBlendFunctioni(uint32_t index, GLenum sfactor, GLenum dfactor)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendFunci(index, sfactor, dfactor));
#else
        glCall(blendFunciOES(index, sfactor, dfactor));
#endif
    }

    void IGLContext::SetBlendFunctionSeparate(GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha, GLenum dstAlpha)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha));
#else
        glCall(glBlendFuncSeparate(srcRGB, dstRGB, srcAlpha, dstAlpha));
#endif
    }

    void IGLContext::SetBlendFunctionSeparatei(uint32_t index, GLenum srcRGB, GLenum dstRGB, GLenum srcAlpha,
                                               GLenum dstAlpha)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendFuncSeparatei(index, srcRGB, dstRGB, srcAlpha, dstAlpha));
#else
        glCall(blendFuncSeparateiOES(index, srcRGB, dstRGB, srcAlpha, dstAlpha));
#endif
    }

    void IGLContext::SetBlendEquation(GLenum mode)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendEquation(mode));
#else
        glCall(glBlendEquation(mode));
#endif
    }

    void IGLContext::SetBlendEquationi(uint32_t index, GLenum mode)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendEquationi(index, mode));
#else
        glCall(blendEquationiOES(index, mode));
#endif
    }

    void IGLContext::SetBlendEquationSeparate(GLenum modeRGB, GLenum modeAlpha)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendEquationSeparate(modeRGB, modeAlpha));
#else
        glCall(glBlendEquationSeparate(modeRGB, modeAlpha));
#endif
    }

    void IGLContext::SetBlendEquationSeparatei(uint32_t index, GLenum modeRGB, GLenum modeAlpha)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendEquationSeparatei(index, modeRGB, modeAlpha));
#else
        glCall(blendEquationSeparateiOES(index, modeRGB, modeAlpha));
#endif
    }

    void IGLContext::BlendColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BlendColor(red, green, blue, alpha));
#else
        glCall(glBlendColor(red, green, blue, alpha));
#endif
    }

    void IGLContext::EnableBlending(uint32_t attachment, bool enabled)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        enabled ? m_Context.Enablei(GL_BLEND, attachment) : m_Context.Disablei(GL_BLEND, attachment);
#else
        enabled ? enableiOES(GL_BLEND, attachment) : disableiOES(GL_BLEND, attachment);
#endif
    }

    bool IGLContext::SupportsTextureBarriers()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.TextureBarrier != nullptr || m_Context.TextureBarrierNV != nullptr;
#else
        return false;
#endif
    }

    void IGLContext::TextureBarrier()
    {
#if !defined(__EMSCRIPTEN__)
        if (m_Context.TextureBarrier)
        {
            glCall(m_Context.TextureBarrier());
        }
        else if (m_Context.TextureBarrierNV)
        {
            glCall(m_Context.TextureBarrierNV());
        }
#endif
    }

    bool IGLContext::SupportsMemoryBarriers()
    {

#if !defined(__EMSCRIPTEN__)
        return m_Context.MemoryBarrierEXT != nullptr;
#else
        return false;
#endif
    }

    void IGLContext::MemoryBarrierEXT(GLbitfield barriers)
    {
#if !defined(__EMSCRIPTEN__)
        if (m_Context.MemoryBarrierEXT)
        {
            glCall(m_Context.MemoryBarrierEXT(barriers));
        }
#endif
    }

    void IGLContext::Finish()
    {
#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.Finish());
#else
        glCall(glFinish());
#endif
    }

    // buffers
    uint32_t IGLContext::CreateVertexArray()
    {
        MakeCurrent();
        uint32_t handle = 0;

#if !defined(__EMSCRIPTEN__)
        if (m_Context.CreateVertexArrays != nullptr)
        {
            glCall(m_Context.CreateVertexArrays(1, &handle));
        }
        else
        {
            glCall(m_Context.GenVertexArrays(1, &handle));
        }
#else
        glCall(glGenVertexArrays(1, &handle));
#endif

        return handle;
    }

    void IGLContext::DestroyVertexArray(uint32_t vao)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindVertexArray(0));
        glCall(m_Context.DeleteVertexArrays(1, &vao));
#else
        glCall(glBindVertexArray(0));
        glCall(glDeleteVertexArrays(1, &vao));
#endif
    }

    void IGLContext::BindBuffer(GLenum target, GLuint buffer)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindBuffer(target, buffer));
#else
        glCall(glBindBuffer(target, buffer));
#endif
    }

    void IGLContext::BindBufferRange(GLenum target, GLuint index, GLuint buffer, GLintptr offset, GLsizeiptr size)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindBufferRange(target, index, buffer, offset, size));
#else
        glCall(glBindBufferRange(target, index, buffer, offset, size));
#endif
    }

    void IGLContext::BindVertexArray(uint32_t vao)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindVertexArray(vao));
#else
        glCall(glBindVertexArray(vao));
#endif
    }

    void IGLContext::EnableVertexAttribArray(uint32_t vao, uint32_t index)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.EnableVertexArrayAttrib != nullptr)
        {
            glCall(m_Context.EnableVertexArrayAttrib(vao, index));
        }
        else if (m_Context.EnableVertexArrayAttribEXT != nullptr)
        {
            glCall(m_Context.EnableVertexArrayAttribEXT(vao, index));
        }
        else
        {
            glCall(m_Context.BindVertexArray(vao));
            glCall(m_Context.EnableVertexAttribArray(index));
        }
#else
        glCall(glBindVertexArray(vao));
        glCall(glEnableVertexAttribArray(index));
#endif
    }

    void IGLContext::DisableVertexAttribArray(uint32_t vao, uint32_t index)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.DisableVertexArrayAttrib != nullptr)
        {
            glCall(m_Context.DisableVertexArrayAttrib(vao, index));
        }
        else if (m_Context.DisableVertexArrayAttribEXT != nullptr)
        {
            glCall(m_Context.DisableVertexArrayAttribEXT(vao, index));
        }
        else
        {
            glCall(m_Context.BindVertexArray(vao));
            glCall(m_Context.EnableVertexAttribArray(index));
        }
#else
        glCall(glBindVertexArray(vao));
        glCall(glEnableVertexAttribArray(index));
#endif
    }

    void IGLContext::SetVertexAttribPointer(uint32_t vao, uint32_t vbo, GLuint index, GLint size, GLenum type,
                                            GLboolean normalized, GLsizei stride, uint32_t offset)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindVertexArray(vao));
        glCall(m_Context.BindBuffer(GL_ARRAY_BUFFER, vbo));
        glCall(m_Context.VertexAttribPointer(index, size, type, normalized, stride,
                                             reinterpret_cast<const GLvoid *>(offset)));
#else
        glCall(glBindVertexArray(vao));
        glCall(glBindBuffer(GL_ARRAY_BUFFER, vbo));
        glCall(glVertexAttribPointer(index, size, type, normalized, stride, reinterpret_cast<const GLvoid *>(offset)));
#endif
    }

    void IGLContext::SetVertexAttribIPointer(uint32_t vao, uint32_t vbo, GLuint index, GLint size, GLenum type,
                                             GLsizei stride, uint32_t offset)
    {
        MakeCurrent();
#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindVertexArray(vao));
        glCall(m_Context.BindBuffer(GL_ARRAY_BUFFER, vbo));
        glCall(m_Context.VertexAttribIPointer(index, size, type, stride, reinterpret_cast<const GLvoid *>(offset)));
#else
        throw std::runtime_error("glVertexAttribIPointer is not supported by WebGL");
#endif
    }

    void IGLContext::SetVertexAttribLPointer(uint32_t vao, uint32_t vbo, GLuint index, GLint size, GLenum type,
                                             GLsizei stride, uint32_t offset)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindVertexArray(vao));
        glCall(m_Context.BindBuffer(GL_ARRAY_BUFFER, vbo));
        glCall(m_Context.VertexAttribLPointer(index, size, type, stride, reinterpret_cast<const GLvoid *>(offset)));
#else
        throw std::runtime_error("glVertexAttribLPointer is not supported by WebGL");
#endif
    }

    void IGLContext::SetVertexAttribDivisor(uint32_t vao, GLuint index, GLuint divisor)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindVertexArray(vao));
        glCall(m_Context.VertexAttribDivisor(index, divisor));
#else
        glCall(glBindVertexArray(vao));
        glCall(glVertexAttribDivisor(index, divisor));
#endif
    }

    bool IGLContext::AreStorageBuffersSupported()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.ARB_shader_storage_buffer_object || (m_Context.VERSION_4_5 == 1 || m_Context.ES_VERSION_3_1);
#else
        return false;
#endif
    }

    void IGLContext::ShaderStorageBlockBinding(uint32_t shader, GLuint storageBlockIndex, GLuint storageBlockBinding)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.ShaderStorageBlockBinding(shader, storageBlockIndex, storageBlockBinding));
#else
        throw std::runtime_error("Shader storage buffers are not supported by WebGL");
#endif
    }

    int32_t IGLContext::GetProgramResourceIndex(uint32_t shader, GLenum programInterface, const char *name)
    {
        MakeCurrent();
        int32_t location = 0;

#if !defined(__EMSCRIPTEN__)
        glCall(location = m_Context.GetProgramResourceIndex(shader, programInterface, name));
#else
        throw std::runtime_error("glGetProgramResourceIndex is not supported through Emscripten");
#endif

        return location;
    }

    int32_t IGLContext::GetUniformBlockIndex(uint32_t shader, const GLchar *name)
    {
        MakeCurrent();
        int32_t location = 0;

#if !defined(__EMSCRIPTEN__)
        glCall(location = m_Context.GetUniformBlockIndex(shader, name));
#else
        glCall(location = glGetUniformBlockIndex(shader, name));
#endif

        return location;
    }

    int32_t IGLContext::GetUniformLocation(uint32_t shader, const GLchar *name)
    {
        MakeCurrent();
        int32_t location = 0;

#if !defined(__EMSCRIPTEN__)
        glCall(location = m_Context.GetUniformLocation(shader, name));
#else
        glCall(location = glGetUniformLocation(shader, name));
#endif
        return location;
    }

    void IGLContext::UniformBlockBinding(GLuint program, GLuint uniformBlockIndex, GLuint uniformBlockBinding)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.UniformBlockBinding(program, uniformBlockIndex, uniformBlockBinding));
#else
        glCall(glUniformBlockBinding(program, uniformBlockIndex, uniformBlockBinding));
#endif
    }

    void IGLContext::BindImageTexture(GLuint unit, GLuint texture, GLint level, GLboolean layered, GLint layer,
                                      GLenum access, GLenum format)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindImageTexture(unit, texture, level, layered, layer, access, format));
#else
        throw std::runtime_error("glBindImageTexture is not supported through Emscripten");
#endif
    }

    void IGLContext::DrawArrays(GLenum mode, GLint first, GLsizei count, GLsizei primcount)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (primcount == 1)
        {
            glCall(m_Context.DrawArrays(mode, first, count));
        }
        else
        {
            glCall(m_Context.DrawArraysInstanced(mode, first, count, primcount));
        }
#else
        if (primcount == 1)
        {
            glCall(glDrawArrays(mode, first, count));
        }
        else
        {
            glCall(glDrawArraysInstanced(mode, first, count, primcount));
        }
#endif
    }

    void IGLContext::DrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices, GLsizei primcount)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (primcount == 1)
        {
            glCall(m_Context.DrawElements(mode, count, type, indices));
        }
        else
        {
            glCall(m_Context.DrawElementsInstanced(mode, count, type, indices, primcount));
        }
#else
        if (primcount == 1)
        {
            glCall(glDrawElements(mode, count, type, indices));
        }
        else
        {
            glCall(glDrawElementsInstanced(mode, count, type, indices, primcount));
        }
#endif
    }

    void IGLContext::MultiDrawArraysIndirect(GLenum mode, const void *indirect, GLsizei drawCount, GLsizei stride)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.MultiDrawArraysIndirect)
        {
            glCall(m_Context.MultiDrawArraysIndirect(mode, indirect, drawCount, stride));
        }
        else
        {
            size_t offset = reinterpret_cast<size_t>(indirect);
            for (size_t i = 0; i < drawCount; i++)
            {
                glCall(m_Context.DrawArraysIndirect(mode, reinterpret_cast<const void *>(offset)));
                offset += stride;
            }
        }
#endif
    }

    void IGLContext::MultiDrawElementsIndirect(GLenum mode, GLenum type, const void *indirect, GLsizei drawcount,
                                               GLsizei stride)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.MultiDrawElementsIndirect)
        {
            glCall(m_Context.MultiDrawElementsIndirect(mode, type, indirect, drawcount, stride));
        }
        else
        {
            size_t offset = reinterpret_cast<size_t>(indirect);
            for (size_t i = 0; i < drawcount; i++)
            {
                glCall(m_Context.DrawElementsIndirect(mode, type, indirect));
                offset += stride;
            }
        }
#endif
    }

    void IGLContext::DispatchCompute(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DispatchCompute(num_groups_x, num_groups_y, num_groups_z));
#endif
    }

    void IGLContext::DispatchComputeIndirect(GLintptr indirect)
    {
        MakeCurrent();
#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DispatchComputeIndirect(indirect));
#endif
    }

    void IGLContext::DrawMeshTasksEXT(GLuint num_groups_x, GLuint num_groups_y, GLuint num_groups_z)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.DrawMeshTasksEXT)
        {
            glCall(m_Context.DrawMeshTasksEXT(num_groups_x, num_groups_y, num_groups_z));
        }
#endif
    }

    void IGLContext::DrawMeshTasksIndirectEXT(GLintptr indirect, GLintptr drawCount, GLsizei stride)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.MultiDrawMeshTasksIndirectEXT)
        {
            glCall(m_Context.MultiDrawMeshTasksIndirectEXT((GLintptr)indirect, drawCount, stride));
        }
        else if (m_Context.DrawMeshTasksIndirectEXT)
        {
            size_t indirectOffset = indirect;
            for (uint32_t i = 0; i < drawCount; i++)
            {
                glCall(m_Context.DrawMeshTasksIndirectEXT((GLintptr)indirectOffset));
            }
            indirectOffset += stride;
        }
#endif
    }

    void IGLContext::ClearBufferfv(GLenum buffer, GLint drawbuffer, const GLfloat *value)
    {
        MakeCurrent();
#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.ClearBufferfv(buffer, drawbuffer, value));
#else
        glCall(glClearBufferfv(buffer, drawbuffer, value));
#endif
    }

    void IGLContext::ClearBufferfi(GLenum buffer, GLint drawbuffer, GLfloat depth, GLint stencil)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.ClearBufferfi(buffer, drawbuffer, depth, stencil));
#else
        glCall(glClearBufferfi(buffer, drawbuffer, depth, stencil));
#endif
    }

    void IGLContext::GetIntegerv(GLenum pname, GLint *data)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.GetIntegerv(pname, data));
#else
        glCall(glGetIntegerv(pname, data));
#endif
    }

    void IGLContext::Scissor(GLint x, GLint y, GLsizei width, GLsizei height)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.Scissor(x, y, width, height));
#else
        glCall(glScissor(x, y, width, height));
#endif
    }

    void IGLContext::Viewport(GLint x, GLint y, GLsizei width, GLsizei height)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.Viewport(x, y, width, height));
#else
        glCall(glViewport(x, y, width, height));
#endif
    }

    void IGLContext::DepthRangef(GLfloat nearVal, GLfloat farVal)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.DepthRangef(nearVal, farVal));
#else
        glCall(glDepthRangef(nearVal, farVal));
#endif
    }

    bool IGLContext::IsComputeSupported()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.DispatchCompute != nullptr;
#else
        return false;
#endif
    }

    bool IGLContext::IsIndirectRenderingSupported()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.DrawArraysIndirect != nullptr && m_Context.DrawElementsIndirect != nullptr;
#else
        return false;
#endif
    }

    bool IGLContext::IsMeshTaskSupported()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.DrawMeshTasksEXT != nullptr && m_Context.DrawMeshTasksIndirectEXT != nullptr;
#else
        return false;
#endif
    }

    void IGLContext::BindFramebuffer(GLenum target, GLuint framebuffer)
    {
#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.BindFramebuffer(target, framebuffer));
#else
        glCall(glBindFramebuffer(target, framebuffer));
#endif
    }

    void IGLContext::DrawBuffers(GLuint framebuffer, GLsizei n, const GLenum *bufs)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.NamedFramebufferDrawBuffers)
        {
            glCall(m_Context.NamedFramebufferDrawBuffers(framebuffer, n, bufs));
        }
        else
        {
            BindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
            glCall(m_Context.DrawBuffers(n, bufs));
        }
#else
        BindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
        glCall(glDrawBuffers(n, bufs));
#endif
    }

    void IGLContext::ReadBuffer(GLuint framebuffer, GLenum mode)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.NamedFramebufferReadBuffer)
        {
            m_Context.NamedFramebufferReadBuffer(framebuffer, mode);
        }
        else
        {
            BindFramebuffer(GL_DRAW_FRAMEBUFFER, framebuffer);
            m_Context.ReadBuffer(mode);
        }
#else
#endif
    }

    bool IGLContext::AreTimestampQueriesSupported()
    {
#if !defined(__EMSCRIPTEN__)
        return (m_Context.VERSION_3_2 == 1 || m_Context.ES_VERSION_3_0 == 1 || m_Context.ARB_timer_query == 1 ||
                m_Context.EXT_disjoint_timer_query == 1);
#else
        return false;
#endif
    }

    void IGLContext::GetTimestamp(GLint64 *data)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        glCall(m_Context.GetInteger64v(GL_TIMESTAMP, data));
#else
        glCall(glGetInteger64v(GL_TIMESTAMP, data));
#endif
    }

    void IGLContext::DebugMessageInsert(GLenum source, GLenum type, GLuint id, GLenum severity, GLsizei length,
                                        const char *message)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.DebugMessageInsert != nullptr)
        {
            m_Context.DebugMessageInsert(source, type, id, severity, length, message);
        }
#endif
    }

    void IGLContext::ObjectLabel(GLenum identifier, GLuint name, GLsizei length, const char *label)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.ObjectLabel)
        {
            m_Context.ObjectLabel(identifier, name, length, label);
        }
        else if (m_Context.ObjectLabelKHR)
        {
            m_Context.ObjectLabelKHR(identifier, name, length, label);
        }
#endif
    }

    void IGLContext::PushDebugGroup(GLenum source, GLuint id, GLsizei length, const char *message)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.PushDebugGroup)
        {
            m_Context.PushDebugGroup(source, id, length, message);
        }
#endif
    }

    void IGLContext::PopDebugGroup()
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.PopDebugGroup)
        {
            m_Context.PopDebugGroup();
        }
#endif
    }

    void IGLContext::DebugMessageCallback(DebugCallback callback, void *userParam)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        if (m_Context.DebugMessageCallback)
        {
            m_Context.DebugMessageCallback(callback, userParam);
        }
#endif
    }

    Graphics::DeviceFeatures IGLContext::GetDeviceFeatures()
    {
        MakeCurrent();

        Graphics::DeviceFeatures features = {};

#if !defined(__EMSCRIPTEN__)
        features.SupportsGeometryShaders = m_Context.ARB_geometry_shader4 || m_Context.EXT_geometry_shader == 1;
        features.SupportsTesselationShaders = m_Context.ARB_tessellation_shader == 1;
        features.SupportsComputeShaders = m_Context.ARB_compute_shader == 1;
        features.SupportsStorageBuffers = m_Context.ARB_buffer_storage == 1;
        features.SupportsMultiviewport = m_Context.OVR_multiview == 1;
        features.SupportsSamplerAnisotropy =
            m_Context.ARB_texture_filter_anisotropic == 1 || m_Context.EXT_texture_filter_anisotropic == 1;
        features.SupportsETC2Compression = m_Context.ARB_ES3_compatibility == 1;
        features.SupportsASTC_LDRCompression = m_Context.KHR_texture_compression_astc_ldr == 1;
        features.SupportsBCCompression =
            m_Context.EXT_texture_compression_s3tc == 1 || m_Context.ARB_texture_compression_bptc == 1;

        GLint maxImageSamples = 0;
        m_Context.GetIntegerv(GL_MAX_IMAGE_SAMPLES, &maxImageSamples);

        features.SupportShaderStorageImageMultisample = maxImageSamples > 1;

        features.SupportsCubemapArray =
            m_Context.ARB_texture_cube_map_array == 1 || m_Context.EXT_texture_cube_map_array == 1;
        features.SupportsIndependentBlend =
            m_Context.ARB_draw_buffers_blend == 1 || m_Context.EXT_draw_buffers_indexed == 1;
        features.SupportsMeshTaskShaders = m_Context.EXT_mesh_shader == 1;
        features.SupportsDepthBoundsTesting = m_Context.EXT_depth_bounds_test == 1;
#else
        GLint maxImageSamples = 0;
        glGetIntegerv(GL_MAX_IMAGE_SAMPLES, &maxImageSamples);
#endif

        return features;
    }

    const GLubyte *IGLContext::GetString(GLenum name)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        return m_Context.GetString(name);
#else
        return glGetString(name);
#endif
    }

    const GLubyte *IGLContext::GetStringi(GLenum name, GLuint index)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        return m_Context.GetStringi(name, index);
#else
        return glGetStringi(name, index);
#endif
    }

    void IGLContext::PixelStoref(GLenum pname, GLfloat param)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.PixelStoref(pname, param);
#else
        throw std::runtime_error("glPixelStoragef is not supported by WebGL2");
#endif
    }

    void IGLContext::PixelStorei(GLenum pname, GLint param)
    {
        MakeCurrent();

#if !defined(__EMSCRIPTEN__)
        m_Context.PixelStorei(pname, param);
#else
        glPixelStorei(pname, param);
#endif
    }

    bool IGLContext::SupportsSparseTextures()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.ARB_sparse_texture;
#else
        return false;
#endif
    }

    bool IGLContext::SupportsSparseBuffers()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.ARB_sparse_buffer;
#else
        return false;
#endif
    }

    bool IGLContext::SupportsTextureViews()
    {
#if !defined(__EMSCRIPTEN__)
        return m_Context.TextureView != nullptr;
#else
        return false;
#endif
    }
} // namespace Nexus::GL