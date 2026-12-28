#include "vertexbuffer.h"
#include "include/GL/glew.h"

namespace Engine {

VertexBuffer::VertexBuffer(float data[], unsigned int size)
{
    glGenBuffers(1, &renderId);
    glBindBuffer(GL_ARRAY_BUFFER, renderId);
    glBufferData(GL_ARRAY_BUFFER, size, data, GL_STATIC_DRAW);
}

VertexBuffer::VertexBuffer(glm::vec3 *data, unsigned int size)
{
    glGenBuffers(1, &renderId);
    glBindBuffer(GL_ARRAY_BUFFER, renderId);
    glBufferData(GL_ARRAY_BUFFER, size, &data[0], GL_STATIC_DRAW);
}

VertexBuffer::~VertexBuffer()
{
    glDeleteBuffers(1, &renderId);
}

void VertexBuffer::Bind()
{
    glBindBuffer(GL_ARRAY_BUFFER, renderId);
}

void VertexBuffer::Unbind()
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}

}
