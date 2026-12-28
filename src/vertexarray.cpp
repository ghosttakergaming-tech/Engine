#include "vertexarray.h"
#include "include/GL/glew.h"

namespace Engine {

VertexArray::VertexArray()
{
    glGenVertexArrays(1, &renderId);
}

VertexArray::~VertexArray()
{
    glDeleteVertexArrays(1, &renderId);
}

void VertexArray::LinkAttrib(unsigned int index, unsigned int stride, unsigned long offset)
{
    glVertexAttribPointer(index, 3, GL_FLOAT, GL_FALSE, stride, (const void*)offset);
    glEnableVertexAttribArray(index);
}

void VertexArray::Bind()
{
    glBindVertexArray(renderId);
}

void VertexArray::Unbind()
{
    glBindVertexArray(0);
}

}
