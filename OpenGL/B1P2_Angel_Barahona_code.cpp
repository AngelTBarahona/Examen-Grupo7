#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>
#include <algorithm>
#include <learnopengl/shader_s.h> 

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Angel Barahona 0503505000", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    Shader ourShader("shaders/b1p2_vertex.vs", "shaders/b1p2_fragment.fs");

    float vertices[] = {
        // --- TRIÁNGULO AMARILLO ---
         0.0f,  0.4f, 0.0f,    1.000f, 0.780f, 0.000f,
         0.6f,  0.4f, 0.0f,    1.000f, 0.780f, 0.000f,
         0.0f, -0.2f, 0.0f,    1.000f, 0.780f, 0.000f,

         // --- CUADRADO ROJO (Triángulo 1) ---
          0.0f,  0.7f, 0.0f,    0.937f, 0.294f, 0.290f,
          0.3f,  0.7f, 0.0f,    0.937f, 0.294f, 0.290f,
          0.0f,  0.4f, 0.0f,    0.937f, 0.294f, 0.290f,
          // --- CUADRADO ROJO (Triángulo 2) ---
           0.3f,  0.7f, 0.0f,    0.937f, 0.294f, 0.290f,
           0.3f,  0.4f, 0.0f,    0.937f, 0.294f, 0.290f,
           0.0f,  0.4f, 0.0f,    0.937f, 0.294f, 0.290f,

           // --- TRIÁNGULO VERDE CLARO ---
            0.0f,  0.7f, 0.0f,    0.588f, 0.808f, 0.161f,
            0.6f,  0.7f, 0.0f,    0.588f, 0.808f, 0.161f,
            0.3f,  0.9f, 0.0f,    0.588f, 0.808f, 0.161f,

            // --- TRIÁNGULO NARANJA ---
             0.4f,  0.2f, 0.0f,    0.929f, 0.545f, 0.235f,
             0.6f,  0.4f, 0.0f,    0.929f, 0.545f, 0.235f,
             0.8f,  0.2f, 0.0f,    0.929f, 0.545f, 0.235f,

             // --- TRIÁNGULO VERDE OSCURO ---
              0.0f,  0.4f, 0.0f,    0.306f, 0.741f, 0.392f,
             -0.4f,  0.0f, 0.0f,    0.306f, 0.741f, 0.392f,
              0.0f, -0.4f, 0.0f,    0.306f, 0.741f, 0.392f,

              // --- TRIÁNGULO CELESTE ---
               0.3f, -0.7f, 0.0f,    0.361f, 0.686f, 0.929f,
               0.0f, -0.3f, 0.0f,    0.361f, 0.686f, 0.929f,
               0.0f, -0.7f, 0.0f,    0.361f, 0.686f, 0.929f,

               // --- PARALELOGRAMO AZUL OSCURO (Triángulo 1) ---
               -0.38f,  0.02f, 0.0f,  0.396f, 0.435f, 0.831f,
               -0.6f,  -0.3f,  0.0f,  0.396f, 0.435f, 0.831f,
               -0.38f, -0.3f,  0.0f,  0.396f, 0.435f, 0.831f,
               // --- PARALELOGRAMO AZUL OSCURO (Triángulo 2) ---
               -0.6f,  -0.3f,  0.0f,  0.396f, 0.435f, 0.831f,
               -0.6f,  -0.6f,  0.0f,  0.396f, 0.435f, 0.831f,
               -0.38f, -0.3f,  0.0f,  0.396f, 0.435f, 0.831f
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Enlace de Atributos de Posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Enlace de Atributos de Color interpolado
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.85f, 0.85f, 0.85f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ourShader.use();

        // Control de tiempo para la animación diagonal
        float timeValue = glfwGetTime();
        float offsetX = sin(timeValue) * 0.4f;
        float offsetY = -sin(timeValue) * 0.4f;

        // Inyección universal del uniform offset
        int offsetLocation = glGetUniformLocation(ourShader.ID, "offset");
        glUniform2f(offsetLocation, offsetX, offsetY);

        glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES, 0, 27);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);

    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    int side = std::min(width, height);
    glViewport(0, 0, side, side);
}