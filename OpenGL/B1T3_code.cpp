#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <iostream>
#include <cmath>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

// Configuraciones de la pantalla
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

// Shaders usando la arquitectura de atributos intercalados
const char* vertexShaderSource = "#version 330 core\n"
"layout (location = 0) in vec3 aPos;\n"
"layout (location = 1) in vec3 aColor;\n"
"out vec3 ourColor;\n"
"void main()\n"
"{\n"
"   gl_Position = vec4(aPos, 1.0);\n"
"   ourColor = aColor;\n"
"}\0";

const char* fragmentShaderSource = "#version 330 core\n"
"out vec4 FragColor;\n"
"in vec3 ourColor;\n"
"void main()\n"
"{\n"
"   FragColor = vec4(ourColor, 1.0f);\n"
"}\n\0";

int main()
{
    // glfw: Inicialización y configuración
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Angel Barahona - 0503505000", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // glad: Cargar punteros de funciones de OpenGL
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // Compilación del Vertex Shader
    int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    int success;
    char infoLog[512];
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(vertexShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::VERTEX::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // Compilación del Fragment Shader
    int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &success);
    if (!success) {
        glGetShaderInfoLog(fragmentShader, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::FRAGMENT::COMPILATION_FAILED\n" << infoLog << std::endl;
    }

    // Enlace del Shader Program
    int shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(shaderProgram, 512, NULL, infoLog);
        std::cout << "ERROR::SHADER::PROGRAM::LINKING_FAILED\n" << infoLog << std::endl;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // (n=7, r=0.7)
    // se define cada triángulo de forma explícita con sus propios colores.
    // Estructura por fila: X, Y, Z,  R, G, B
    float vertices[] = {
        // TRIÁNGULO 1 - Color: Azul Celeste
         0.000f,  0.000f, 0.0f,  0.0f, 0.8f, 0.8f, // Centro
         0.000f,  0.700f, 0.0f,  0.0f, 0.8f, 0.8f, // P0
        -0.547f,  0.436f, 0.0f,  0.0f, 0.8f, 0.8f, // P1

        // TRIÁNGULO 2 - Color: Rosado
         0.000f,  0.000f, 0.0f,  0.8f, 0.0f, 0.8f, // Centro
        -0.547f,  0.436f, 0.0f,  0.8f, 0.0f, 0.8f, // P1
        -0.682f, -0.155f, 0.0f,  0.8f, 0.0f, 0.8f, // P2

        // TRIÁNGULO 3 - Color: Amarillo
         0.000f,  0.000f, 0.0f,  0.8f, 0.8f, 0.0f, // Centro
        -0.682f, -0.155f, 0.0f,  0.8f, 0.8f, 0.0f, // P2
        -0.304f, -0.631f, 0.0f,  0.8f, 0.8f, 0.0f, // P3

        // TRIÁNGULO 4 - Color: Naranja
         0.000f,  0.000f, 0.0f,  0.9f, 0.5f, 0.1f, // Centro
        -0.304f, -0.631f, 0.0f,  0.9f, 0.5f, 0.1f, // P3
         0.304f, -0.631f, 0.0f,  0.9f, 0.5f, 0.1f, // P4

         // TRIÁNGULO 5 - Color: Morado
          0.000f,  0.000f, 0.0f,  0.5f, 0.2f, 0.8f, // Centro
          0.304f, -0.631f, 0.0f,  0.5f, 0.2f, 0.8f, // P4
          0.682f, -0.155f, 0.0f,  0.5f, 0.2f, 0.8f, // P5

          // TRIÁNGULO 6 - Color: Verde 
           0.000f,  0.000f, 0.0f,  0.4f, 0.8f, 0.2f, // Centro
           0.682f, -0.155f, 0.0f,  0.4f, 0.8f, 0.2f, // P5
           0.547f,  0.436f, 0.0f,  0.4f, 0.8f, 0.2f, // P6

           // TRIÁNGULO 7 - Color: Salmon
            0.000f,  0.000f, 0.0f,  0.9f, 0.3f, 0.4f, // Centro
            0.547f,  0.436f, 0.0f,  0.9f, 0.3f, 0.4f, // P6
            0.000f,  0.700f, 0.0f,  0.9f, 0.3f, 0.4f  // P0
    };

    unsigned int VBO, VAO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // Atributo de Posición (Location = 0)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo de Color (Location = 1)
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Activación única del programa de shaders ya que solo usamos uno
    glUseProgram(shaderProgram);

    // Render Loop
    while (!glfwWindowShouldClose(window))
    {
        // Entrada de usuario
        processInput(window);

        // Renderizado y limpieza de buffer de color
        glClearColor(0.15f, 0.15f, 0.15f, 1.0f); 
        glClear(GL_COLOR_BUFFER_BIT);

        // Pintar el Heptágono
        glBindVertexArray(VAO);
        // Dibujamos los 7 triángulos con un total de 21 vértices (7 * 3)
        glDrawArrays(GL_TRIANGLES, 0, 21);

        // Intercambio de buffers y captura de eventos
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // Liberación de recursos de memoria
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
    glViewport(0, 0, width, height);
}