#include "app.h"

#define STRINGIZE_DETAIL(x) #x
#define STRINGIZE(x) STRINGIZE_DETAIL(x)

namespace Engine {

static const char* GetCompilerVersion()
{
#if defined(_MSC_VER)
    return "MSVC " STRINGIZE(_MSC_FULL_VER);
#elif defined(__clang__)
    return __VERSION__;
#elif defined(__GNUC__)
    return __VERSION__;
#else
    return "Unknown compiler";
#endif
}

void App::run(std::string filepath, int height, int width, std::string name)
{
    if (!glfwInit()) {
        spdlog::error("Failed to initialize GLFW");
        return;
    }

    spdlog::info("GLFW initialized successfully");

    Window window{height, width, name};
    window.setProperties();
    window.createWindow();

    if (!glewInit()) {
        spdlog::error("Failed to initialize GLEW");
        return;
    }

    spdlog::info("GLEW initialized successfully");

    const char* gpuVendor = reinterpret_cast<const char*>(glGetString(GL_VENDOR));
    const char* gpuRenderer = reinterpret_cast<const char*>(glGetString(GL_RENDERER));
    const char* glVersion = reinterpret_cast<const char*>(glGetString(GL_VERSION));
    const char* glslVersion = reinterpret_cast<const char*>(glGetString(GL_SHADING_LANGUAGE_VERSION));

    spdlog::info("GPU Vendor: {}", gpuVendor ? gpuVendor : "Unknown");
    spdlog::info("GPU Renderer: {}", gpuRenderer ? gpuRenderer : "Unknown");
    spdlog::info("OpenGL Version: {}", glVersion ? glVersion : "Unknown");
    spdlog::info("GLSL Version: {}", glslVersion ? glslVersion : "Unknown");
    spdlog::info("Compiler Version: {}", GetCompilerVersion());

    Chunks chunks{};
    VertexBuffer vertexbuffer{chunks.cubeGeometry, sizeof(chunks.cubeGeometry)};
    IndexBuffer indexbuffer{chunks.cubeConnectivity, sizeof(chunks.cubeConnectivity)};

    Texture texture{};
    texture.loadTexture("/home/lames/Documents/Engine/assets/dirt.png");

    VertexArray vertexArray{};
    vertexArray.Bind();
    vertexArray.LinkAttrib(0, 8 * sizeof(GL_FLOAT), 0);
    vertexArray.Bind();
    vertexArray.LinkAttrib(1, 8 * sizeof(GL_FLOAT), 3 * sizeof(GL_FLOAT));
    vertexArray.Bind();
    vertexArray.LinkAttrib(2, 8 * sizeof(GL_FLOAT), 6 * sizeof(GL_FLOAT));

    Shader shader{filepath};
    shader.ParseShaders();
    shader.CompileShaders();

    Render render;
    window.loop(render, vertexbuffer, indexbuffer, shader, chunks);
}

}
