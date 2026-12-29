#pragma once

namespace Engine {
    class Texture {
        public:
            Texture();
            ~Texture();

            unsigned int loadTexture(const char* filepath);
            unsigned int getId() const;

        private:
            unsigned int textureId;
    };
}
