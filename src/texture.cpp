#include "texture.h"

#include "include/GL/glew.h"
#include "include/spdlog/spdlog.h"
#include "stb_image.h"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

namespace Engine {

Texture::Texture()
    : textureId(0)
{
}

Texture::~Texture()
{
    if (textureId != 0) {
        glDeleteTextures(1, &textureId);
    }
}

unsigned int Texture::loadTexture(const char* filepath)
{
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_MIRRORED_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    int texWidth, texHeight, nrChannels;
    unsigned char* data = stbi_load(filepath, &texWidth, &texHeight, &nrChannels, 0);
    if (data) {
        GLenum format = GL_RGB;
        const char* formatName = "RGB";
        if (nrChannels == 1) {
            format = GL_RED;
            formatName = "RED";
        } else if (nrChannels == 3) {
            format = GL_RGB;
            formatName = "RGB";
        } else if (nrChannels == 4) {
            format = GL_RGBA;
            formatName = "RGBA";
        } else {
            spdlog::warn("Texture '{}' has {} channels; using RGB format", filepath, nrChannels);
        }

        spdlog::info("Loaded texture '{}' [id={}, {}x{}, channels={}, format={}]",
                     filepath, textureId, texWidth, texHeight, nrChannels, formatName);
        glTexImage2D(GL_TEXTURE_2D, 0, format, texWidth, texHeight, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    } else {
        spdlog::error("Failed to load texture '{}'", filepath);
    }
    stbi_image_free(data);

    glBindTexture(GL_TEXTURE_2D, textureId);
    return textureId;
}

unsigned int Texture::getId() const
{
    return textureId;
}

}
