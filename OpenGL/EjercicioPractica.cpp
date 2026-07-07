#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <learnopengl/shader.h>
#include <learnopengl/camera.h>
#include <learnopengl/model.h>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION
#include <learnopengl/stb_image.h>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void mouse_callback(GLFWwindow* window, double xpos, double ypos);
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);
void processInput(GLFWwindow* window);
unsigned int loadTextureManual(char const* path); 

// settings
int SCR_WIDTH = 800 ;
int SCR_HEIGHT = 600 ;

// camera
Camera camera(glm::vec3(0.0f, 2.0f, 15.0f));
float lastX = SCR_WIDTH / 2.0f;
float lastY = SCR_HEIGHT / 2.0f;
bool firstMouse = true;

// timing
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// variables para el modo manual de control del robot
bool modoManual = false;       
int cajaCargadaManual = 0;     
bool teclaMPresionada = false; 
bool teclaEPresionada = false; 
// pantalla completa
static bool isFullscreen = false;
static bool fPresionado = false; 

// Variables de control para la animación 
float robotX = -5.0f;
float robotZ = 5.0f; // Posición inicial del robot 
float robotAngle = 0.0f;

// caja 1
float cajaX = -5.0f; float cajaY = 1.05f; float cajaZ = -8.0f;

// caja 2
float caja2X = -1.0f; float caja2Y = 1.05f; float caja2Z = -8.0f;

// caja 3
float caja3X = 3.0f; float caja3Y = 1.05f; float caja3Z = -8.0f;

float anguloObjetivo = -90.0f;
int faseAnimacion = 0; 
float tiempoEspera = 0.0f;

int main()
{
    // inicializacion de glfw
    glfwInit();
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // glfw window creation
    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Grupo 7 Simulacion de hangar 1 industrial", NULL, NULL);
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

    // tell GLFW to capture our mouse
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    // glad: load all OpenGL function pointers
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    // configure global opengl state
    glEnable(GL_DEPTH_TEST);

    // build and compile shaders
    Shader ourShader("shaders/shader_industria4.0yMetaverso.vs", "shaders/shader_industria4.0yMetaverso.fs");

    // load models
    Model hangarModel("model/hangar/hangar.obj");
    Model robotModel("model/robot/AGV-shared.obj");
    Model cajaModel("model/caja/scene.gltf");

    // Carga de texturas manual para el hangar
    unsigned int hangarTexture = loadTextureManual("model/hangar/hangar.png");

    camera.MovementSpeed = 8.0f;

    // render loop
    // -----------
    while (!glfwWindowShouldClose(window))
    {
        // per-frame time logic
        // --------------------
        float currentFrame = glfwGetTime();
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        // input
        // -----
        processInput(window);

        // render
        // ------
        glClearColor(0.1f, 0.1f, 0.11f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // don't forget to enable shader before setting uniforms
        ourShader.use();

        // view/projection transformations (Comunes para toda la escena)
        glm::mat4 projection = glm::perspective(glm::radians(camera.Zoom), (float)SCR_WIDTH / (float)SCR_HEIGHT, 0.1f, 100.0f);
        glm::mat4 view = camera.GetViewMatrix();
        ourShader.setMat4("projection", projection);
        ourShader.setMat4("view", view);

        // rotacion con maquina de estados
        float velocidadRotacion = 16.0f; 
        float velocidadRobot = 2.5f;

        if (!modoManual)
        {
            // fase cero rota en su propio eje
            if (faseAnimacion == 0)
            {
                if (robotAngle > anguloObjetivo) {
                    robotAngle -= velocidadRotacion * deltaTime;
                }
                else {
                    robotAngle = anguloObjetivo;
                    faseAnimacion = 1;
                }
            }
			// fase 1 avanza en Z hasta la caja 1
            else if (faseAnimacion == 1)
            {
                float puntoParadaZ = cajaZ + 1.2f;

                if (robotZ > puntoParadaZ) {
                    robotZ -= velocidadRobot * deltaTime;
                }

                if (robotZ <= puntoParadaZ) {
                    robotZ = puntoParadaZ;
                    faseAnimacion = 2;
                    tiempoEspera = currentFrame;
                }
            }
            // fase 2 carga la caja 1
            else if (faseAnimacion == 2)
            {
                if (currentFrame - tiempoEspera > 1.0f) {
                    faseAnimacion = 3;
                }
                if (cajaY < 1.4f) {
                    cajaY += 0.2f * deltaTime;
                }
            }
            // fase 3 gira 180° y mira al frente
            else if (faseAnimacion == 3)
            {
                float anguloFrente = 90.0f;

                if (robotAngle < anguloFrente) {
                    robotAngle += velocidadRotacion * deltaTime;
                }
                else {
                    robotAngle = anguloFrente;
                    faseAnimacion = 4;
                }

                float radianes = glm::radians(robotAngle);
                cajaZ = robotZ + (1.2f * glm::sin(radianes));
                cajaX = robotX - (1.2f * glm::cos(radianes));
            }
            // fase 4 llega hasta la puerta del hangar
            else if (faseAnimacion == 4)
            {
                if (robotZ < 16.0f) {
                    robotZ += velocidadRobot * deltaTime;
                }

                cajaZ = robotZ;

                if (robotZ >= 16.0f) {
                    robotZ = 16.0f;
                    faseAnimacion = 5;
                    tiempoEspera = currentFrame;
                }
            }
			// fase 5 descarga la caja 1 en el suelo
            else if (faseAnimacion == 5) {
                if (cajaY > 1.05f) {
                    cajaY -= 0.4f * deltaTime;
                }
                if (currentFrame - tiempoEspera > 1.0f) {
                    faseAnimacion = 6;
                }
            }
			// fase 6 retrocede un poco para despegarse de la caja 1
            else if (faseAnimacion == 6) {
                float puntoRetrocesoZ = 14.5f;
                float velocidadDeReversa = 1.5f;

                if (robotZ > puntoRetrocesoZ) {
                    robotZ -= velocidadDeReversa * deltaTime;
                }

                if (robotZ <= puntoRetrocesoZ) {
                    robotZ = puntoRetrocesoZ;
                    faseAnimacion = 7;
                }
            }
			// fase 7 gira a su izquierda para ir por la caja 2 
            else if (faseAnimacion == 7) {
                float anguloIzquierda = 180.0f;
                if (robotAngle < anguloIzquierda) {
                    robotAngle += velocidadRotacion * deltaTime;
                }
                else {
                    robotAngle = anguloIzquierda;
                    faseAnimacion = 8;
                }
            }
			// fase 8 avanza lateralmente en X hacia la caja 2 
            else if (faseAnimacion == 8) {
                if (robotX < caja2X) {
                    robotX += velocidadRobot * deltaTime;
                }

                if (robotX >= caja2X) {
                    robotX = caja2X;
                    faseAnimacion = 9;
                }
            }
            // fase 9 gira en su propio eje para mirar a la caja 2
            else if (faseAnimacion == 9) {
                float anguloFondo = 270.0f;
                if (robotAngle < anguloFondo) {
                    robotAngle += velocidadRotacion * deltaTime;
                }
                else {
                    robotAngle = anguloFondo;
                    faseAnimacion = 10;
                }
            }
			// fase 10 avanza recto hacia la caja 2
            else if (faseAnimacion == 10) {
                float puntoParadaZ2 = caja2Z + 1.2f;
                if (robotZ > puntoParadaZ2) { robotZ -= velocidadRobot * deltaTime; }
                if (robotZ <= puntoParadaZ2) {
                    robotZ = puntoParadaZ2;
                    faseAnimacion = 11;
                    tiempoEspera = currentFrame;
                }
            }
			// fase 11 carga la caja 2
            else if (faseAnimacion == 11) {
                if (currentFrame - tiempoEspera > 1.0f) { faseAnimacion = 12; }
                if (caja2Y < 1.4f) { caja2Y += 0.2f * deltaTime; }
            }
			// fase 12 gira hacia el frente con la caja 2 
            else if (faseAnimacion == 12) {
                float anguloFrente = 90.0f;
                if (robotAngle > anguloFrente) { robotAngle -= velocidadRotacion * deltaTime; }
                else { robotAngle = anguloFrente; faseAnimacion = 13; }

                float radianes = glm::radians(robotAngle);
                caja2Z = robotZ + (1.2f * glm::sin(radianes));
                caja2X = robotX - (1.2f * glm::cos(radianes));
            }
			// fase 13 va hasta la puerta del hangar con la caja 2
            else if (faseAnimacion == 13) {
                if (robotZ < 16.0f) { robotZ += velocidadRobot * deltaTime; }
                else { robotZ = 16.0f; faseAnimacion = 14; tiempoEspera = currentFrame; }
                caja2Z = robotZ;
                caja2X = robotX;
            }
			// fase 14 descarga la caja 2 en el suelo
            else if (faseAnimacion == 14) {
                if (caja2Y > 1.05f) { caja2Y -= 0.4f * deltaTime; }
                if (currentFrame - tiempoEspera > 1.0f) { faseAnimacion = 15; }
            }
			// fase 15 retrocede un poco para despegarse de la caja 2
            else if (faseAnimacion == 15) {
                float puntoRetrocesoZ = 14.5f;
                if (robotZ > puntoRetrocesoZ) { robotZ -= 1.5f * deltaTime; }
                if (robotZ <= puntoRetrocesoZ) { robotZ = puntoRetrocesoZ; faseAnimacion = 16; }
            }
			// fase 16 gira a su izquierda para ir por la caja 3 
            else if (faseAnimacion == 16) {
                float anguloIzquierda = 180.0f;
                if (robotAngle < anguloIzquierda) { robotAngle += velocidadRotacion * deltaTime; }
                else { robotAngle = anguloIzquierda; faseAnimacion = 17; }
            }
			// fase 17 avanza lateralmente en X hacia la caja 3
            else if (faseAnimacion == 17) {
                if (robotX < caja3X) { robotX += velocidadRobot * deltaTime; }
                if (robotX >= caja3X) { robotX = caja3X; faseAnimacion = 18; }
            }
			// fase 18 gira en su propio eje para mirar a la caja 3
            else if (faseAnimacion == 18) {
                float anguloFondo = 270.0f;
                if (robotAngle < anguloFondo) { robotAngle += velocidadRotacion * deltaTime; }
                else { robotAngle = anguloFondo; faseAnimacion = 19; }
            }
			// fase 19 avanza recto hacia la caja 3
            else if (faseAnimacion == 19) {
                float puntoParadaZ3 = caja3Z + 1.2f;
                if (robotZ > puntoParadaZ3) { robotZ -= velocidadRobot * deltaTime; }
                if (robotZ <= puntoParadaZ3) {
                    robotZ = puntoParadaZ3;
                    faseAnimacion = 20;
                    tiempoEspera = currentFrame;
                }
            }
			// fase 20 carga la caja 3
            else if (faseAnimacion == 20) {
                if (currentFrame - tiempoEspera > 1.0f) { faseAnimacion = 21; }
                if (caja3Y < 1.4f) { caja3Y += 0.2f * deltaTime; }
            }
			// fase 21 gira hacia el frente con la caja 3
            else if (faseAnimacion == 21) {
                float anguloFrente = 90.0f;
                if (robotAngle > anguloFrente) { robotAngle -= velocidadRotacion * deltaTime; }
                else { robotAngle = anguloFrente; faseAnimacion = 22; }

                float radianes = glm::radians(robotAngle);
                caja3Z = robotZ + (1.2f * glm::sin(radianes));
                caja3X = robotX - (1.2f * glm::cos(radianes));
            }
			// fase 22 va hasta la puerta del hangar con la caja 3 y finaliza el recorrido
            else if (faseAnimacion == 22) {
                if (robotZ < 16.0f) {
                    robotZ += velocidadRobot * deltaTime;
                }
                else {
                    robotZ = 16.0f;
                    faseAnimacion = 23;
                    tiempoEspera = currentFrame;
                }
                caja3Z = robotZ;
                caja3X = robotX;
            }
			// fase 23 finaliza la animacion con la caja 3 en el suelo
            else if (faseAnimacion == 23) {
                if (caja3Y > 1.05f) { caja3Y -= 0.4f * deltaTime; }
            }
        }
        else
        {
            // en el modo manual sincroniza la posición de la caja seleccionada al frente del robot en tiempo real
            if (cajaCargadaManual != 0) {
                float radianes = glm::radians(robotAngle);
                float nuevaZ = robotZ + (1.2f * glm::sin(radianes));
                float nuevaX = robotX - (1.2f * glm::cos(radianes));

                if (cajaCargadaManual == 1) { cajaZ = nuevaZ; cajaX = nuevaX; }
                if (cajaCargadaManual == 2) { caja2Z = nuevaZ; caja2X = nuevaX; }
                if (cajaCargadaManual == 3) { caja3Z = nuevaZ; caja3X = nuevaX; }
            }
        }
        // renderizacion del hangar base/suelo de la escena
        glm::mat4 modelMatrix = glm::mat4(1.0f);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(0.0f, 0.0f, 0.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(1.0f, 1.0f, 1.0f));
        ourShader.setMat4("model", modelMatrix);

        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, hangarTexture);
        ourShader.setInt("texture_diffuse1", 0);

        hangarModel.Draw(ourShader);

		// renderizacion del robot AGV
        modelMatrix = glm::mat4(1.0f);

		//variable animada para el movimiento del robot
        modelMatrix = glm::translate(modelMatrix, glm::vec3(robotX, 0.13f, robotZ));
        modelMatrix = glm::rotate(modelMatrix, glm::radians(robotAngle), glm::vec3(0.0f, 1.0f, 0.0f));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(2.3f, 2.3f, 2.3f));
        ourShader.setMat4("model", modelMatrix);
        robotModel.Draw(ourShader);

		// renderizacion de la caja 3D
        modelMatrix = glm::mat4(1.0f);
        // Usamos las variables animadas cajaX, cajaY y cajaZ
        modelMatrix = glm::translate(modelMatrix, glm::vec3(cajaX, cajaY, cajaZ));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.8f, 0.8f, 0.8f));
        ourShader.setMat4("model", modelMatrix);
        cajaModel.Draw(ourShader);
        
		//renderizacion de la segunda caja clonada
        modelMatrix = glm::mat4(1.0f);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(caja2X, caja2Y, caja2Z));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.8f, 0.8f, 0.8f));
        ourShader.setMat4("model", modelMatrix);
        cajaModel.Draw(ourShader); // Reutiliza el mismo objeto cargado en memoria
    
		//renderizacion de la tercera caja clonada
        modelMatrix = glm::mat4(1.0f);
        modelMatrix = glm::translate(modelMatrix, glm::vec3(caja3X, caja3Y, caja3Z));
        modelMatrix = glm::scale(modelMatrix, glm::vec3(0.8f, 0.8f, 0.8f));
        ourShader.setMat4("model", modelMatrix);
        cajaModel.Draw(ourShader);

        // glfw: swap buffers and poll IO events
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    // glfw: terminate
    glfwTerminate();
    return 0;
}

// process all input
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

    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_PRESS) {
        if (!teclaMPresionada) {
            modoManual = !modoManual; // Cambia el estado
            teclaMPresionada = true;
            if (modoManual) std::cout << "Control Manual Activado (Modo Metaverso)" << std::endl;
            else std::cout << "Control Automático Reanudado" << std::endl;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_M) == GLFW_RELEASE) {
        teclaMPresionada = false;
    }

	// controles del robot en modo manual
    if (modoManual) {
        float velocidadManual = 3.0f * deltaTime;
        float velocidadRotacionManual = 60.0f * deltaTime;

        // avanzar (Flecha Arriba) y Retroceder (Flecha Abajo)
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS) {
            float radianes = glm::radians(robotAngle);
            robotZ += velocidadManual * glm::sin(radianes);
            robotX -= velocidadManual * glm::cos(radianes);
        }

        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS) {
            float radianes = glm::radians(robotAngle);
            robotZ -= velocidadManual * glm::sin(radianes);
            robotX += velocidadManual * glm::cos(radianes);
        }
		// rotar sobre su propio eje (Flecha Izquierda y Flecha Derecha)
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS) {
            robotAngle += velocidadRotacionManual;
        }
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) {
            robotAngle -= velocidadRotacionManual;
        }

		// agarrar o soltar cajas con la tecla E
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
            if (!teclaEPresionada) {
                teclaEPresionada = true;

                if (cajaCargadaManual != 0) {
					// si ya se tiene la caja cargada, se suelta
                    if (cajaCargadaManual == 1) cajaY = 1.05f;
                    if (cajaCargadaManual == 2) caja2Y = 1.05f;
                    if (cajaCargadaManual == 3) caja3Y = 1.05f;
                    cajaCargadaManual = 0;
                    std::cout << "Caja liberada." << std::endl;
                }
                else {
					// si no se tiene cargada ninguna caja, se verifica la distancia a cada una para ver si se puede acoplar
                    float dist1 = glm::distance(glm::vec2(robotX, robotZ), glm::vec2(cajaX, cajaZ));
                    float dist2 = glm::distance(glm::vec2(robotX, robotZ), glm::vec2(caja2X, caja2Z));
                    float dist3 = glm::distance(glm::vec2(robotX, robotZ), glm::vec2(caja3X, caja3Z));

                    if (dist1 < 2.0f) { cajaCargadaManual = 1; cajaY = 1.4f; std::cout << "Caja 1 acoplada." << std::endl; }
                    else if (dist2 < 2.0f) { cajaCargadaManual = 2; caja2Y = 1.4f; std::cout << "Caja 2 acoplada." << std::endl; }
                    else if (dist3 < 2.0f) { cajaCargadaManual = 3; caja3Y = 1.4f; std::cout << "Caja 3 acoplada." << std::endl; }
                }
            }
        }
        if (glfwGetKey(window, GLFW_KEY_E) == GLFW_RELEASE) {
            teclaEPresionada = false;
        }
    }

    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_PRESS)
    {
        if (!fPresionado)
        {
            fPresionado = true;
            GLFWmonitor* monitor = glfwGetPrimaryMonitor();
            const GLFWvidmode* mode = glfwGetVideoMode(monitor);

            if (!isFullscreen) {
                // Cambiar a pantalla completa nativa
                glfwSetWindowMonitor(window, monitor, 0, 0, mode->width, mode->height, mode->refreshRate);
            }
            else {
                // Volver a modo ventana (800x600)
                glfwSetWindowMonitor(window, NULL, 100, 100, 800, 600, 0);
            }
            isFullscreen = !isFullscreen;
        }
    }
    if (glfwGetKey(window, GLFW_KEY_F) == GLFW_RELEASE)
    {
        fPresionado = false;
    }
}

// glfw: window size callback
void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
    SCR_WIDTH = width;
    SCR_HEIGHT = height;
}

// glfw: mouse movement callback
void mouse_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (firstMouse)
    {
        lastX = xpos;
        lastY = ypos;
        firstMouse = false;
    }

    float xoffset = xpos - lastX;
    float yoffset = lastY - ypos;

    lastX = xpos;
    lastY = ypos;

    camera.ProcessMouseMovement(xoffset, yoffset);
}

// glfw: mouse scroll callback
void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    camera.ProcessMouseScroll(yoffset);
}

unsigned int loadTextureManual(char const* path)
{
    unsigned int textureID;
    glGenTextures(1, &textureID);

    int width, height, nrComponents;

	// forzado de RGBA para evitar problemas de compatibilidad con OpenGL
    unsigned char* data = stbi_load(path, &width, &height, &nrComponents, 4);

    if (data)
    {
        // el formato es RGBA ya que hemos forzado la carga de 4 componentes
        GLenum format = GL_RGBA;

        glBindTexture(GL_TEXTURE_2D, textureID);

		// open gl y sbti image trabajan con el mismo orden de bytes
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        stbi_image_free(data);
    }
    else
    {
        std::cout << "Texture failed to load at path: " << path << std::endl;
    }

    return textureID;
}