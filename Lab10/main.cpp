#include <SFML/Window.hpp>
#include <GL/glew.h>
#include <iostream>
#include <vector>
#include "shaders.h"


GLuint Program;
GLuint Attrib_vertex;
GLuint VBO;


void ShaderLog(unsigned int shader) {
    int infologLen = 0;
    glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infologLen);
    if (infologLen > 1) {
        int charsWritten = 0;
        //запишет текст ошибки.
        std::vector<char> infoLog(infologLen);
        glGetShaderInfoLog(shader, infologLen, &charsWritten, infoLog.data());
        std::cout << "InfoLog: " << infoLog.data() << std::endl;
    }
}

// Функция проверки ошибок 
void checkOpenGLerror() {
    GLenum errCode;
    while ((errCode = glGetError()) != GL_NO_ERROR) {
        std::string error;
        switch (errCode) {
        case GL_INVALID_ENUM: error = "INVALID_ENUM"; break;
        case GL_INVALID_VALUE: error = "INVALID_VALUE"; break;
        case GL_INVALID_OPERATION: error = "INVALID_OPERATION"; break;
        case GL_OUT_OF_MEMORY: error = "OUT_OF_MEMORY"; break;
        default: error = "UNKNOWN_ERROR"; break;
        }
        std::cout << "OpenGL error: " << error << " (" << errCode << ")" << std::endl;
    }
}

// Инициализация шейдеров
void InitShader() {
    // Создаем вершинный шейдер
           //ID шейдера //создающая пустой объект шейдера
    GLuint vShader = glCreateShader(GL_VERTEX_SHADER);
    const char* vSource = VertexShaderSource.c_str();
    glShaderSource(vShader, 1, &vSource, NULL);
    glCompileShader(vShader);
    std::cout << "Vertex shader log:" << std::endl;
    ShaderLog(vShader);

    // Создаем фрагментный шейдер
    GLuint fShader = glCreateShader(GL_FRAGMENT_SHADER);
    const char* fSource = FragShaderSource.c_str();
    glShaderSource(fShader, 1, &fSource, NULL);
    glCompileShader(fShader);
    std::cout << "Fragment shader log:" << std::endl;
    ShaderLog(fShader);

    // Создаем шейдерную программу
    // ID программы
    Program = glCreateProgram();
    glAttachShader(Program, vShader);//связывает скомпилированный вершинный шейдер с программой
    glAttachShader(Program, fShader);
    glLinkProgram(Program);//связывает вместе все прикреплённые шейдеры

    // Проверяем линковку
    int link_ok;
    glGetProgramiv(Program, GL_LINK_STATUS, &link_ok);
    if (!link_ok) {
        std::cout << "Error attaching shaders" << std::endl;
        return;
    }

    // Получаем ID атрибута
    const char* attr_name = "coord";
    //возвращает индекс атрибутной переменной
    Attrib_vertex = glGetAttribLocation(Program, attr_name);
    if (Attrib_vertex == -1) {
        std::cout << "Could not bind attrib " << attr_name << std::endl;
        return;
    }

    // Удаляем шейдеры после линковки
    glDeleteShader(vShader);
    glDeleteShader(fShader);

    checkOpenGLerror();
}

// Инициализация вершинного буфера
void InitVBO() {
                    //куда запишется ID созданного буфера
    glGenBuffers(1, &VBO);

    // Вершины треугольника
    Vertex triangle[3] = {
        { -1.0f, -1.0f },  // левая нижняя
        { 0.0f, 1.0f },    // верхняя середина
        { 1.0f, -1.0f }    // правая нижняя
    };
      
    //Все последующие операции с GL_ARRAY_BUFFER будут применяться к нашему VBO
           //тип буфера (для хранения вершинных атрибутов)
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    //выделения памяти и копирования данных
    glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);
    glBindBuffer(GL_ARRAY_BUFFER, 0); // Отвязка буфера

    checkOpenGLerror();
}


void Draw() {
                 //ID программы
    glUseProgram(Program);
    //активирует указанный атрибут вершины
    glEnableVertexAttribArray(Attrib_vertex);

    glBindBuffer(GL_ARRAY_BUFFER, VBO); 
     
    //Читай из текущего буфера данные: каждая вершина состоит из 2-х float значений,передавай их в атрибут с индексом Attrib_vertex
                                                //нормализовать ли данные (нет)
    glVertexAttribPointer(Attrib_vertex, 2, GL_FLOAT, GL_FALSE, 0, 0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    // Команда отрисовки
                              // начальный индекс в массиве вершин
    glDrawArrays(GL_TRIANGLES, 0, 3);

    glDisableVertexAttribArray(Attrib_vertex);
    glUseProgram(0);

    checkOpenGLerror();
}

// Освобождение ресурсов шейдеров
void ReleaseShader() {
    glUseProgram(0);
    glDeleteProgram(Program);
}

// Освобождение VBO
void ReleaseVBO() {
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glDeleteBuffers(1, &VBO);
}

// Общее освобождение ресурсов
void Release() {
    ReleaseShader();
    ReleaseVBO();
}

// Инициализация всех ресурсов
void Init() {
    InitShader();
    InitVBO();
}

int main() {
    // Создаем окно SFML
    sf::Window window(sf::VideoMode(600, 600),
        "Green Triangle - Lab 10",
        sf::Style::Default,
        sf::ContextSettings(24));
    //Синхронизирует частоту кадров с частотой обновления монитора
    window.setVerticalSyncEnabled(true);
    window.setActive(true);

    // Инициализируем GLEW
    GLenum glewStatus = glewInit();
    if (glewStatus != GLEW_OK) {
        std::cout << "GLEW init error: " << glewGetErrorString(glewStatus) << std::endl;
        return -1;
    }

    // Инициализируем ресурсы
    Init();

    // Основной цикл
    while (window.isOpen()) {
        // Обработка событий
        sf::Event event;
        //получает следующее событие из очереди
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
            }
            else if (event.type == sf::Event::Resized) {
                glViewport(0, 0, event.size.width, event.size.height);
            }
        }

        // Очистка экрана черным цветом
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // Отрисовка треугольника
        Draw();

        // Отображение на экране
        window.display();
    }

    // Освобождение ресурсов
    Release();

    return 0;
}