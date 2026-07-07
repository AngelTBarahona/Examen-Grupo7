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
void processInput(GLFWwindow *window);

int SCR_WIDTH= 800;
int SCR_HEIGHT= 600;

// camara
Camera camera(glm::vec3(0.0f, 0.0f, 3.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;	// tiempo entre el frame actual y el anterior
float lastFrame = 0.0f;

// fuente de luz
glm::vec3 lightPos(1.2f, 1.0f, 2.0f);

int main()
{
    // inicialización de GLFW
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw creacion de la ventana
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Angel Barahona - 0503505000", NULL, NULL);
    if (window == NULL)
    {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetCursorPosCallback(window, mouse_callback);
    glfwSetScrollCallback(window, scroll_callback);

    // capturar el mouse en la pantalla
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // buscar los punteros de las funciones
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // estado global de open gl
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // shaders de iluminacion
    Shader lightingShader("shaders/tareab2t4_shader.vs", "shaders/tareab2t4_shader.fs");
    Shader lightCubeShader("shaders/tareab2t4_shader_lightcube.vs", "shaders/tareab2t4_shader_lightcube.fs");

    // cada fila contiene 8 elementos: posicion, normales, textura
    float verticesPiso[] = {
        // posiciones,        normales     coordenadas UV 
        // cara trasera - tierra
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.012f, 0.345f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.238f, 0.345f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.238f, 0.654f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.238f, 0.654f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.012f, 0.654f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.012f, 0.345f,

        // cara delantera - tierra
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.512f, 0.345f,
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.738f, 0.345f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.738f, 0.654f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.738f, 0.654f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.512f, 0.654f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.512f, 0.345f,

        // cara izquierda - tierra
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.262f, 0.654f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.488f, 0.654f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.488f, 0.345f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.488f, 0.345f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.262f, 0.345f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.262f, 0.654f,

        // cara derecha - tierra
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.762f, 0.654f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.988f, 0.654f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.988f, 0.345f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.988f, 0.345f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.762f, 0.345f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.762f, 0.654f,

         // cara inferior - tierra
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.262f, 0.012f,
          0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.488f, 0.012f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.488f, 0.321f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.488f, 0.321f,
         -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.262f, 0.321f,
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.262f, 0.012f,

         // cara superior - fango
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.262f, 0.678f,
          0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.488f, 0.678f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.488f, 0.988f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.488f, 0.988f,
         -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.262f, 0.988f,
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.262f, 0.678f
    };

    float verticesBowserCuerpo[] = {
        // posiciones,        normales      coordenadas UV

        // cara frontal abdomen
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.253f, 0.198f, 
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.379f, 0.198f, 
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.379f, 0.395f,
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.379f, 0.395f,
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.253f, 0.395f,
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.253f, 0.198f,

        // cara trasa caparazon
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.005f, 0.175f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.128f, 0.175f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.128f, 0.395f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.128f, 0.395f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.005f, 0.395f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.005f, 0.175f,

        // cara izquierda cuerpo amarillo
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.253f, 0.395f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.128f, 0.395f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.128f, 0.175f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.128f, 0.175f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.253f, 0.175f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.253f, 0.395f,

        // cara derecha cuerpo amarillo
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.379f, 0.395f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.500f, 0.395f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.500f, 0.175f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.500f, 0.175f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.379f, 0.175f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.379f, 0.395f,

         // cara inferior cuerpo amarillo
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.260f, 0.015f,
          0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.365f, 0.015f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.365f, 0.198f, 
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.365f, 0.198f,
         -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.260f, 0.198f,
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.260f, 0.015f,

         // --- CARA SUPERIOR (Hombros amarillos) ---
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.253f, 0.395f,
          0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.379f, 0.395f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.379f, 0.465f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.379f, 0.465f,
         -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.253f, 0.465f,
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.253f, 0.395f
    };

    float verticesBowserPies[] = {
        // posiciones,        normal,            UV
        // cara frontal
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.2823f, 0.0525f,
         0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.3260f, 0.0525f,
         0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.3260f, 0.1814f,
         0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.3260f, 0.1814f,
        -0.5f,  0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.2823f, 0.1814f,
        -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f,  0.2823f, 0.0525f,

        // cara trasera
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f, 0.2823f, 0.0525f,
        -0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f, 0.2823f, 0.1814f,
         0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f, 0.3260f, 0.1814f,
         0.5f,  0.5f, -0.5f,  0.0f, 0.0f, -1.0f, 0.3260f, 0.1814f,
         0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f, 0.3260f, 0.0525f,
        -0.5f, -0.5f, -0.5f,  0.0f, 0.0f, -1.0f, 0.2823f, 0.0525f,

        // cara izquierda
        -0.5f,  0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 0.2823f, 0.1814f,
        -0.5f,  0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.3260f, 0.1814f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.3260f, 0.0525f,
        -0.5f, -0.5f, -0.5f, -1.0f, 0.0f, 0.0f, 0.3260f, 0.0525f,
        -0.5f, -0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 0.2823f, 0.0525f,
        -0.5f,  0.5f,  0.5f, -1.0f, 0.0f, 0.0f, 0.2823f, 0.1814f,

        // cara derecha
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.2823f, 0.1814f,
         0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.2823f, 0.0525f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f, 0.3260f, 0.0525f,
         0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f, 0.3260f, 0.0525f,
         0.5f,  0.5f, -0.5f,  1.0f, 0.0f, 0.0f, 0.3260f, 0.1814f,
         0.5f,  0.5f,  0.5f,  1.0f, 0.0f, 0.0f, 0.2823f, 0.1814f,

         // cara superior
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.2823f, 0.0525f,
         0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.3260f, 0.0525f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.3260f, 0.1814f,
         0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.3260f, 0.1814f,
        -0.5f,  0.5f,  0.5f,  0.0f, 1.0f, 0.0f, 0.2823f, 0.1814f,
        -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, 0.2823f, 0.0525f,

        // cara inferior
       -0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f, 0.2823f, 0.0525f,
        0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f, 0.3260f, 0.0525f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f, 0.3260f, 0.1814f,
        0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f, 0.3260f, 0.1814f,
       -0.5f, -0.5f,  0.5f,  0.0f, -1.0f, 0.0f, 0.2823f, 0.1814f,
       -0.5f, -0.5f, -0.5f,  0.0f, -1.0f, 0.0f, 0.2823f, 0.0525f
    };
    float verticesBowserCabeza[] = {
        // posiciones,       normales,     coordenadas UV
        // cara frontal ojos y boca
       -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.5556f, 0.5561f,
        0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.7577f, 0.5561f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.7577f, 0.7422f,
        0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.7577f, 0.7422f,
       -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.5556f, 0.7422f,
       -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.5556f, 0.5561f,

        // cara trasera verde
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.5610f, 0.8091f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.7523f, 0.8091f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.7523f, 1.0000f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.7523f, 1.0000f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.5610f, 1.0000f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.5610f, 0.8091f,

        // cara izquierda
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.7832f, 0.7422f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.9107f, 0.7422f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.9107f, 0.6181f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.9107f, 0.6181f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.7832f, 0.6181f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.7832f, 0.7422f,

        // cara derecha
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.7832f, 0.7422f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9107f, 0.7422f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9107f, 0.6181f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.9107f, 0.6181f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.7832f, 0.6181f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.7832f, 0.7422f,

         // cara inferior
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.5610f, 0.8091f,
          0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.7523f, 0.8091f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.7523f, 1.0000f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.7523f, 1.0000f,
         -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.5610f, 1.0000f,
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.5610f, 0.8091f,

         // -cara superior
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.5610f, 0.8091f,
          0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.7523f, 0.8091f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.7523f, 1.0000f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.7523f, 1.0000f,
         -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.5610f, 1.0000f,
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.5610f, 0.8091f
    };
 
    float verticesMelena[] = {
        // posiciones,          normales,           UV
        -0.47f,  0.20f, 0.0f,   0.0f, 0.0f, 1.0f,   0.2641f, 0.8353f,
         0.47f,  0.20f, 0.0f,   0.0f, 0.0f, 1.0f,   0.4991f, 0.8353f,
         0.47f, -0.20f, 0.0f,   0.0f, 0.0f, 1.0f,   0.4991f, 0.9666f,
         0.47f, -0.20f, 0.0f,   0.0f, 0.0f, 1.0f,   0.4991f, 0.9666f,
        -0.47f, -0.20f, 0.0f,   0.0f, 0.0f, 1.0f,   0.2641f, 0.9666f,
        -0.47f,  0.20f, 0.0f,   0.0f, 0.0f, 1.0f,   0.2641f, 0.8353f
    };

    // cuerno izquierdo
    float verticesCuernoIzq[] = {
        -0.21f,  0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.1639f, 0.4177f,
         0.21f,  0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.3133f, 0.4177f,
         0.21f, -0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.3133f, 0.5322f,
         0.21f, -0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.3133f, 0.5322f,
        -0.21f, -0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.1639f, 0.5322f,
        -0.21f,  0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.1639f, 0.4177f
    };

    // cuerno derecho
    float verticesCuernoDer[] = {
        -0.16f,  0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.3206f, 0.4177f,
         0.16f,  0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.4353f, 0.4177f,
         0.16f, -0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.4353f, 0.5322f,
         0.16f, -0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.4353f, 0.5322f,
        -0.16f, -0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.3206f, 0.5322f,
        -0.16f,  0.12f, 0.0f,   0.0f, 0.0f, 1.0f,   0.3206f, 0.4177f
    };

    // cubo para le textura 2
    float nuevoCuboVertices[] = {
        // posiciones,        normales,            coordenadas UV 

        // cara frontal
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3919f, 0.4991f, 
         0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6292f, 0.4991f, 
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6292f, 0.7127f, 
         0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.6292f, 0.7127f, 
        -0.5f,  0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3919f, 0.7127f, 
        -0.5f, -0.5f,  0.5f,  0.0f,  0.0f,  1.0f,  0.3919f, 0.4991f, 

        // cara trasera
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3919f, 0.4991f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6292f, 0.7127f,
         0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6292f, 0.4991f,
         0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.6292f, 0.7127f,
        -0.5f, -0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3919f, 0.4991f,
        -0.5f,  0.5f, -0.5f,  0.0f,  0.0f, -1.0f,  0.3919f, 0.7127f,

        // cara izquierda
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.6292f, 0.7127f,
        -0.5f,  0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.3919f, 0.7127f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.3919f, 0.4991f,
        -0.5f, -0.5f, -0.5f, -1.0f,  0.0f,  0.0f,  0.3919f, 0.4991f,
        -0.5f, -0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.6292f, 0.4991f,
        -0.5f,  0.5f,  0.5f, -1.0f,  0.0f,  0.0f,  0.6292f, 0.7127f,

        // cara derecha
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.3919f, 0.7127f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.6292f, 0.4991f,
         0.5f,  0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.6292f, 0.7127f,
         0.5f, -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,  0.6292f, 0.4991f,
         0.5f,  0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.3919f, 0.7127f,
         0.5f, -0.5f,  0.5f,  1.0f,  0.0f,  0.0f,  0.3919f, 0.4991f,

         // cara inferior
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.3919f, 0.7127f,
          0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.6292f, 0.7127f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.6292f, 0.4991f,
          0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.6292f, 0.4991f,
         -0.5f, -0.5f,  0.5f,  0.0f, -1.0f,  0.0f,  0.3919f, 0.4991f,
         -0.5f, -0.5f, -0.5f,  0.0f, -1.0f,  0.0f,  0.3919f, 0.7127f,

         // cara superior
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.3919f, 0.7127f,
         -0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.3919f, 0.4991f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.6292f, 0.4991f,
          0.5f,  0.5f,  0.5f,  0.0f,  1.0f,  0.0f,  0.6292f, 0.4991f,
          0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.6292f, 0.7127f,
         -0.5f,  0.5f, -0.5f,  0.0f,  1.0f,  0.0f,  0.3919f, 0.7127f
    };

    // vao y vbo del cubo principal
    unsigned int VBO, cubeVAO;
    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &VBO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    // arreglo de 8 flotantes por vertice
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesPiso), verticesPiso, GL_STATIC_DRAW);

    glBindVertexArray(cubeVAO);

    // atributo de posición
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // atributo de normales
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // atributo de texturas
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);


    // vao de luz
    unsigned int lightCubeVAO;
    glGenVertexArrays(1, &lightCubeVAO);
    glBindVertexArray(lightCubeVAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);

    // lectura del vao pero solo activa el atributo 0 e ignora las normales y texturas
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
	
    // configuracion de buffers para el cuerpo de bowser
    unsigned int bowserCuerpoVAO, bowserCuerpoVBO;
    glGenVertexArrays(1, &bowserCuerpoVAO);
    glGenBuffers(1, &bowserCuerpoVBO);

    glBindVertexArray(bowserCuerpoVAO);
    glBindBuffer(GL_ARRAY_BUFFER, bowserCuerpoVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesBowserCuerpo), verticesBowserCuerpo, GL_STATIC_DRAW);

    // posición, normales, uv pero enlazados a sus propios datos
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    //pies de bowser
    unsigned int pieVAO, pieVBO;
    glGenVertexArrays(1, &pieVAO);
    glGenBuffers(1, &pieVBO);

    glBindVertexArray(pieVAO);
    glBindBuffer(GL_ARRAY_BUFFER, pieVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesBowserPies), verticesBowserPies, GL_STATIC_DRAW);

    // Atributo de Posición 
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo de Normales 
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Atributo de Coordenadas UV
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // cabeza de bowser
    unsigned int headVAO, headVBO;
    glGenVertexArrays(1, &headVAO);
    glGenBuffers(1, &headVBO);

    glBindVertexArray(headVAO);
    glBindBuffer(GL_ARRAY_BUFFER, headVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesBowserCabeza), verticesBowserCabeza, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    unsigned int maneVAO, maneVBO;
    glGenVertexArrays(1, &maneVAO);
    glGenBuffers(1, &maneVBO);
    glBindVertexArray(maneVAO);
    glBindBuffer(GL_ARRAY_BUFFER, maneVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesMelena), verticesMelena, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    unsigned int hornLVAO, hornLVBO;
    glGenVertexArrays(1, &hornLVAO);
    glGenBuffers(1, &hornLVBO);
    glBindVertexArray(hornLVAO);
    glBindBuffer(GL_ARRAY_BUFFER, hornLVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesCuernoIzq), verticesCuernoIzq, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    unsigned int hornRVAO, hornRVBO;
    glGenVertexArrays(1, &hornRVAO);
    glGenBuffers(1, &hornRVBO);
    glBindVertexArray(hornRVAO);
    glBindBuffer(GL_ARRAY_BUFFER, hornRVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verticesCuernoDer), verticesCuernoDer, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    unsigned int nuevoCuboVAO, nuevoCuboVBO;
    glGenVertexArrays(1, &nuevoCuboVAO);
    glGenBuffers(1, &nuevoCuboVBO);

    glBindVertexArray(nuevoCuboVAO);

    glBindBuffer(GL_ARRAY_BUFFER, nuevoCuboVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(nuevoCuboVertices), nuevoCuboVertices, GL_STATIC_DRAW);

    // Atributo de Posición (X, Y, Z)
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Atributo de Normales (Nx, Ny, Nz) 
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    // Atributo de Coordenadas de Textura (U, V) 
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glEnableVertexAttribArray(2);

    // carga de texturas
    unsigned int texture_floor, texture_model;
    int width, height, nrChannels;

    // invertir las texturas en el eje y
    stbi_set_flip_vertically_on_load(true);

    // textura de piso fango
    glGenTextures(1, &texture_floor);
    glBindTexture(GL_TEXTURE_2D, texture_floor);

    // configuracion de envoltura 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // nearest para pixeleado
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // carga de texturas
    unsigned char* data = stbi_load("textures/texture_floor_fango.png", &width, &height, &nrChannels, 0);
    if (data)
    {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Error al cargar: textures/texture_floor_fango.png" << std::endl;
    }
    stbi_image_free(data);


    // carga de textura model 2
    glGenTextures(1, &texture_model);
    glBindTexture(GL_TEXTURE_2D, texture_model);

    // configuracion de envoltura 
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    // nearest para model 2
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // carga de textura
    data = stbi_load("textures/texture_model2.png", &width, &height, &nrChannels, 0);
    if (data)
    {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Error al cargar: textures/texture_model2.png" << std::endl;
    }
    stbi_image_free(data);

    // textura cubo 
    unsigned int texture_model_2;
    glGenTextures(1, &texture_model_2);
    glBindTexture(GL_TEXTURE_2D, texture_model_2);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // carga de la imagen
    data = stbi_load("textures/texture_model_2.png", &width, &height, &nrChannels, 0);
    if (data)
    {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else
    {
        std::cout << "Error al cargar: textures/texture_model_2.png" << std::endl;
    }
    stbi_image_free(data);

    // Textura specular de Bowser 
    unsigned int texture_model_specular;
    glGenTextures(1, &texture_model_specular);
    glBindTexture(GL_TEXTURE_2D, texture_model_specular);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST_MIPMAP_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    data = stbi_load("textures/texture_model2_specular.png", &width, &height, &nrChannels, 0);
    if (data)
    {
        GLenum format;
        if (nrChannels == 1)
            format = GL_RED;
        else if (nrChannels == 3)
            format = GL_RGB;
        else if (nrChannels == 4)
            format = GL_RGBA;
        else
            format = GL_RGB; // Por si acaso

        // Si la imagen es de 1 o 3 canales y sus filas no son múltiplos de 4 bytes,
        // esto evita que los drivers de Intel/AMD tengan problemas de alineación:
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }if (data) {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    else {
        std::cout << "Error al cargar: textures/texture_model2_specular.png" << std::endl;
    }
    stbi_image_free(data);

    // render loop
    while (!glfwWindowShouldClose(window))
    {
        // logica de tiempo por frame
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
        processInput(window);

        float tiempo = (float)glfwGetTime();
        lightPos.x = 1.5f * cos(tiempo * 0.7f);
        lightPos.z = 1.5f * sin(tiempo * 0.7f);
        lightPos.y = 1.5f + sin(tiempo * 1.3f) * 0.5f;
        // render
        glClearColor(0.5f, 0.7f, 1.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);


        // activa el programa de shaders principal
        lightingShader.use();
        // color de la luz
        lightingShader.setVec3("lightColor", 1.0f, 1.0f, 1.0f);
        // posición de la luz
        lightingShader.setVec3("lightPos", lightPos);
        // posicion de la camara
        lightingShader.setVec3("viewPos", camera.Position);

        // view/projection transformations
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();
        lightingShader.setMat4("projection", projection);
        lightingShader.setMat4("view", view);

        // renderizar el piso
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_floor);
        lightingShader.setInt("texture1", 0);

        glBindVertexArray(cubeVAO);

        glm::mat4 model;
        // creacion de piso de bloques
        for (int x = -5; x < 5; x++)
        {
            for (int z = -5; z < 5; z++)
            {
                model = glm::mat4(1.0f);
                // traslacion cada bloque a su posicion
                model = glm::translate(model, glm::vec3((float)x * 1.0f, -1.0f, (float)z * 1.0f));
                lightingShader.setMat4("model", model);
                // se dibuja los bloques
                glDrawArrays(GL_TRIANGLES, 0, 36);
            }
        }

        // se dezplaza en el eje x, matriz raíz para moverse en el eje x
        glm::mat4 raizBowser1 = glm::mat4(1.0f);
        float desplazamientoX = sin(tiempo) * 1.5f;
        // desplazamiento en X, y lo echamos un poquito hacia atrás en Z (-2.0f)
        raizBowser1 = glm::translate(raizBowser1, glm::vec3(desplazamientoX, 0.0f, -2.0f));

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_model);
        lightingShader.setInt("texture1", 0);

        glActiveTexture(GL_TEXTURE1);                          
        glBindTexture(GL_TEXTURE_2D, texture_model_specular);  
        lightingShader.setInt("texture2", 1);
        // cuerpo
        glBindVertexArray(bowserCuerpoVAO);
        model = raizBowser1;
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // pie izquierdo
        glBindVertexArray(pieVAO);
        model = raizBowser1;
        model = glm::translate(model, glm::vec3(-0.25f, -0.41f, 0.55f));
        model = glm::scale(model, glm::vec3(0.18f, 0.18f, 0.18f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // pie derecho
        model = raizBowser1;
        model = glm::translate(model, glm::vec3(0.25f, -0.41f, 0.55f));
        model = glm::scale(model, glm::vec3(0.18f, 0.18f, 0.18f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // cabeza
        glBindVertexArray(headVAO);
        model = raizBowser1;
        model = glm::translate(model, glm::vec3(0.0f, 0.60f, 0.0f));
        model = glm::scale(model, glm::vec3(1.05f, 0.9f, 1.05f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // melena
        glBindVertexArray(maneVAO);
        model = raizBowser1;
        model = glm::translate(model, glm::vec3(0.0f, 1.05f, -0.15f));
        model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // cuerno izquierdo
        glBindVertexArray(hornLVAO);
        model = raizBowser1;
        model = glm::translate(model, glm::vec3(-0.55f, 0.85f, 0.15f));
        model = glm::rotate(model, glm::radians(-20.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // cuerno derecho
        glBindVertexArray(hornRVAO);
        model = raizBowser1;
        model = glm::translate(model, glm::vec3(0.55f, 0.85f, 0.15f));
        model = glm::rotate(model, glm::radians(20.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 6);


        // copi de bowser se desplaza en el eje y salta, matriz raíz para el eje y
        glm::mat4 raizBowser2 = glm::mat4(1.0f);
        float alturaSalto = abs(sin(tiempo * 2.0f)) * 1.2f;
        // lo posicionamos a la izquierda (X = -2.0f) para que no se choque con el otro
        raizBowser2 = glm::translate(raizBowser2, glm::vec3(-2.0f, alturaSalto, -2.0f));

        // cuerpo
        glBindVertexArray(bowserCuerpoVAO);
        model = raizBowser2;
        model = glm::translate(model, glm::vec3(0.0f, 0.0f, 0.0f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // pie izquierdo
        glBindVertexArray(pieVAO);
        model = raizBowser2;
        model = glm::translate(model, glm::vec3(-0.25f, -0.41f, 0.55f));
        model = glm::scale(model, glm::vec3(0.18f, 0.18f, 0.18f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // pie derecho
        model = raizBowser2;
        model = glm::translate(model, glm::vec3(0.25f, -0.41f, 0.55f));
        model = glm::scale(model, glm::vec3(0.18f, 0.18f, 0.18f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // cabeza
        glBindVertexArray(headVAO);
        model = raizBowser2;
        model = glm::translate(model, glm::vec3(0.0f, 0.60f, 0.0f));
        model = glm::scale(model, glm::vec3(1.05f, 0.9f, 1.05f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // melena
        glBindVertexArray(maneVAO);
        model = raizBowser2;
        model = glm::translate(model, glm::vec3(0.0f, 1.05f, -0.15f));
        model = glm::scale(model, glm::vec3(1.0f, 1.0f, 1.0f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // cuerno izquierdo
        glBindVertexArray(hornLVAO);
        model = raizBowser2;
        model = glm::translate(model, glm::vec3(-0.55f, 0.85f, 0.15f));
        model = glm::rotate(model, glm::radians(-20.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        // cuerno derecho
        glBindVertexArray(hornRVAO);
        model = raizBowser2;
        model = glm::translate(model, glm::vec3(0.55f, 0.85f, 0.15f));
        model = glm::rotate(model, glm::radians(20.0f), glm::vec3(0.0f, 1.0f, 0.0f));
        lightingShader.setMat4("model", model);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, texture_model_2);
        lightingShader.setInt("texture1", 0);
        glBindVertexArray(nuevoCuboVAO);

        float anguloRotacion = tiempo * glm::radians(60.0f);

        // cubo 1 que gira en su propio eje x
        glm::mat4 modelCubo1 = glm::mat4(1.0f);
        modelCubo1 = glm::translate(modelCubo1, glm::vec3(2.0f, 0.0f, -1.0f));
        // rotación inclinada tridimensional
        modelCubo1 = glm::rotate(modelCubo1, anguloRotacion, glm::normalize(glm::vec3(1.0f, 1.0f, 0.0f)));
        lightingShader.setMat4("model", modelCubo1);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // cubo 2 en el eje y
        glm::mat4 modelCubo2 = glm::mat4(1.0f);
        modelCubo2 = glm::translate(modelCubo2, glm::vec3(3.5f, 0.0f, -1.0f));
        // rotación limpia sobre el eje vertical Y
        modelCubo2 = glm::rotate(modelCubo2, anguloRotacion, glm::vec3(0.0f, 1.0f, 0.0f));
        lightingShader.setMat4("model", modelCubo2);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // objeto luz
        lightCubeShader.use();
        lightCubeShader.setMat4("projection", projection);
        lightCubeShader.setMat4("view", view);
        model = glm::mat4(1.0f);
        model = glm::translate(model, lightPos);
        model = glm::scale(model, glm::vec3(0.2f));
        lightCubeShader.setMat4("model", model);

        glBindVertexArray(lightCubeVAO);
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // cierre del fotograma
        glfwSwapBuffers(window);
        glfwPollEvents();
    }
	
        //limpieza de texturas de la GPU 
        glDeleteTextures(1, &texture_floor);
        glDeleteTextures(1, &texture_model);
        glDeleteVertexArrays(1, &cubeVAO);
        glDeleteVertexArrays(1, &headVAO);
        glDeleteBuffers(1, &headVBO);
        glDeleteVertexArrays(1, &bowserCuerpoVAO);
        glDeleteBuffers(1, &bowserCuerpoVAO);
        glDeleteVertexArrays(1, &pieVAO);
        glDeleteBuffers(1, &pieVAO);
        glDeleteVertexArrays(1, &lightCubeVAO);
        glDeleteBuffers(1, &VBO);
        glDeleteVertexArrays(1, &maneVAO);
        glDeleteVertexArrays(1, &hornLVAO);
        glDeleteVertexArrays(1, &hornRVAO);
        glDeleteBuffers(1, &maneVBO);
        glDeleteBuffers(1, &hornLVBO);
        glDeleteBuffers(1, &hornRVBO);
        glDeleteTextures(1, &texture_floor);
        glDeleteVertexArrays(1, &nuevoCuboVAO);
        glDeleteBuffers(1, &nuevoCuboVBO);

    // libera los amarrados de los sensores del mouse y del teclado
    glfwTerminate();
    return 0;
}

// interpretacion del teclado
void processInput(GLFWwindow *window)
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
// movimeinto de la luz o el sol en este caso
    float lightSpeed = 2.5f * deltaTime;
    if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
        lightPos.z -= lightSpeed;
    if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
        lightPos.z += lightSpeed;
    if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
        lightPos.x -= lightSpeed;
    if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
        lightPos.x += lightSpeed;

    static bool isFullscreen = false;
    if (glfwGetKey(window, GLFW_KEY_F11) == GLFW_PRESS)
    {
        GLFWmonitor* monitor = glfwGetPrimaryMonitor();
        const GLFWvidmode* mode = glfwGetVideoMode(monitor);

        if (!isFullscreen) {
            // Cambiar a pantalla completa
            glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
        }
        else {
            // Volver a modo ventana
            glfwSetWindowMonitor(window, NULL, 100, 100, 800, 600, 0);
        }
        isFullscreen = !isFullscreen;
    }

    //If I want to stay in ground level (xz plane)
    //camera.Position.y = 0.0f;
}

// ajustador de glfw para la ventana
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{

    glViewport(0, 0, width, height);

    // variables dinamicas para la pantalla
    SCR_WIDTH = width;
    SCR_HEIGHT = height;
}

// movimientos fisicos del mouse
void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos; // reversed since y-coordinates go from bottom to top
    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);    
}

// captura el movimiento del scroll del mouse
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
	camera.ProcessMouseScroll(yoffset);
}