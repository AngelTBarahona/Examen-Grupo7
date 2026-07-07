// ============================================================
//  Angel Barahona - 0503505000
//  Protector de Pantalla — Dos Tangramas Animados
//
//  TANGRAM A: orbita en circulo, cada pieza rota individualmente
//  TANGRAM B: rebota por la pantalla como unidad, escala pulsante
//  PIEZAS SUELTAS: 3 piezas extra flotando de forma independiente
//
//  Transformaciones usadas (todas distintas por pieza):
//   - Traslacion circular (orbita)
//   - Traslacion lineal con rebote
//   - Rotacion continua (distintas velocidades y sentidos)
//   - Escala pulsante senoidal (distintas frecuencias y fases)
//   - Combinacion Traslacion + Rotacion + Escala simultanea
//
//  Teclado:
//   A / D → transicion suave entre texturas
//   W / S → mas rapido / mas lento
//   ESC   → salir
// ============================================================

#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <learnopengl/shader_s.h>

#define STB_IMAGE_IMPLEMENTATION
#include <learnopengl/stb_image.h>

#include <iostream>
#include <cmath>
#include <algorithm>

void framebuffer_size_callback(GLFWwindow* window, int width, int height);
void processInput(GLFWwindow* window);

const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 800;

float blendFactor = 0.0f;
float speedMult = 1.0f;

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
        "Angel Barahona 0503505000 - Screensaver",
        NULL, NULL);
    if (!window) { glfwTerminate(); return -1; }
    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) return -1;

    Shader shader("shaders/screensaver.vs", "shaders/screensaver.fs");

    // ── Geometria base de cada pieza centrada en su origen ────
    // Cada pieza esta disenada para que su centro sea (0,0).
    // Escala base ~0.18 para que quepan 2 tangramas en pantalla.

    // FORMA 0: Triangulo (amarillo)
    float fTriA[] = {
         0.00f,  0.18f, 0.0f,  1.000f,0.780f,0.000f,  0.50f,1.00f,
         0.22f, -0.12f, 0.0f,  1.000f,0.780f,0.000f,  1.00f,0.00f,
        -0.22f, -0.12f, 0.0f,  1.000f,0.780f,0.000f,  0.00f,0.00f,
    };
    // FORMA 1: Cuadrado (rojo) — 2 tris
    float fSqR[] = {
        -0.15f, 0.15f,0.0f,  0.937f,0.294f,0.290f,  0.00f,1.00f,
         0.15f, 0.15f,0.0f,  0.937f,0.294f,0.290f,  1.00f,1.00f,
         0.15f,-0.15f,0.0f,  0.937f,0.294f,0.290f,  1.00f,0.00f,
        -0.15f, 0.15f,0.0f,  0.937f,0.294f,0.290f,  0.00f,1.00f,
         0.15f,-0.15f,0.0f,  0.937f,0.294f,0.290f,  1.00f,0.00f,
        -0.15f,-0.15f,0.0f,  0.937f,0.294f,0.290f,  0.00f,0.00f,
    };
    // FORMA 2: Triangulo (verde claro)
    float fTriG[] = {
        -0.20f,-0.12f,0.0f,  0.588f,0.808f,0.161f,  0.00f,0.00f,
         0.20f,-0.12f,0.0f,  0.588f,0.808f,0.161f,  1.00f,0.00f,
         0.00f, 0.20f,0.0f,  0.588f,0.808f,0.161f,  0.50f,1.00f,
    };
    // FORMA 3: Triangulo (naranja)
    float fTriO[] = {
        -0.18f,-0.14f,0.0f,  0.929f,0.545f,0.235f,  0.00f,0.00f,
         0.18f,-0.14f,0.0f,  0.929f,0.545f,0.235f,  1.00f,0.00f,
         0.00f, 0.18f,0.0f,  0.929f,0.545f,0.235f,  0.50f,1.00f,
    };
    // FORMA 4: Triangulo (verde oscuro)
    float fTriD[] = {
         0.00f, 0.20f,0.0f,  0.306f,0.741f,0.392f,  0.50f,1.00f,
        -0.22f,-0.10f,0.0f,  0.306f,0.741f,0.392f,  0.00f,0.30f,
         0.22f,-0.14f,0.0f,  0.306f,0.741f,0.392f,  1.00f,0.00f,
    };
    // FORMA 5: Triangulo (celeste)
    float fTriC[] = {
         0.20f, 0.05f,0.0f,  0.361f,0.686f,0.929f,  1.00f,0.50f,
        -0.20f, 0.05f,0.0f,  0.361f,0.686f,0.929f,  0.00f,0.50f,
         0.00f,-0.22f,0.0f,  0.361f,0.686f,0.929f,  0.50f,0.00f,
    };
    // FORMA 6: Paralelogramo (azul) — 2 tris
    float fPara[] = {
        -0.06f, 0.16f,0.0f,  0.396f,0.435f,0.831f,  0.60f,1.00f,
         0.26f, 0.16f,0.0f,  0.396f,0.435f,0.831f,  1.00f,1.00f,
         0.06f,-0.16f,0.0f,  0.396f,0.435f,0.831f,  0.40f,0.00f,
        -0.06f, 0.16f,0.0f,  0.396f,0.435f,0.831f,  0.60f,1.00f,
         0.06f,-0.16f,0.0f,  0.396f,0.435f,0.831f,  0.40f,0.00f,
        -0.26f,-0.16f,0.0f,  0.396f,0.435f,0.831f,  0.00f,0.00f,
    };

    // Registro de formas
    float* shapes[] = { fTriA, fSqR, fTriG, fTriO, fTriD, fTriC, fPara };
    int    shapeSz[] = { 3,     6,    3,     3,     3,     3,     6 };
    const int NS = 7;

    // ── VAO/VBO ───────────────────────────────────────────────
    unsigned int VAOs[NS], VBOs[NS];
    glGenVertexArrays(NS, VAOs);
    glGenBuffers(NS, VBOs);
    for (int i = 0; i < NS; i++) {
        glBindVertexArray(VAOs[i]);
        glBindBuffer(GL_ARRAY_BUFFER, VBOs[i]);
        glBufferData(GL_ARRAY_BUFFER, shapeSz[i] * 8 * sizeof(float), shapes[i], GL_STATIC_DRAW);
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
        glEnableVertexAttribArray(2);
    }

    // ── Texturas ──────────────────────────────────────────────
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
            std::cout << "OK: " << path << "\n";
        }
        else std::cout << "ERROR: " << path << "\n";
        stbi_image_free(data);
        return tex;
        };

    unsigned int tSol = loadTex("textures/DiaSoleado.jpeg");
    unsigned int tNev = loadTex("textures/DiaNevado.jpg");
    unsigned int tAgu = loadTex("textures/Agua.jpg");
    unsigned int tHie = loadTex("textures/Hielo.jpg");

    shader.use();
    shader.setInt("texture1", 0); // DiaSoleado → grupo 1 inicial
    shader.setInt("texture2", 1); // DiaNevado  → grupo 1 alternativa
    shader.setInt("texture3", 2); // Agua       → grupo 2 inicial
    shader.setInt("texture4", 3); // Hielo      → grupo 2 alternativa

    unsigned int tLoc = glGetUniformLocation(shader.ID, "transform");

    // ── Estado del rebote del Tangram B ───────────────────────
    float bx = 0.0f, by = 0.0f, bvx = 0.35f, bvy = 0.27f;
    float lastT = (float)glfwGetTime();

    // ── Render loop ───────────────────────────────────────────
    while (!glfwWindowShouldClose(window))
    {
        float now = (float)glfwGetTime();
        float dt = now - lastT;
        if (dt > 0.05f) dt = 0.05f;
        lastT = now;

        processInput(window);

        float t = now * speedMult; // tiempo escalado por velocidad

        // Actualizar rebote del Tangram B
        bx += bvx * dt * speedMult;
        by += bvy * dt * speedMult;
        const float LIM = 0.55f;
        if (bx > LIM || bx < -LIM) bvx = -bvx;
        if (by > LIM || by < -LIM) bvy = -bvy;
        bx = glm::clamp(bx, -LIM, LIM);
        by = glm::clamp(by, -LIM, LIM);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        shader.use();
        shader.setFloat("blendFactor", blendFactor);

        glActiveTexture(GL_TEXTURE0); glBindTexture(GL_TEXTURE_2D, tSol);
        glActiveTexture(GL_TEXTURE1); glBindTexture(GL_TEXTURE_2D, tNev);
        glActiveTexture(GL_TEXTURE2); glBindTexture(GL_TEXTURE_2D, tAgu);
        glActiveTexture(GL_TEXTURE3); glBindTexture(GL_TEXTURE_2D, tHie);

        glm::mat4 M;

        // ══════════════════════════════════════════════════════
        // TANGRAM A — orbita alrededor del centro izquierdo
        // Cada pieza orbita + rota individualmente
        // Centro de orbita: (-0.45, 0.0)
        // ══════════════════════════════════════════════════════
        float cAx = -0.45f, cAy = 0.0f;

        struct OrbPiece { int shape; int grp; float oR; float oSpd; float oPh; float rSpd; float sB; float sP; float sF; };

        OrbPiece tA[7] = {
            //  shp grp  oR    oSpd  oPh    rSpd   sB     sP    sF
                { 0, 1,  0.00f, 0.0f, 0.00f,  1.5f, 0.90f, 0.10f, 1.2f }, // amarillo: gira en centro
                { 1, 2,  0.28f, 0.7f, 0.00f,  2.0f, 0.85f, 0.12f, 2.0f }, // rojo: orbita rapida
                { 2, 1,  0.38f, 0.5f, 1.05f, -1.5f, 0.85f, 0.15f, 1.5f }, // v.claro: orbita, gira inv
                { 3, 2,  0.33f, 0.6f, 2.09f,  1.8f, 0.85f, 0.10f, 1.8f }, // naranja: orbita media
                { 4, 1,  0.40f, 0.4f, 3.14f, -1.0f, 0.85f, 0.18f, 0.9f }, // v.oscuro: lento
                { 5, 2,  0.30f, 0.9f, 4.19f,  2.5f, 0.85f, 0.08f, 2.5f }, // celeste: mas rapido
                { 6, 1,  0.35f, 0.7f, 5.24f, -2.0f, 0.85f, 0.12f, 1.6f }, // azul: media inv
        };

        for (auto& p : tA) {
            float s = p.sB + p.sP * sinf(t * p.sF * 6.2831f + p.oPh);
            float ang = t * p.oSpd + p.oPh;
            float px = cAx + p.oR * cosf(ang);
            float py = cAy + p.oR * sinf(ang);

            M = glm::mat4(1.0f);
            M = glm::translate(M, glm::vec3(px, py, 0.0f));
            M = glm::rotate(M, t * p.rSpd, glm::vec3(0, 0, 1));
            M = glm::scale(M, glm::vec3(s, s, 1.0f));

            glUniformMatrix4fv(tLoc, 1, GL_FALSE, glm::value_ptr(M));
            shader.setInt("activeGroup", p.grp);
            glBindVertexArray(VAOs[p.shape]);
            glDrawArrays(GL_TRIANGLES, 0, shapeSz[p.shape]);
        }

        // ══════════════════════════════════════════════════════
        // TANGRAM B — rebota como bloque, rotacion global
        // Cada pieza mantiene posicion relativa fija al bloque
        // pero tiene escala pulsante propia
        // ══════════════════════════════════════════════════════

        // Posiciones relativas fijas dentro del bloque (tangram armado)
        struct FixPiece { int shape; int grp; float rx; float ry; float rRot; float sB; float sP; float sF; };

        FixPiece tB[7] = {
            //  shp grp   rx     ry    rRot   sB     sP    sF
                { 0, 2,  0.00f, 0.18f, 0.0f,  0.75f, 0.12f, 1.3f }, // amarillo arriba
                { 1, 1, -0.20f, 0.00f, 0.0f,  0.75f, 0.08f, 2.1f }, // rojo izq
                { 2, 2,  0.20f, 0.05f, 0.0f,  0.75f, 0.15f, 1.7f }, // v.claro der
                { 3, 1,  0.00f,-0.18f, 0.0f,  0.75f, 0.10f, 0.8f }, // naranja abajo
                { 4, 2, -0.18f, 0.18f, 0.0f,  0.75f, 0.06f, 2.4f }, // v.oscuro arriba-izq
                { 5, 1,  0.18f,-0.18f, 0.0f,  0.75f, 0.14f, 1.1f }, // celeste abajo-der
                { 6, 2,  0.00f, 0.00f, 0.0f,  0.75f, 0.09f, 1.9f }, // azul centro
        };

        // Rotacion global del bloque B (lenta)
        float globalRot = t * 0.4f;

        for (auto& p : tB) {
            float s = p.sB + p.sP * sinf(t * p.sF * 6.2831f + p.rx + p.ry);

            // Posicion final = rebote + rotacion del bloque aplicada a offset relativo
            float cosR = cosf(globalRot), sinR = sinf(globalRot);
            float wx = bx + p.rx * cosR - p.ry * sinR;
            float wy = by + p.rx * sinR + p.ry * cosR;

            M = glm::mat4(1.0f);
            M = glm::translate(M, glm::vec3(wx, wy, 0.0f));
            M = glm::rotate(M, globalRot, glm::vec3(0, 0, 1));  // rotacion del bloque
            M = glm::scale(M, glm::vec3(s, s, 1.0f));

            glUniformMatrix4fv(tLoc, 1, GL_FALSE, glm::value_ptr(M));
            shader.setInt("activeGroup", p.grp);
            glBindVertexArray(VAOs[p.shape]);
            glDrawArrays(GL_TRIANGLES, 0, shapeSz[p.shape]);
        }

        // ══════════════════════════════════════════════════════
        // PIEZAS SUELTAS — 3 piezas flotando independientemente
        // Cada una con trayectoria Lissajous (sin/cos distintos)
        // + rotacion propia + escala pulsante
        // ══════════════════════════════════════════════════════

        struct FreePiece { int shape; int grp; float ax; float ay; float fx; float fy; float phx; float phy; float rSpd; float sB; float sP; float sF; };

        FreePiece fp[3] = {
            //  shp grp   ax    ay    fx    fy    phx   phy   rSpd  sB     sP    sF
                { 2, 1,  0.70f,0.65f, 1.3f, 2.1f, 0.0f, 0.5f,  3.0f, 0.55f, 0.20f, 1.4f }, // v.claro: Lissajous
                { 5, 2,  0.65f,0.70f, 2.0f, 1.0f, 1.0f, 0.0f, -2.5f, 0.50f, 0.18f, 2.2f }, // celeste: Lissajous
                { 0, 1,  0.60f,0.60f, 1.7f, 1.3f, 0.8f, 1.2f,  4.0f, 0.45f, 0.22f, 0.7f }, // amarillo: Lissajous
        };

        for (auto& p : fp) {
            float s = p.sB + p.sP * sinf(t * p.sF * 6.2831f);
            float px = p.ax * sinf(t * p.fx + p.phx);
            float py = p.ay * cosf(t * p.fy + p.phy);

            M = glm::mat4(1.0f);
            M = glm::translate(M, glm::vec3(px, py, 0.0f));
            M = glm::rotate(M, t * p.rSpd, glm::vec3(0, 0, 1));
            M = glm::scale(M, glm::vec3(s, s, 1.0f));

            glUniformMatrix4fv(tLoc, 1, GL_FALSE, glm::value_ptr(M));
            shader.setInt("activeGroup", p.grp);
            glBindVertexArray(VAOs[p.shape]);
            glDrawArrays(GL_TRIANGLES, 0, shapeSz[p.shape]);
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glDeleteVertexArrays(NS, VAOs);
    glDeleteBuffers(NS, VBOs);
    glfwTerminate();
    return 0;
}

void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    // Transicion suave de texturas (identico al codigo de referencia)
    if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
        blendFactor += 0.001f;
        if (blendFactor > 1.0f) blendFactor = 1.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
        blendFactor -= 0.001f;
        if (blendFactor < 0.0f) blendFactor = 0.0f;
    }

    // Velocidad global
    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
        speedMult += 0.005f;
        if (speedMult > 4.0f) speedMult = 4.0f;
    }
    if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
        speedMult -= 0.005f;
        if (speedMult < 0.1f) speedMult = 0.1f;
    }
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    int side = std::min(width, height);
    glViewport(0, 0, side, side);
}