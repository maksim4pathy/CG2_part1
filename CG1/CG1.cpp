#define GLEW_DLL
#define GLFW_DLL

#include <iostream>
#include "GL\glew.h"
#include "GLFW/glfw3.h"

//шейдеры
const char* vert_shader =
"#version 410 core\n"
"layout (location=0) in vec3 vp;\n"
"void main() {\n"
"gl_Position = vec4( vp, 1.0);\n"
"}\n";

const char* frag_shader =
"#version 410 core\n"
"uniform vec4 ourColor;\n"
"out vec4 frag_colour;\n"
"void main() {\n"
"   frag_colour = ourColor;\n"
"}\n";

//инициализация
int main() {
    GLFWwindow* window;

    if (!glfwInit()) {
        fprintf(stderr, "error: not running GLFW3.\n");
        return 1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    window = glfwCreateWindow(512, 512, "Mainwindow", NULL, NULL);

    if (!window) {
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glewExperimental = GL_TRUE;

    GLenum ret = glewInit();
    if (GLEW_OK != ret) {
        fprintf(stderr, "error: %s\n", glewGetErrorString(ret));
        glfwTerminate(); // Добавлено удаление GLFW
        return 1;
    }

    //данные вершин
    float points[] = { -0.5f, -0.5f, 0.0f,
                    0.5f, -0.5f, 0.0f,
                    0.5f,  0.5f, 0.0f,
                   -0.5f,  0.5f, 0.0f
    };

    GLuint indices[] = {
        0, 1, 2,
        2, 3, 0
    };

    //вывод инфо
    const GLubyte* version_str = glGetString(GL_VERSION);
    const GLubyte* device_str = glGetString(GL_RENDERER);
    fprintf(stdout, "status: using GLEW %s\n", glewGetString(GLEW_VERSION));
    printf("this version openGL running is %s\n", version_str);
    printf("this device openGL running is %s\n", device_str);

    //компиляция шейдеров
    GLuint vs = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vs, 1, &vert_shader, NULL);
    glCompileShader(vs);

    GLuint fs = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fs, 1, &frag_shader, NULL);
    glCompileShader(fs);

    GLuint shader_program = glCreateProgram();
    glAttachShader(shader_program, vs);
    glAttachShader(shader_program, fs);
    glLinkProgram(shader_program);

        // (удалим после линковки)
    glDeleteShader(vs);
    glDeleteShader(fs);

    int vertexColorLocation =
        glGetUniformLocation(shader_program, "ourColor");

    GLuint VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(points), points, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    //основной цикл
    while (!glfwWindowShouldClose(window)) {

        glClearColor(0.8f, 0.2f, 0.7f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_program);

        float timeValue = glfwGetTime();
        float poopValue = (sin(timeValue) / 2) + 0.5;
        glUniform4f(vertexColorLocation, 0.5f, 0.3f, poopValue, 0.2f);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // чистим чистим
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
    glDeleteProgram(shader_program);

    glfwTerminate();
    return 0;
}