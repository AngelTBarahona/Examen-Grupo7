#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <learnopengl/shader.h>
#include <learnopengl/camera.h>

#define STB_IMAGE_IMPLEMENTATION
#include <learnopengl/stb_image.h>

#include <iostream>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

Camera camera(glm::vec3(0.0f, 2.0f, 8.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool  firstMouse = true;
float deltaTime = 0.0f;
float lastFrame = 0.0f;

int main()
{
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Adayely Rochina - 1752159028", NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    glEnable(GL_DEPTH_TEST);

    // Inicializamos ambos programas de Shaders de manera coherente
    Shader ourShader("shaders/shader_RochinaA.vs", "shaders/shader_RochinaA.fs");
    Shader sunShader("shaders/shader_RochinaA_lightcube.vs", "shaders/shader_RochinaA_lightcube.fs");

    // Formato: Posicion (3f), Normales (3f), Coordenadas de Textura (2f) = Stride de 8 floats
    float verticesPersonaje[] = {
        // Cara Trasera (Normal: 0, 0, -1)
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.1467f, 0.5063f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3500f, 0.5063f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3500f, 0.6864f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3500f, 0.6864f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.1467f, 0.6864f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.1467f, 0.5063f,

        // Cara Frontal (Normal: 0, 0, 1)
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.5511f, 0.5063f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.7533f, 0.5063f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.7533f, 0.6864f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.7533f, 0.6864f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.5511f, 0.6864f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.5511f, 0.5063f,

        // Cara Izquierda (Normal: -1, 0, 0)
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.5511f, 0.6864f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.3500f, 0.6864f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.3500f, 0.5063f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.3500f, 0.5063f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.5511f, 0.5063f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.5511f, 0.6864f,

        // Cara Derecha (Normal: 1, 0, 0)
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.7533f, 0.6864f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9567f, 0.6850f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9567f, 0.5077f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9567f, 0.5077f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.7533f, 0.5063f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.7533f, 0.6864f,

         // Cara Inferior (Normal: 0, -1, 0)
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.5511f, 0.5063f,
          0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.7533f, 0.5063f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.7533f, 0.2504f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.7533f, 0.2504f,
         -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.5511f, 0.2504f,
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.5511f, 0.5063f,

         // Cara Superior (Normal: 0, 1, 0)
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.5511f, 0.9423f,
          0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.7533f, 0.9423f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.7533f, 0.6864f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.7533f, 0.6864f,
         -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.5511f, 0.6864f,
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.5511f, 0.9423f,
    };

    float verticesPersonaje2[] = {
        //Cara Trasera (Normal: 0, 0, -1)
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3848f, 0.2419f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6272f, 0.2419f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6272f, 0.4636f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6272f, 0.4636f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3848f, 0.4636f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3848f, 0.2419f,

        //Cara Frontal (Normal: 0, 0, 1)
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3848f, 0.6840f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6272f, 0.6840f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6272f, 0.9045f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6272f, 0.9045f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3848f, 0.9045f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3848f, 0.6840f,

        //Cara Izquierda (Normal: -1, 0, 0)
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.8717f, 0.4636f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.8717f, 0.6840f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.6272f, 0.6840f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.6272f, 0.6840f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.6272f, 0.4636f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.8717f, 0.4636f,

        //Cara Derecha (Normal: 1, 0, 0)
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.3848f, 0.4636f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.3848f, 0.6840f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.1424f, 0.6840f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.1424f, 0.6840f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.1424f, 0.4636f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.3848f, 0.4636f,

         //Cara Inferior (Normal: 0, -1, 0)
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.3848f, 0.6840f,
         0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.6272f, 0.6840f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.6272f, 0.4636f,
         0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.6272f, 0.4636f,
        -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.3848f, 0.4636f,
        -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.3848f, 0.6840f,

        //Cara Superior (Normal: 0, 1, 0)
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.3848f, 0.2419f,
         0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.6272f, 0.2419f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.6272f, 0.0217f,
         0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.6272f, 0.0217f,
        -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.3848f, 0.0217f,
        -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.3848f, 0.2419f
    };

    float verticesPiso[] = {
        // Cara Trasera (Normal: 0, 0, -1)
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3460f, 0.0066f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6256f, 0.0066f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6256f, 0.2421f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6256f, 0.2421f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3460f, 0.2421f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3460f, 0.0066f,

        // Cara Frontal (Normal: 0, 0, 1)
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3460f, 0.4749f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6256f, 0.4749f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6256f, 0.7090f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6256f, 0.7090f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3460f, 0.7011f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3460f, 0.4749f,

        // Cara Izquierda (Normal: -1, 0, 0)
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.3460f, 0.7011f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0648f, 0.7011f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0648f, 0.4762f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.0648f, 0.4762f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.3460f, 0.4749f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.3460f, 0.7011f,

        // Cara Derecha (Normal: 1, 0, 0)
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.6256f, 0.7090f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9052f, 0.7090f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9052f, 0.4762f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9052f, 0.4762f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.6256f, 0.4749f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.6256f, 0.7090f,

         // Cara Inferior (Normal: 0, -1, 0)
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.3460f, 0.4749f,
          0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.6256f, 0.4749f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.6256f, 0.2421f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.6256f, 0.2421f,
         -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.3460f, 0.2421f,
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.3460f, 0.4749f,

         // Cara Superior (Normal: 0, 1, 0)
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.3460f, 0.9444f,
          0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.6256f, 0.9444f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.6256f, 0.7090f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.6256f, 0.7090f,
         -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.3460f, 0.7011f,
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.3460f, 0.9444f,
    };

    // Configurando los atributos del VAO con el nuevo stride de 8 * sizeof(float)
    unsigned int VAO_P, VBO_P;
    glGenVertexArrays(1, &VAO_P);
    glGenBuffers(1, &VBO_P);
    glBindVertexArray(VAO_P);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_P);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesPersonaje), verticesPersonaje, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); // Normales
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float))); // Texturas
    glEnableVertexAttribArray(2);

    unsigned int VAO_P2, VBO_P2;
    glGenVertexArrays(1, &VAO_P2);
    glGenBuffers(1, &VBO_P2);
    glBindVertexArray(VAO_P2);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_P2);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesPersonaje2), verticesPersonaje2, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); // Normales
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float))); // Texturas
    glEnableVertexAttribArray(2);

    unsigned int VAO_F, VBO_F;
    glGenVertexArrays(1, &VAO_F);
    glGenBuffers(1, &VBO_F);
    glBindVertexArray(VAO_F);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_F);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesPiso), verticesPiso, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float))); // Normales
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float))); // Texturas
    glEnableVertexAttribArray(2);

    // Creamos un VAO para el cubo de luz (Sol) que reusa las posiciones de verticesPersonaje (solo pos a location 0)
    unsigned int lightCubeVAO;
    glGenVertexArrays(1, &lightCubeVAO);
    glBindVertexArray(lightCubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO_P); // Reutilizamos VBO_P
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    int width, height, nrChannels;
    unsigned char* data = nullptr;
    stbi_set_flip_vertically_on_load(true);

    // Textura 1
    unsigned int texture1;
    glGenTextures(1, &texture1);
    glBindTexture(GL_TEXTURE_2D, texture1);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    data = stbi_load("textures/texture_model.png", &width, &height, &nrChannels, 0);
    if (data) {
        GLenum fmt = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, fmt, width, height, 0, fmt, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    stbi_image_free(data);

    // Textura 2
    unsigned int texture2;
    glGenTextures(1, &texture2);
    glBindTexture(GL_TEXTURE_2D, texture2);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    data = stbi_load("textures/texture_floor.png", &width, &height, &nrChannels, 0);
    if (data) {
        GLenum fmt = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, fmt, width, height, 0, fmt, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    stbi_image_free(data);

    // Textura 3
    unsigned int texture3;
    glGenTextures(1, &texture3);
    glBindTexture(GL_TEXTURE_2D, texture3);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    data = stbi_load("textures/texture_model_2.png", &width, &height, &nrChannels, 0);
    if (data) {
        GLenum fmt = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, fmt, width, height, 0, fmt, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    stbi_image_free(data);

    ourShader.use();
    ourShader.setInt("texture1", 0);

    const int GRID = 16;
    glm::vec3 floorPositions[GRID * GRID];
    int idx = 0;
    for (int r = 0; r < GRID; r++)
        for (int c = 0; c < GRID; c++)
            floorPositions[idx++] = glm::vec3((float)(c - GRID / 2), -1.0f, (float)(r - GRID / 2));

    glm::vec3 marioPositions[] = {
        glm::vec3(0.0f, 0.0f,  0.0f),
        glm::vec3(-2.5f, 0.0f,  0.0f),
        glm::vec3(2.5f, 0.0f,  0.0f),
    };

    glm::vec3 pajaroPositions[] = {
        glm::vec3(-1.0f, 3.0f, 3.0f),
        glm::vec3(-1.0f, 2.0f, 0.0f),
        glm::vec3(1.0f, 3.0f, 1.0f),
    };

    const float ballRadius = 0.5f;

    // Render loop
    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = (float)glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;
        processInput(window);

        float t = (float)glfwGetTime();

        // 1. Simular la órbita circular del sol (Ciclo de día y noche sobre ejes Y y Z)
        float lightSpeed = 0.4f;
        glm::vec3 lightPos = glm::vec3(2.0f, sin(t * lightSpeed) * 14.0f, cos(t * lightSpeed) * 14.0f);

        // 2. Oscurecer/Aclarar dinámicamente el fondo del cielo dependiendo de la altura del Sol
        float factorCielo = glm::clamp(sin(t * lightSpeed), 0.0f, 1.0f);
        // Interpolación entre noche estrellada/oscura y cielo azul claro
        glm::vec3 colorCielo = glm::mix(glm::vec3(0.01f, 0.02f, 0.05f), glm::vec3(0.45f, 0.75f, 0.95f), factorCielo);
        glClearColor(colorCielo.x, colorCielo.y, colorCielo.z, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // --- Renderizar Objetos Escena ---
        ourShader.use();
        ourShader.setVec3("lightPos", lightPos);
        ourShader.setVec3("viewPos", camera.Position);

        // Cambiar tonalidad del color de la luz solar (más cálida/atardecer o nula de noche)
        glm::vec3 lightColor = glm::mix(glm::vec3(0.1f, 0.1f, 0.15f), glm::vec3(1.0f, 0.95f, 0.85f), factorCielo);
        ourShader.setVec3("lightColor", lightColor);

        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);

        glActiveTexture(GL_TEXTURE0);

        // ---- Dibujar PISO ----
        glBindTexture(GL_TEXTURE_2D, texture2);
        glBindVertexArray(VAO_F);
        for (int i = 0; i < GRID * GRID; i++) {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, floorPositions[i]);
            ourShader.setMat4("model", model);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        // ---- Dibujar PERSONAJE 1 ----
        glBindTexture(GL_TEXTURE_2D, texture1);
        glBindVertexArray(VAO_P);
        for (int i = 0; i < 3; i++) {
            glm::mat4 model = glm::mat4(1.0f);
            if (i == 1) {
                float dist = 2.0f * sin(t);
                float angle = -dist / ballRadius;
                model = glm::translate(model, marioPositions[i] + glm::vec3(dist, 0.0f, 0.0f));
                model = glm::rotate(model, angle, glm::vec3(0.0f, 0.0f, 1.0f));
            }
            else if (i == 2) {
                float dist = 2.0f * sin(t);
                float angle = dist / ballRadius;
                model = glm::translate(model, marioPositions[i] + glm::vec3(0.0f, 0.0f, dist));
                model = glm::rotate(model, angle, glm::vec3(1.0f, 0.0f, 0.0f));
            }
            else {
                model = glm::translate(model, marioPositions[i]);
            }
            ourShader.setMat4("model", model);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        // ---- Dibujar PERSONAJE 2 ----
        glBindTexture(GL_TEXTURE_2D, texture3);
        glBindVertexArray(VAO_P2);
        for (int i = 0; i < 3; i++) {
            glm::mat4 model2 = glm::mat4(1.0f);
            if (i == 0) {
                model2 = glm::rotate(model2, t, glm::vec3(0.0f, 1.0f, 0.0f));
                model2 = glm::translate(model2, pajaroPositions[i]);
            }
            else if (i == 1) {
                model2 = glm::translate(model2, glm::vec3(pajaroPositions[i].x, pajaroPositions[i].y + sin(t) * 0.5f, pajaroPositions[i].z));
            }
            else {
                model2 = glm::translate(model2, glm::vec3(pajaroPositions[i].x + sin(t) * 2.0f, pajaroPositions[i].y, pajaroPositions[i].z));
            }
            ourShader.setMat4("model", model2);
            glDrawArrays(GL_TRIANGLES, 0, 36);
        }

        // ---- 3. DIBUJAR EL CUBO DEL SOL USANDO LOS SHADERS DE LIGHTCUBE ----
        sunShader.use();
        sunShader.setMat4("projection", projection);
        sunShader.setMat4("view", view);
        glm::mat4 modelSun = glm::mat4(1.0f);
        modelSun = glm::translate(modelSun, lightPos);
        modelSun = glm::scale(modelSun, glm::vec3(1.2f)); // Escala del sol
        sunShader.setMat4("model", modelSun);
        // Si el sol se oculta por completo, cambiamos su color a un tono apagado
        sunShader.setVec3("sunColor", factorCielo > 0.0f ? glm::vec3(1.0f, 0.95f, 0.6f) : glm::vec3(0.2f, 0.2f, 0.25f));

        glBindVertexArray(lightCubeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(1, &VAO_P);
    glDeleteBuffers(1, &VBO_P);
    glDeleteVertexArrays(1, &VAO_P2);
    glDeleteBuffers(1, &VBO_P2);
    glDeleteVertexArrays(1, &VAO_F);
    glDeleteBuffers(1, &VBO_F);
    glDeleteVertexArrays(1, &lightCubeVAO);
    glDeleteTextures(1, &texture1);
    glDeleteTextures(1, &texture2);
    glDeleteTextures(1, &texture3);
    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        camera.ProcessKeyboard(FORWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        camera.ProcessKeyboard(BACKWARD, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        camera.ProcessKeyboard(LEFT, deltaTime);
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        camera.ProcessKeyboard(RIGHT, deltaTime);
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse) { lastX = (float)xpos; lastY = (float)ypos; firstMouse = false; }
    float xo = (float)xpos - lastX, yo = lastY - (float)ypos;
    lastX = (float)xpos; lastY = (float)ypos;
    camera.ProcessMouseMovement(xo, yo);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll((float)yoffset);
}