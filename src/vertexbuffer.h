#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <spdlog/spdlog.h>

namespace Engine {
    class VertexBuffer {
        public:
            VertexBuffer(float data[], unsigned int size);
            VertexBuffer(glm::vec3 *data, unsigned int size);
            ~VertexBuffer();

            void Bind();
            void Unbind();

        private:
            unsigned int renderId;
    };
}