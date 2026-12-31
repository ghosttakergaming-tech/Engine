#pragma once

#include "iostream"

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <spdlog/spdlog.h>

namespace Engine {

    class Shader {
        public:
            Shader();
            ~Shader();

            void CompileShaders();
            void UseShaders();
            unsigned int getProgram();
            void setUniform4f(std::string name, float v1, float v2, float v3, float v4);
            void setUniformMat4f(std::string name, glm::mat4 value);
            void setUniformVec3(std::string name, glm::vec3 value);
            void setUniformVec2(std::string name, glm::vec2 value);
        private:
            unsigned int vertexShader;
            unsigned int fragmentShader;
            unsigned int shaderProgram;

            void TestShaders(unsigned int shader);
    };
}