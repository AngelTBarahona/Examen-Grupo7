#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <learnopengl/shader_s.h>

#define STB_IMAGE_IMPLEMENTATION
#include <learnopengl/stb_image.h>

#include <iostream>
#include <algorithm>
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;

float blendFactor = 0.0f;

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(
        SCR_WIDTH, SCR_HEIGHT,
        "Angel Barahona 0503505000",
        NULL, NULL);
    if (!window) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    Shader ourShader("shaders/vertexshader.vs", "shaders/fragmentshader.fs");

    float vertices[] = {
        // ===================== GRUPO 1 ========================
        // --- TRIANGULO AMARILLO ---
         0.0f,  0.4f, 0.0f,    1.000f, 0.780f, 0.000f,   0.5f, 1.0f,
         0.6f,  0.4f, 0.0f,    1.000f, 0.780f, 0.000f,   1.0f, 1.0f,
         0.0f, -0.2f, 0.0f,    1.000f, 0.780f, 0.000f,   0.5f, 0.0f,

         // --- CUADRADO ROJO (tri 1) ---
          0.0f,  0.7f, 0.0f,    0.937f, 0.294f, 0.290f,   0.0f, 1.0f,
          0.3f,  0.7f, 0.0f,    0.937f, 0.294f, 0.290f,   1.0f, 1.0f,
          0.0f,  0.4f, 0.0f,    0.937f, 0.294f, 0.290f,   0.0f, 0.0f,
          // --- CUADRADO ROJO (tri 2) ---
           0.3f,  0.7f, 0.0f,    0.937f, 0.294f, 0.290f,   1.0f, 1.0f,
           0.3f,  0.4f, 0.0f,    0.937f, 0.294f, 0.290f,   1.0f, 0.0f,
           0.0f,  0.4f, 0.0f,    0.937f, 0.294f, 0.290f,   0.0f, 0.0f,

           // --- TRIANGULO VERDE CLARO ---
            0.0f,  0.7f, 0.0f,    0.588f, 0.808f, 0.161f,   0.0f, 0.0f,
            0.6f,  0.7f, 0.0f,    0.588f, 0.808f, 0.161f,   1.0f, 0.0f,
            0.3f,  0.9f, 0.0f,    0.588f, 0.808f, 0.161f,   0.5f, 1.0f,

            // --- TRIANGULO NARANJA ---
             0.4f,  0.2f, 0.0f,    0.929f, 0.545f, 0.235f,   0.0f, 0.0f,
             0.6f,  0.4f, 0.0f,    0.929f, 0.545f, 0.235f,   0.5f, 1.0f,
             0.8f,  0.2f, 0.0f,    0.929f, 0.545f, 0.235f,   1.0f, 0.0f,

             // ===================== GRUPO 2 ========================
             // --- TRIANGULO VERDE OSCURO ---
              0.0f,  0.4f, 0.0f,    0.306f, 0.741f, 0.392f,   0.5f, 1.0f,
             -0.4f,  0.0f, 0.0f,    0.306f, 0.741f, 0.392f,   0.0f, 0.5f,
              0.0f, -0.4f, 0.0f,    0.306f, 0.741f, 0.392f,   0.5f, 0.0f,

              // --- TRIANGULO CELESTE ---
               0.3f, -0.7f, 0.0f,    0.361f, 0.686f, 0.929f,   1.0f, 0.0f,
               0.0f, -0.3f, 0.0f,    0.361f, 0.686f, 0.929f,   0.5f, 1.0f,
               0.0f, -0.7f, 0.0f,    0.361f, 0.686f, 0.929f,   0.0f, 0.0f,

               // --- PARALELOGRAMO AZUL (tri 1) ---
               -0.38f,  0.02f, 0.0f,  0.396f, 0.435f, 0.831f,   1.0f, 1.0f,
               -0.6f,  -0.3f,  0.0f,  0.396f, 0.435f, 0.831f,   0.0f, 0.5f,
               -0.38f, -0.3f,  0.0f,  0.396f, 0.435f, 0.831f,   1.0f, 0.5f,
               // --- PARALELOGRAMO AZUL (tri 2) ---
               -0.6f,  -0.3f,  0.0f,  0.396f, 0.435f, 0.831f,   0.0f, 0.5f,
               -0.6f,  -0.6f,  0.0f,  0.396f, 0.435f, 0.831f,   0.0f, 0.0f,
               -0.38f, -0.3f,  0.0f,  0.396f, 0.435f, 0.831f,   1.0f, 0.5f
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    stbi_set_flip_vertically_on_load(true);

    auto loadTex = [](const char* path) -> unsigned int {
        unsigned int tex;
        glGenTextures(1, &tex);
        glBindTexture(GL_TEXTURE_2D, tex);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        int w, h, ch;
        unsigned char* data = stbi_load(path, &w, &h, &ch, 3);
        if (data) {
            glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, w, h, 0, GL_RGB, GL_UNSIGNED_BYTE, data);
            glGenerateMipmap(GL_TEXTURE_2D);
            std::cout << "Textura OK: " << path << " (" << w << "x" << h << ")" << std::endl;
        }
        else {
            std::cout << "ERROR cargando: " << path << " -> " << stbi_failure_reason() << std::endl;
        }
        stbi_image_free(data);
        return tex;
        };

    unsigned int texDiaSoleado = loadTex("textures/DiaSoleado.jpeg");
    unsigned int texAgua = loadTex("textures/Agua.jpg");
    unsigned int texDiaNevado = loadTex("textures/DiaNevado.jpg");
    unsigned int texHielo = loadTex("textures/Hielo.jpg");

    ourShader.use();
    ourShader.setInt("texture1", 0);  
    ourShader.setInt("texture2", 1);  
    ourShader.setInt("texture3", 2);  
    ourShader.setInt("texture4", 3);  

  
    while (!glfwWindowShouldClose(window))
    {
        processInput(window);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        ourShader.use();

        // Movimiento vertical senoidal
        float offsetY = sinf((float)glfwGetTime()) * 0.5f;
        ourShader.setFloat("offsetY", offsetY);

        ourShader.setFloat("blendFactor", blendFactor);

        glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, texDiaSoleado);
        glActiveTexture(GL_TEXTURE2); glBindTexture(GL_TEXTURE_2D, texAgua);
        glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, texDiaNevado);
        glActiveTexture(GL_TEXTURE3); glBindTexture(GL_TEXTURE_2D, texHielo);

        glBindVertexArray(VAO);

        // Grupo 1
        ourShader.setInt("activeGroup", 1);
        glDrawArrays(GL_TRIANGLES, 0, 15);

        // Grupo 2
        ourShader.setInt("activeGroup", 2);
        glDrawArrays(GL_TRIANGLES, 15, 12);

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

    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
    {
        blendFactor += 0.002f;
        if (blendFactor > 1.0f) blendFactor = 1.0f;
    }
    else if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
    {
        blendFactor -= 0.002f;
        if (blendFactor < 0.0f) blendFactor = 0.0f;
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    int side = std::min(width, height);
    glViewport(0, 0, side, side);
}