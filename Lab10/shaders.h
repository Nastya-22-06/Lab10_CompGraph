#ifndef SHADERS_H
#define SHADERS_H

#include <GL/glew.h>
#include <string>
#include <vector>

// Объявления функций
void ShaderLog(unsigned int shader);
void checkOpenGLerror();
void InitShader();
void InitVBO();
void Draw();
void Release();
void ReleaseShader();
void ReleaseVBO();


// Структура для вершины
struct Vertex {
    GLfloat x;
    GLfloat y;
};

// Исходные коды шейдеров
const std::string VertexShaderSource = R"(
    #version 330 core
    in vec2 coord;
    void main() {
        gl_Position = vec4(coord, 0.0, 1.0); //создание 4-компонентного вектора из 2-компонентного
    }
)";

const std::string FragShaderSource = R"(
    #version 330 core
    out vec4 color;
    void main() {
        color = vec4(0, 1, 0, 1.0);
    }
)";

#endif