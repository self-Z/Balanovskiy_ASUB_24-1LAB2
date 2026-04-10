#define GLEW_DLL
#define GLFW_DLL
#include <iostream>
#include <cmath>
#include "GL/glew.h"
#include "GLFW/glfw3.h"

float vertex[] = {
    -0.5f, -0.5f, 0.0f,
     0.5f, -0.5f, 0.0f,
     0.0f,  0.5f, 0.0f
};

int main()
{
    if (!glfwInit()) {
        std::cerr << "ERROR glfwInit" << std::endl;
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* MyWindow = glfwCreateWindow(512, 512, "WINWIN", NULL, NULL);
    if (!MyWindow) {
        glfwTerminate();
        return -2;
    }

    glfwMakeContextCurrent(MyWindow);
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
        std::cerr << "ERROR glewInit" << std::endl;
        return -3;
    }

    // VAO и VBO
    GLuint vbo, vao;
    glGenBuffers(1, &vbo);
    glGenVertexArrays(1, &vao);

    glBindVertexArray(vao);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertex), vertex, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // Шейдеры (без изменений)
    const char* vert_shader =
        "#version 410 core\n"
        "layout (location=0) in vec3 vp;"
        "void main(){"
        "   gl_Position = vec4(vp, 1.0);"
        "}";

    const char* frag_shader =
        "#version 410 core\n"
        "uniform float time;\n"
        "out vec4 myColor;\n"
        "void main() {\n"
        "   float r = (sin(time) + 1.0) / 2.0;\n"
        "   float g = (cos(time * 0.7) + 1.0) / 2.0;\n"
        "   float b = (sin(time * 1.3) + 1.0) / 2.0;\n"
        "   myColor = vec4(r, g, b, 1.0);\n"
        "}\n";

    GLuint vertS = glCreateShader(GL_VERTEX_SHADER);
    GLuint fragS = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(vertS, 1, &vert_shader, NULL);
    glShaderSource(fragS, 1, &frag_shader, NULL);
    glCompileShader(vertS);
    glCompileShader(fragS);

    GLint success;
    GLchar infoLog[512];
    glGetShaderiv(vertS, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertS, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }
    glGetShaderiv(fragS, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragS, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    GLuint shader_program = glCreateProgram();
    glAttachShader(shader_program, vertS);
    glAttachShader(shader_program, fragS);
    glLinkProgram(shader_program);
    glGetProgramiv(shader_program, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shader_program, 512, NULL, infoLog);
        std::cerr << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }

    glDeleteShader(vertS);
    glDeleteShader(fragS);

    GLint timeLocation = glGetUniformLocation(shader_program, "time");

    while (!glfwWindowShouldClose(MyWindow)) {
        float timeValue = glfwGetTime();
        glUseProgram(shader_program);
        glUniform1f(timeLocation, timeValue);

        glClearColor(0.1, 0.1, 0.1, 1.0);
        glClear(GL_COLOR_BUFFER_BIT);

        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);   // <-- ИЗМЕНЕНО

        glfwSwapBuffers(MyWindow);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &vao);
    glDeleteBuffers(1, &vbo);
    glDeleteProgram(shader_program);
    glfwTerminate();
    return 0;
}