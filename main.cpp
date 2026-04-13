#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <algorithm>
#include <cmath>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include <Windows.h>

using namespace std;

//const unsigned int SCR_WIDTH = 1200;
//const unsigned int SCR_HEIGHT = 800;
//
//struct Cubie {
//    glm::ivec3 gridPos;      // логическая позиция: -1, 0, 1
//    glm::mat4 orientation;   // накопленная ориентация малого кубика
//};
//
//enum class Axis { X, Y, Z };
//
//struct MoveAnimation {
//    bool active = false;
//    Axis axis = Axis::X;
//    int layer = 0;          // -1,0,1
//    int dir = 1;            // +1 or -1
//    float angle = 0.0f;     // текущий угол
//    float speed = 180.0f;   // градусов/сек
//};
//
//vector<Cubie> cubies;
//MoveAnimation anim;
//
//int selectedLayer = 1; // 0->-1, 1->0, 2->1
//
//GLuint shaderProgram;
//GLuint VAO, VBO;
//
//float deltaTime = 0.0f;
//float lastFrame = 0.0f;
//
//float globalRotX = 25.0f;
//float globalRotY = 35.0f;
//
//bool leftMousePressed = false;
//double lastMouseX = 0.0;
//double lastMouseY = 0.0;
//
//// -------- ШЕЙДЕРЫ --------
//const char* vertexShaderSource = R"(
//#version 330 core
//layout (location = 0) in vec3 aPos;
//layout (location = 1) in vec3 aColor;
//
//out vec3 ourColor;
//
//uniform mat4 model;
//uniform mat4 view;
//uniform mat4 projection;
//
//void main() {
//    gl_Position = projection * view * model * vec4(aPos, 1.0);
//    ourColor = aColor;
//}
//)";
//
//const char* fragmentShaderSource = R"(
//#version 330 core
//in vec3 ourColor;
//out vec4 FragColor;
//
//void main() {
//    FragColor = vec4(ourColor, 1.0);
//}
//)";
//
//// -------- УТИЛИТЫ --------
//void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
//    glViewport(0, 0, width, height);
//}
//
//GLuint compileShader(GLenum type, const char* src) {
//    GLuint shader = glCreateShader(type);
//    glShaderSource(shader, 1, &src, nullptr);
//    glCompileShader(shader);
//
//    int success;
//    char infoLog[512];
//    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
//    if (!success) {
//        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
//        cerr << "Shader compile error:\n" << infoLog << endl;
//    }
//    return shader;
//}
//
//GLuint createShaderProgram() {
//    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
//    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);
//
//    GLuint prog = glCreateProgram();
//    glAttachShader(prog, vs);
//    glAttachShader(prog, fs);
//    glLinkProgram(prog);
//
//    int success;
//    char infoLog[512];
//    glGetProgramiv(prog, GL_LINK_STATUS, &success);
//    if (!success) {
//        glGetProgramInfoLog(prog, 512, nullptr, infoLog);
//        cerr << "Program link error:\n" << infoLog << endl;
//    }
//
//    glDeleteShader(vs);
//    glDeleteShader(fs);
//    return prog;
//}
//
//glm::vec3 getStickerColor(int face) {
//    // 0:+X, 1:-X, 2:+Y, 3:-Y, 4:+Z, 5:-Z
//    switch (face) {
//    case 0: return { 1.0f, 0.0f, 0.0f };     // красный
//    case 1: return { 1.0f, 0.5f, 0.0f };     // оранжевый
//    case 2: return { 1.0f, 1.0f, 1.0f };     // белый
//    case 3: return { 1.0f, 1.0f, 0.0f };     // жёлтый
//    case 4: return { 0.0f, 0.7f, 0.0f };     // зелёный
//    case 5: return { 0.0f, 0.3f, 1.0f };     // синий
//    default: return { 0.1f, 0.1f, 0.1f };
//    }
//}
//
//void buildCubeGeometry() {
//    // Куб с цветными гранями
//    // Каждая вершина: position (3) + color (3)
//    vector<float> vertices;
//
//    auto addFace = [&](glm::vec3 v0, glm::vec3 v1, glm::vec3 v2, glm::vec3 v3, glm::vec3 color) {
//        // 2 треугольника
//        vector<glm::vec3> faceVerts = { v0, v1, v2, v2, v3, v0 };
//        for (auto& v : faceVerts) {
//            vertices.push_back(v.x);
//            vertices.push_back(v.y);
//            vertices.push_back(v.z);
//            vertices.push_back(color.r);
//            vertices.push_back(color.g);
//            vertices.push_back(color.b);
//        }
//    };
//
//    float s = 0.45f;
//
//    // +X
//    addFace({ s,-s,-s }, { s, s,-s }, { s, s, s }, { s,-s, s }, getStickerColor(0));
//    // -X
//    addFace({ -s,-s, s }, { -s, s, s }, { -s, s,-s }, { -s,-s,-s }, getStickerColor(1));
//    // +Y
//    addFace({ -s, s,-s }, { -s, s, s }, { s, s, s }, { s, s,-s }, getStickerColor(2));
//    // -Y
//    addFace({ -s,-s, s }, { -s,-s,-s }, { s,-s,-s }, { s,-s, s }, getStickerColor(3));
//    // +Z
//    addFace({ -s,-s, s }, { s,-s, s }, { s, s, s }, { -s, s, s }, getStickerColor(4));
//    // -Z
//    addFace({ s,-s,-s }, { -s,-s,-s }, { -s, s,-s }, { s, s,-s }, getStickerColor(5));
//
//    glGenVertexArrays(1, &VAO);
//    glGenBuffers(1, &VBO);
//
//    glBindVertexArray(VAO);
//    glBindBuffer(GL_ARRAY_BUFFER, VBO);
//    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
//
//    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
//    glEnableVertexAttribArray(0);
//
//    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
//    glEnableVertexAttribArray(1);
//}
//
//void initCubies() {
//    cubies.clear();
//    for (int x = -1; x <= 1; ++x) {
//        for (int y = -1; y <= 1; ++y) {
//            for (int z = -1; z <= 1; ++z) {
//                Cubie c;
//                c.gridPos = { x, y, z };
//                c.orientation = glm::mat4(1.0f);
//                cubies.push_back(c);
//            }
//        }
//    }
//}
//
//bool cubieInLayer(const Cubie& c, Axis axis, int layer) {
//    if (axis == Axis::X) return c.gridPos.x == layer;
//    if (axis == Axis::Y) return c.gridPos.y == layer;
//    return c.gridPos.z == layer;
//}
//
//glm::mat4 getAxisRotation(Axis axis, float angleDeg) {
//    float rad = glm::radians(angleDeg);
//    if (axis == Axis::X) return glm::rotate(glm::mat4(1.0f), rad, glm::vec3(1, 0, 0));
//    if (axis == Axis::Y) return glm::rotate(glm::mat4(1.0f), rad, glm::vec3(0, 1, 0));
//    return glm::rotate(glm::mat4(1.0f), rad, glm::vec3(0, 0, 1));
//}
//
//glm::ivec3 rotateGridPos90(glm::ivec3 p, Axis axis, int dir) {
//    // dir = +1 or -1
//    // Поворот на 90 градусов вокруг начала координат
//    if (axis == Axis::X) {
//        // y,z
//        return (dir > 0) ? glm::ivec3(p.x, -p.z, p.y)
//            : glm::ivec3(p.x, p.z, -p.y);
//    }
//    if (axis == Axis::Y) {
//        // x,z
//        return (dir > 0) ? glm::ivec3(p.z, p.y, -p.x)
//            : glm::ivec3(-p.z, p.y, p.x);
//    }
//    // Axis::Z
//    return (dir > 0) ? glm::ivec3(-p.y, p.x, p.z)
//        : glm::ivec3(p.y, -p.x, p.z);
//}
//
//void finalizeMove() {
//    for (auto& c : cubies) {
//        if (cubieInLayer(c, anim.axis, anim.layer)) {
//            c.gridPos = rotateGridPos90(c.gridPos, anim.axis, anim.dir);
//            c.orientation = getAxisRotation(anim.axis, 90.0f * anim.dir) * c.orientation;
//        }
//    }
//    anim.active = false;
//    anim.angle = 0.0f;
//}
//
//void startMove(Axis axis, int layer, int dir) {
//    if (anim.active) return;
//    anim.active = true;
//    anim.axis = axis;
//    anim.layer = layer;
//    anim.dir = dir;
//    anim.angle = 0.0f;
//}
//
//int currentLayerValue() {
//    return selectedLayer - 1; // 0->-1, 1->0, 2->1
//}
//
//void processInput(GLFWwindow* window) {
//    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
//        glfwSetWindowShouldClose(window, true);
//
//    static bool key1Pressed = false;
//    static bool key2Pressed = false;
//    static bool key3Pressed = false;
//    static bool qPressed = false;
//    static bool wPressed = false;
//    static bool ePressed = false;
//
//    bool shift = glfwGetKey(window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS ||
//        glfwGetKey(window, GLFW_KEY_RIGHT_SHIFT) == GLFW_PRESS;
//
//    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS && !key1Pressed) {
//        selectedLayer = 0;
//        key1Pressed = true;
//    }
//    if (glfwGetKey(window, GLFW_KEY_1) == GLFW_RELEASE) key1Pressed = false;
//
//    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS && !key2Pressed) {
//        selectedLayer = 1;
//        key2Pressed = true;
//    }
//    if (glfwGetKey(window, GLFW_KEY_2) == GLFW_RELEASE) key2Pressed = false;
//
//    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS && !key3Pressed) {
//        selectedLayer = 2;
//        key3Pressed = true;
//    }
//    if (glfwGetKey(window, GLFW_KEY_3) == GLFW_RELEASE) key3Pressed = false;
//
//    int dir = shift ? -1 : 1;
//
//    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS && !qPressed) {
//        startMove(Axis::X, currentLayerValue(), dir);
//        qPressed = true;
//    }
//    if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_RELEASE) qPressed = false;
//
//    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS && !wPressed) {
//        startMove(Axis::Y, currentLayerValue(), dir);
//        wPressed = true;
//    }
//    if (glfwGetKey(window, GLFW_KEY_W) == GLFW_RELEASE) wPressed = false;
//
//    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS && !ePressed) {
//        startMove(Axis::Z, currentLayerValue(), dir);
//        ePressed = true;
//    }
//    if (glfwGetKey(window, GLFW_KEY_E) == GLFW_RELEASE) ePressed = false;
//}
//
//void updateAnimation(float dt) {
//    if (!anim.active) return;
//
//    anim.angle += anim.speed * dt;
//    if (anim.angle >= 90.0f) {
//        finalizeMove();
//    }
//}
//
//void drawCubie(const Cubie& c, const glm::mat4& view, const glm::mat4& projection) {
//    glm::mat4 model = glm::mat4(1.0f);
//
//    // Базовый сдвиг по сетке
//    glm::vec3 pos = glm::vec3(c.gridPos) * 1.05f;
//
//    // Временный поворот текущего слоя
//    if (anim.active && cubieInLayer(c, anim.axis, anim.layer)) {
//        glm::mat4 tempRot = getAxisRotation(anim.axis, anim.angle * anim.dir);
//        model = glm::translate(model, pos);
//        model = tempRot * model;
//    }
//    else {
//        model = glm::translate(model, pos);
//    }
//
//    // Ориентация маленького кубика
//    model = model * c.orientation;
//
//    GLint modelLoc = glGetUniformLocation(shaderProgram, "model");
//    GLint viewLoc = glGetUniformLocation(shaderProgram, "view");
//    GLint projLoc = glGetUniformLocation(shaderProgram, "projection");
//
//    glUniformMatrix4fv(modelLoc, 1, GL_FALSE, glm::value_ptr(model));
//    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));
//    glUniformMatrix4fv(projLoc, 1, GL_FALSE, glm::value_ptr(projection));
//
//    glBindVertexArray(VAO);
//    glDrawArrays(GL_TRIANGLES, 0, 36);
//}
//
//void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
//    if (button == GLFW_MOUSE_BUTTON_LEFT) {
//        if (action == GLFW_PRESS) {
//            leftMousePressed = true;
//            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
//        }
//        else if (action == GLFW_RELEASE) {
//            leftMousePressed = false;
//        }
//    }
//}
//
//void cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
//    if (!leftMousePressed) return;
//
//    double dx = xpos - lastMouseX;
//    double dy = ypos - lastMouseY;
//
//    lastMouseX = xpos;
//    lastMouseY = ypos;
//
//    float sensitivity = 0.4f;
//
//    globalRotY += static_cast<float>(dx) * sensitivity;
//    globalRotX += static_cast<float>(dy) * sensitivity;
//}

void drawCubeScaled(
    const glm::vec3& pos,
    const glm::vec3& scale,
    const glm::mat4& view,
    const glm::mat4& projection,
    float brightness
);
const unsigned int SCR_WIDTH = 1280;
const unsigned int SCR_HEIGHT = 720;

const float PI = 3.1415926535f;
const float GRAVITY = 9.81f;

// ---------- Настраиваемые параметры ----------
float launchAngleDeg = 40.0f;
float launchSpeed = 12.0f;
float angularSpeedDeg = 540.0f;

// ---------- Режимы ----------
bool setupMode = true;
bool paused = false;
bool followObject = false;

// ---------- Камера ----------
float orbitYaw = -35.0f;
float orbitPitch = 20.0f;
float cameraDistance = 16.0f;

bool leftMousePressed = false;
double lastMouseX = 0.0;
double lastMouseY = 0.0;

// ---------- Время ----------
float deltaTime = 0.0f;
float lastFrame = 0.0f;

// ---------- OpenGL ----------
GLuint shaderProgram = 0;
GLuint cylinderVAO = 0, cylinderVBO = 0;
GLuint cubeVAO = 0, cubeVBO = 0;
GLuint lineVAO = 0, lineVBO = 0;
GLuint previewLineVAO = 0, previewLineVBO = 0;
int cylinderVertexCount = 0;

// ---------- Геометрия/физика палки ----------
struct StickState
{
    glm::vec3 pos{1.4f, 2.9f, 0.0f};
    glm::vec3 vel{0.0f, 0.0f, 0.0f};
    float spinDeg = 0.0f;
    bool active = false;
};

// ---------- Кольцо и счёт ----------
GLuint ringVAO = 0, ringVBO = 0;
int ringVertexCount = 0;

glm::vec3 ringCenter(38.0f, 6.0f, 0.0f);
float ringRadius = 2.2f;
float ringTubeThickness = 0.18f;

int score = 0;
bool scoreAwardedThisThrow = false;


StickState stick;

const float stickLength = 3.0f;
const float stickRadius = 0.16f;

// Упрощённые границы мира
const float groundY = 0.0f;
const float leftWallX = -6.0f;
const float rightWallX = 60.0f;
const float backWallZ = -12.0f;
const float frontWallZ = 12.0f;

// Для следа
std::vector<glm::vec3> trailPoints;
float trailAccumulator = 0.0f;

// ---------- Шейдеры ----------
const char* vertexShaderSource = R"(
#version 330 core
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aColor;

out vec3 fragColor;

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    gl_Position = projection * view * model * vec4(aPos, 1.0);
    fragColor = aColor;
}
)";

const char* fragmentShaderSource = R"(
#version 330 core
in vec3 fragColor;
out vec4 FragColor;

uniform float brightness;

void main()
{
    vec3 color = clamp(fragColor * brightness, 0.0, 1.0);
    FragColor = vec4(color, 1.0);
}
)";

// ---------- Утилиты ----------
GLuint compileShader(GLenum type, const char* source)
{
    GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    int success = 0;
    char infoLog[512]{};
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (!success)
    {
        glGetShaderInfoLog(shader, 512, nullptr, infoLog);
        std::cerr << "Shader compile error:\n" << infoLog << std::endl;
    }
    return shader;
}

GLuint createShaderProgram()
{
    GLuint vs = compileShader(GL_VERTEX_SHADER, vertexShaderSource);
    GLuint fs = compileShader(GL_FRAGMENT_SHADER, fragmentShaderSource);

    GLuint program = glCreateProgram();
    glAttachShader(program, vs);
    glAttachShader(program, fs);
    glLinkProgram(program);

    int success = 0;
    char infoLog[512]{};
    glGetProgramiv(program, GL_LINK_STATUS, &success);
    if (!success)
    {
        glGetProgramInfoLog(program, 512, nullptr, infoLog);
        std::cerr << "Program link error:\n" << infoLog << std::endl;
    }

    glDeleteShader(vs);
    glDeleteShader(fs);
    return program;
}

void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
    glViewport(0, 0, width, height);
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if (action == GLFW_PRESS)
        {
            leftMousePressed = true;
            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
        }
        else if (action == GLFW_RELEASE)
        {
            leftMousePressed = false;
        }
    }
}

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    if (!leftMousePressed || followObject) return;

    double dx = xpos - lastMouseX;
    double dy = ypos - lastMouseY;
    lastMouseX = xpos;
    lastMouseY = ypos;

    const float sensitivity = 0.25f;
    orbitYaw += static_cast<float>(dx) * sensitivity;
    orbitPitch += static_cast<float>(dy) * sensitivity;

    orbitPitch = std::clamp(orbitPitch, -89.0f, 89.0f);
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset)
{
    cameraDistance -= static_cast<float>(yoffset);
    cameraDistance = std::clamp(cameraDistance, 5.0f, 40.0f);
}

void setMatrices(const glm::mat4& model, const glm::mat4& view, const glm::mat4& projection, float brightness = 1.0f)
{
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));
    glUniform1f(glGetUniformLocation(shaderProgram, "brightness"), brightness);
}

// ---------- Построение геометрии ----------
void addVertex(std::vector<float>& data, const glm::vec3& pos, const glm::vec3& color)
{
    data.push_back(pos.x);
    data.push_back(pos.y);
    data.push_back(pos.z);
    data.push_back(color.r);
    data.push_back(color.g);
    data.push_back(color.b);
}

void buildCylinder(float radius, float length, int segments)
{
    std::vector<float> vertices;

    glm::vec3 sideColor(0.70f, 0.43f, 0.15f);
    glm::vec3 capColor(0.55f, 0.30f, 0.10f);
    float halfLen = length * 0.5f;

    for (int i = 0; i < segments; ++i)
    {
        float a0 = 2.0f * PI * i / segments;
        float a1 = 2.0f * PI * (i + 1) / segments;

        glm::vec3 p0(-halfLen, radius * std::cos(a0), radius * std::sin(a0));
        glm::vec3 p1(halfLen, radius * std::cos(a0), radius * std::sin(a0));
        glm::vec3 p2(halfLen, radius * std::cos(a1), radius * std::sin(a1));
        glm::vec3 p3(-halfLen, radius * std::cos(a1), radius * std::sin(a1));

        addVertex(vertices, p0, sideColor);
        addVertex(vertices, p1, sideColor);
        addVertex(vertices, p2, sideColor);

        addVertex(vertices, p2, sideColor);
        addVertex(vertices, p3, sideColor);
        addVertex(vertices, p0, sideColor);
    }

    glm::vec3 leftCenter(-halfLen, 0.0f, 0.0f);
    glm::vec3 rightCenter(halfLen, 0.0f, 0.0f);

    for (int i = 0; i < segments; ++i)
    {
        float a0 = 2.0f * PI * i / segments;
        float a1 = 2.0f * PI * (i + 1) / segments;

        glm::vec3 l0(-halfLen, radius * std::cos(a0), radius * std::sin(a0));
        glm::vec3 l1(-halfLen, radius * std::cos(a1), radius * std::sin(a1));
        addVertex(vertices, leftCenter, capColor);
        addVertex(vertices, l1, capColor);
        addVertex(vertices, l0, capColor);

        glm::vec3 r0(halfLen, radius * std::cos(a0), radius * std::sin(a0));
        glm::vec3 r1(halfLen, radius * std::cos(a1), radius * std::sin(a1));
        addVertex(vertices, rightCenter, capColor);
        addVertex(vertices, r0, capColor);
        addVertex(vertices, r1, capColor);
    }

    cylinderVertexCount = static_cast<int>(vertices.size() / 6);

    glGenVertexArrays(1, &cylinderVAO);
    glGenBuffers(1, &cylinderVBO);

    glBindVertexArray(cylinderVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cylinderVBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void buildCube()
{
    const float s = 0.5f;
    std::vector<float> v;

    auto face = [&](glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d, glm::vec3 color)
    {
        addVertex(v, a, color); addVertex(v, b, color); addVertex(v, c, color);
        addVertex(v, c, color); addVertex(v, d, color); addVertex(v, a, color);
    };

    glm::vec3 top(0.75f, 0.75f, 0.78f);
    glm::vec3 side(0.55f, 0.55f, 0.60f);
    glm::vec3 dark(0.42f, 0.42f, 0.48f);

    face({ s,-s,-s }, { s, s,-s }, { s, s, s }, { s,-s, s }, side);
    face({ -s,-s, s }, { -s, s, s }, { -s, s,-s }, { -s,-s,-s }, side);
    face({ -s, s,-s }, { -s, s, s }, { s, s, s }, { s, s,-s }, top);
    face({ -s,-s, s }, { -s,-s,-s }, { s,-s,-s }, { s,-s, s }, dark);
    face({ -s,-s, s }, { s,-s, s }, { s, s, s }, { -s, s, s }, side);
    face({ s,-s,-s }, { -s,-s,-s }, { -s, s,-s }, { s, s,-s }, side);

    glGenVertexArrays(1, &cubeVAO);
    glGenBuffers(1, &cubeVBO);

    glBindVertexArray(cubeVAO);
    glBindBuffer(GL_ARRAY_BUFFER, cubeVBO);
    glBufferData(GL_ARRAY_BUFFER, v.size() * sizeof(float), v.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}
void buildRing(int segments = 96)
{
    std::vector<float> vertices;
    glm::vec3 color(1.0f, 0.85f, 0.15f);

    float outerR = ringRadius + ringTubeThickness;
    float innerR = ringRadius - ringTubeThickness;

    for (int i = 0; i < segments; ++i)
    {
        float a0 = 2.0f * PI * i / segments;
        float a1 = 2.0f * PI * (i + 1) / segments;

        glm::vec3 p0(0.0f, std::cos(a0) * outerR, std::sin(a0) * outerR);
        glm::vec3 p1(0.0f, std::cos(a1) * outerR, std::sin(a1) * outerR);
        glm::vec3 p2(0.0f, std::cos(a1) * innerR, std::sin(a1) * innerR);
        glm::vec3 p3(0.0f, std::cos(a0) * innerR, std::sin(a0) * innerR);

        addVertex(vertices, p0, color);
        addVertex(vertices, p1, color);
        addVertex(vertices, p2, color);

        addVertex(vertices, p2, color);
        addVertex(vertices, p3, color);
        addVertex(vertices, p0, color);
    }

    ringVertexCount = static_cast<int>(vertices.size() / 6);

    glGenVertexArrays(1, &ringVAO);
    glGenBuffers(1, &ringVBO);

    glBindVertexArray(ringVAO);
    glBindBuffer(GL_ARRAY_BUFFER, ringVBO);
    glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void drawRing(const glm::mat4& view, const glm::mat4& projection)
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, ringCenter);

    // Кольцо лежит в плоскости YZ, это удобно:
    // палка летит в основном вдоль X и проходит через плоскость кольца
    setMatrices(model, view, projection, 1.15f);

    glBindVertexArray(ringVAO);
    glDrawArrays(GL_TRIANGLES, 0, ringVertexCount);

    // Стойка кольца
    drawCubeScaled(
        glm::vec3(ringCenter.x, ringCenter.y - 3.2f, ringCenter.z),
        glm::vec3(0.18f, 3.0f, 0.18f),
        view,
        projection,
        0.9f
    );

    drawCubeScaled(
        glm::vec3(ringCenter.x, groundY + 0.15f, ringCenter.z),
        glm::vec3(1.2f, 0.3f, 1.2f),
        view,
        projection,
        0.95f
    );
}

bool segmentCrossesRingPlane(const glm::vec3& p0, const glm::vec3& p1, glm::vec3& intersection)
{
    float xPlane = ringCenter.x;

    float d0 = p0.x - xPlane;
    float d1 = p1.x - xPlane;

    if ((d0 > 0.0f && d1 > 0.0f) || (d0 < 0.0f && d1 < 0.0f))
        return false;

    float denom = (p1.x - p0.x);
    if (std::abs(denom) < 1e-6f)
        return false;

    float t = (xPlane - p0.x) / denom;
    if (t < 0.0f || t > 1.0f)
        return false;

    intersection = p0 + t * (p1 - p0);
    return true;
}

void checkRingScore(const glm::vec3& oldPos, const glm::vec3& newPos)
{
    if (scoreAwardedThisThrow)
        return;

    const int samples = 12;
    float halfLen = stickLength * 0.5f;

    for (int i = 0; i < samples; ++i)
    {
        float tLine = static_cast<float>(i) / static_cast<float>(samples - 1);
        float yOffset = -halfLen + tLine * stickLength;

        glm::vec3 p0(oldPos.x, oldPos.y + yOffset, oldPos.z);
        glm::vec3 p1(newPos.x, newPos.y + yOffset, newPos.z);

        glm::vec3 hitPoint;
        if (segmentCrossesRingPlane(p0, p1, hitPoint))
        {
            float dy = hitPoint.y - ringCenter.y;
            float dz = hitPoint.z - ringCenter.z;
            float dist = std::sqrt(dy * dy + dz * dz);

            if (dist <= ringRadius)
            {
                score++;
                scoreAwardedThisThrow = true;
                break;
            }
        }
    }
}

void buildLineBuffer()
{
    glGenVertexArrays(1, &lineVAO);
    glGenBuffers(1, &lineVBO);

    glBindVertexArray(lineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

void buildPreviewLineBuffer()
{
    glGenVertexArrays(1, &previewLineVAO);
    glGenBuffers(1, &previewLineVBO);

    glBindVertexArray(previewLineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, previewLineVBO);
    glBufferData(GL_ARRAY_BUFFER, 0, nullptr, GL_DYNAMIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);
}

// ---------- Симуляция ----------
void resetSimulation()
{
    setupMode = true;
    paused = false;
    followObject = false;

    stick.pos = glm::vec3(8.0f, 4.0f, 0.0f);
    stick.vel = glm::vec3(0.0f);
    stick.spinDeg = 0.0f;
    stick.active = false;

    trailPoints.clear();
    trailPoints.push_back(stick.pos);
    trailAccumulator = 0.0f;

    orbitYaw = -30.0f;
    orbitPitch = 18.0f;
    cameraDistance = 28.0f;
}

void startSimulation()
{
    float angleRad = glm::radians(launchAngleDeg);

    stick.pos = glm::vec3(8.0f, 4.0f, 0.0f);
    stick.vel = glm::vec3(
        launchSpeed * std::cos(angleRad),
        launchSpeed * std::sin(angleRad),
        0.0f
    );
    stick.spinDeg = 0.0f;
    stick.active = true;

    setupMode = false;
    paused = false;
    scoreAwardedThisThrow = false;

    trailPoints.clear();
    trailPoints.push_back(stick.pos);
    trailAccumulator = 0.0f;
}

glm::vec3 getStickBottom(const StickState& s)
{
    return glm::vec3(s.pos.x, s.pos.y - stickLength * 0.5f, s.pos.z);
}

glm::vec3 getStickTop(const StickState& s)
{
    return glm::vec3(s.pos.x, s.pos.y + stickLength * 0.5f, s.pos.z);
}
struct Contact
{
    bool hit = false;
    glm::vec3 normal{0.0f, 1.0f, 0.0f};
    float penetration = 0.0f;
};

glm::vec3 reflectVelocity(const glm::vec3& velocity, const glm::vec3& normal, float restitution, float friction)
{
    float vn = glm::dot(velocity, normal);
    glm::vec3 vNormal = vn * normal;
    glm::vec3 vTangent = velocity - vNormal;

    if (vn < 0.0f)
    {
        vNormal = -restitution * vNormal;
        vTangent *= friction;
    }

    return vNormal + vTangent;
}
Contact getPointContact(const glm::vec3& p)
{
    Contact c;

    // Земля
    if (p.y <= groundY)
    {
        c.hit = true;
        c.normal = glm::vec3(0.0f, 1.0f, 0.0f);
        c.penetration = groundY - p.y;
        return c;
    }

    // Левая стена
    if (p.x <= leftWallX)
    {
        c.hit = true;
        c.normal = glm::vec3(1.0f, 0.0f, 0.0f);
        c.penetration = leftWallX - p.x;
        return c;
    }

    // Правая стена
    if (p.x >= rightWallX)
    {
        c.hit = true;
        c.normal = glm::vec3(-1.0f, 0.0f, 0.0f);
        c.penetration = p.x - rightWallX;
        return c;
    }

    // Задняя стена
    if (p.z <= backWallZ)
    {
        c.hit = true;
        c.normal = glm::vec3(0.0f, 0.0f, 1.0f);
        c.penetration = backWallZ - p.z;
        return c;
    }

    // Передняя стена
    if (p.z >= frontWallZ)
    {
        c.hit = true;
        c.normal = glm::vec3(0.0f, 0.0f, -1.0f);
        c.penetration = p.z - frontWallZ;
        return c;
    }

    return c;
}

std::vector<glm::vec3> getStickSamplePoints(const StickState& s, int samples = 12)
{
    std::vector<glm::vec3> points;
    points.reserve(samples);

    float halfLen = stickLength * 0.5f;

    for (int i = 0; i < samples; ++i)
    {
        float t = static_cast<float>(i) / static_cast<float>(samples - 1);
        float yOffset = -halfLen + t * stickLength;

        points.push_back(glm::vec3(
            s.pos.x,
            s.pos.y + yOffset,
            s.pos.z
        ));
    }

    return points;
}


void handleCollisions()
{
    const float restitution = 0.68f; // упругость
    const float friction = 0.88f;    // трение
    const int samples = 16;

    std::vector<glm::vec3> points = getStickSamplePoints(stick, samples);

    bool anyCollision = false;
    glm::vec3 accumulatedNormal(0.0f);
    float maxPenetration = 0.0f;

    for (const glm::vec3& p : points)
    {
        Contact c = getPointContact(p);
        if (c.hit)
        {
            anyCollision = true;
            accumulatedNormal += c.normal;
            if (c.penetration > maxPenetration)
                maxPenetration = c.penetration;
        }
    }

    if (anyCollision)
    {
        glm::vec3 normal = glm::normalize(accumulatedNormal);

        // Выталкиваем палку наружу
        stick.pos += normal * maxPenetration;

        // Отражаем скорость
        stick.vel = reflectVelocity(stick.vel, normal, restitution, friction);
    }

    // Засыпание на земле
    std::vector<glm::vec3> newPoints = getStickSamplePoints(stick, samples);
    bool nearGround = false;

    for (const glm::vec3& p : newPoints)
    {
        if (p.y <= groundY + 0.02f)
        {
            nearGround = true;
            break;
        }
    }

    if (nearGround &&
        std::abs(stick.vel.x) < 0.15f &&
        std::abs(stick.vel.y) < 0.15f &&
        std::abs(stick.vel.z) < 0.15f)
    {
        stick.vel = glm::vec3(0.0f);
        stick.active = false;
    }
}

void updateSimulation(float dt)
{
    if (setupMode || paused || !stick.active)
        return;

    glm::vec3 oldPos = stick.pos;

    stick.vel.y -= GRAVITY * dt;
    stick.pos += stick.vel * dt;
    stick.spinDeg += angularSpeedDeg * dt;

    checkRingScore(oldPos, stick.pos);
    handleCollisions();

    trailAccumulator += dt;
    if (trailAccumulator >= 0.03f)
    {
        trailAccumulator = 0.0f;
        trailPoints.push_back(stick.pos);

        if (trailPoints.size() > 300)
            trailPoints.erase(trailPoints.begin());
    }
}

// ---------- Ввод ----------
void processInput(GLFWwindow* window)
{
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);

    static bool enterPressed = false;
    static bool rPressed = false;
    static bool cPressed = false;
    static bool spacePressed = false;

    if (setupMode)
    {
        if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)    launchAngleDeg += 40.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)  launchAngleDeg -= 40.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS) launchSpeed += 8.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)  launchSpeed -= 8.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)     angularSpeedDeg += 220.0f * deltaTime;
        if (glfwGetKey(window, GLFW_KEY_X) == GLFW_PRESS)     angularSpeedDeg -= 220.0f * deltaTime;

        launchAngleDeg = std::clamp(launchAngleDeg, 5.0f, 85.0f);
        launchSpeed = std::clamp(launchSpeed, 1.0f, 35.0f);
        angularSpeedDeg = std::clamp(angularSpeedDeg, -1440.0f, 1440.0f);

        if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_PRESS && !enterPressed)
        {
            startSimulation();
            enterPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_ENTER) == GLFW_RELEASE)
            enterPressed = false;
    }

    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_PRESS && !rPressed)
    {
        resetSimulation();
        rPressed = true;
    }
    if (glfwGetKey(window, GLFW_KEY_R) == GLFW_RELEASE)
        rPressed = false;

    if (!setupMode)
    {
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_PRESS && !cPressed)
        {
            followObject = !followObject;
            cPressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_C) == GLFW_RELEASE)
            cPressed = false;

        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_PRESS && !spacePressed)
        {
            paused = !paused;
            spacePressed = true;
        }
        if (glfwGetKey(window, GLFW_KEY_SPACE) == GLFW_RELEASE)
            spacePressed = false;
    }
}

// ---------- Камера ----------
glm::mat4 getViewMatrix()
{
    glm::vec3 target = followObject ? stick.pos : glm::vec3(20.0f, 4.0f, 0.0f);

    float yawRad = glm::radians(orbitYaw);
    float pitchRad = glm::radians(orbitPitch);

    glm::vec3 cameraPos;
    cameraPos.x = target.x + cameraDistance * std::cos(pitchRad) * std::cos(yawRad);
    cameraPos.y = target.y + cameraDistance * std::sin(pitchRad);
    cameraPos.z = target.z + cameraDistance * std::cos(pitchRad) * std::sin(yawRad);

    return glm::lookAt(cameraPos, target, glm::vec3(0.0f, 1.0f, 0.0f));
}

// ---------- Рендер объектов ----------
void drawCubeScaled(const glm::vec3& pos, const glm::vec3& scale, const glm::mat4& view, const glm::mat4& projection, float brightness = 1.0f)
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, pos);
    model = glm::scale(model, scale);
    setMatrices(model, view, projection, brightness);

    glBindVertexArray(cubeVAO);
    glDrawArrays(GL_TRIANGLES, 0, 36);
}

void drawEnvironment(const glm::mat4& view, const glm::mat4& projection)
{
    // Большая земля
    drawCubeScaled(glm::vec3(27.0f, -0.5f, 0.0f), glm::vec3(70.0f, 1.0f, 26.0f), view, projection, 0.95f);

    // Одна стартовая платформа
    drawCubeScaled(glm::vec3(8.0f, 2.2f, 0.0f), glm::vec3(6.0f, 0.4f, 4.0f), view, projection, 1.18f);

    // Боковые стены
    drawCubeScaled(glm::vec3(27.0f, 3.0f, -12.5f), glm::vec3(70.0f, 7.0f, 1.0f), view, projection, 0.85f);
    drawCubeScaled(glm::vec3(27.0f, 3.0f, 12.5f), glm::vec3(70.0f, 7.0f, 1.0f), view, projection, 0.85f);

    // Передняя и дальняя стены
    drawCubeScaled(glm::vec3(-6.5f, 3.0f, 0.0f), glm::vec3(1.0f, 7.0f, 24.0f), view, projection, 0.88f);
    drawCubeScaled(glm::vec3(60.5f, 3.0f, 0.0f), glm::vec3(1.0f, 7.0f, 24.0f), view, projection, 0.88f);
}


//void drawStickGhost(const glm::vec3& pos, float alphaLikeBrightness, const glm::mat4& view, const glm::mat4& projection)
//{
//    glm::vec3 velDir = stick.vel;
//    if (glm::length(velDir) < 0.001f)
//        velDir = glm::vec3(1.0f, 0.0f, 0.0f);
//
//    float angleXY = std::atan2(velDir.y, velDir.x);
//
//    glm::mat4 model(1.0f);
//    model = glm::translate(model, pos);
//    model = glm::rotate(model, angleXY, glm::vec3(0.0f, 0.0f, 1.0f));
//    model = glm::rotate(model, glm::radians(stick.spinDeg), glm::vec3(1.0f, 0.0f, 0.0f));
//    model = glm::scale(model, glm::vec3(0.96f));
//
//    setMatrices(model, view, projection, alphaLikeBrightness);
//    glBindVertexArray(cylinderVAO);
//    glDrawArrays(GL_TRIANGLES, 0, cylinderVertexCount);
//}

void drawStick(const glm::mat4& view, const glm::mat4& projection)
{
    glm::mat4 model(1.0f);
    model = glm::translate(model, stick.pos);

    // Цилиндр изначально лежит вдоль X, поворачиваем его вертикально вдоль Y
    model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 0.0f, 1.0f));

    // Собственное вращение вокруг вертикальной оси палки
    model = glm::rotate(model, glm::radians(stick.spinDeg), glm::vec3(0.0f, 1.0f, 0.0f));

    setMatrices(model, view, projection, 1.15f);
    glBindVertexArray(cylinderVAO);
    glDrawArrays(GL_TRIANGLES, 0, cylinderVertexCount);
}

void drawTrail(const glm::mat4& view, const glm::mat4& projection)
{
    if (trailPoints.size() < 2)
        return;

    std::vector<float> data;
    data.reserve(trailPoints.size() * 6);

    for (size_t i = 0; i < trailPoints.size(); ++i)
    {
        float t = static_cast<float>(i) / static_cast<float>(trailPoints.size() - 1);
        glm::vec3 color(0.7f + 0.3f * t, 0.9f, 1.0f);

        data.push_back(trailPoints[i].x);
        data.push_back(trailPoints[i].y);
        data.push_back(trailPoints[i].z);
        data.push_back(color.r);
        data.push_back(color.g);
        data.push_back(color.b);
    }

    glBindVertexArray(lineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, lineVBO);
    GLuint previewLineVAO = 0, previewLineVBO = 0;
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_DYNAMIC_DRAW);

    glm::mat4 model(1.0f);
    setMatrices(model, view, projection, 1.0f);

    glLineWidth(3.0f);
    glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(trailPoints.size()));
}

void drawPreviewTrajectory(const glm::mat4& view, const glm::mat4& projection)
{
    if (!setupMode)
        return;

    std::vector<float> data;

    glm::vec3 startPos(9.0f, 5.7f, 0.0f);
    float angleRad = glm::radians(launchAngleDeg);

    glm::vec3 velocity(
        launchSpeed * std::cos(angleRad),
        launchSpeed * std::sin(angleRad),
        0.0f
    );

    const float dt = 0.08f;
    const int maxSteps = 160;

    for (int i = 0; i < maxSteps; ++i)
    {
        float t = dt * i;

        glm::vec3 point;
        point.x = startPos.x + velocity.x * t;
        point.y = startPos.y + velocity.y * t - 0.5f * GRAVITY * t * t;
        point.z = startPos.z;

        // Останавливаем линию, когда нижний конец палки касается земли
        float bottomY = point.y - stickLength * 0.5f;
        if (bottomY <= groundY)
        {
            point.y = groundY + stickLength * 0.5f;
            data.push_back(point.x);
            data.push_back(point.y);
            data.push_back(point.z);
            data.push_back(1.0f);
            data.push_back(1.0f);
            data.push_back(1.0f);
            break;
        }

        // Также ограничим по правой стене
        if (point.x >= rightWallX - stickRadius)
            break;

        data.push_back(point.x);
        data.push_back(point.y);
        data.push_back(point.z);

        // светлая "призрачная" линия
        data.push_back(1.0f);
        data.push_back(1.0f);
        data.push_back(1.0f);
    }

    if (data.size() < 12)
        return;

    glBindVertexArray(previewLineVAO);
    glBindBuffer(GL_ARRAY_BUFFER, previewLineVBO);
    glBufferData(GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_DYNAMIC_DRAW);

    glm::mat4 model(1.0f);
    setMatrices(model, view, projection, 0.75f);

    glLineWidth(2.0f);
    glDrawArrays(GL_LINE_STRIP, 0, static_cast<GLsizei>(data.size() / 6));
}

std::string buildWindowTitle()
{
    std::ostringstream out;
    if (setupMode)
    {
        out << u8"Палка OpenGL | Счет: " << score
            << u8" |Параметры | Угол броска : " << static_cast<int>(launchAngleDeg)
            << u8"  Скорость броска: " << static_cast<int>(launchSpeed * 10.0f) / 10.0f
            << u8"  Скорость вращения: " << static_cast<int>(angularSpeedDeg)
            << u8" | Стрелка Вверх/Стрелка Вниз - Изменение угла | Стрелка Влево/Стрелка Вправо - Изменение скорости | Z/X Изменение скорости вращения | Enter - Бросить ";
    }
    else
    {
        out << u8"Палка OpenGl | "
            << (paused ? "PAUSE" : "RUNNING")
            << u8" | C Следить за палкой: " << (followObject ? "ON" : "OFF")
            << u8" | Левая кнопка мыши - вращать камеру | Колесико мышм - Зум | Space - Пауза | R Начать заново";
    }
    return out.str();
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    //glfwInit();
    //glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    //glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    //glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    //GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Rubik Cube OpenGL", nullptr, nullptr);
    //if (!window) {
    //    cerr << "Failed to create GLFW window" << endl;
    //    glfwTerminate();
    //    return -1;
    //}

    //glfwMakeContextCurrent(window);
    //glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    //glfwSetMouseButtonCallback(window, mouse_button_callback);
    //glfwSetCursorPosCallback(window, cursor_position_callback);

    //if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
    //    cerr << "Failed to initialize GLAD" << endl;
    //    return -1;
    //}

    //glEnable(GL_DEPTH_TEST);

    //shaderProgram = createShaderProgram();
    //buildCubeGeometry();
    //initCubies();

    //while (!glfwWindowShouldClose(window)) {
    //    float currentFrame = (float)glfwGetTime();
    //    deltaTime = currentFrame - lastFrame;
    //    lastFrame = currentFrame;

    //    processInput(window);
    //    updateAnimation(deltaTime);

    //    // плавное общее вращение всей сцены
    //    globalRotY += 18.0f * deltaTime;
    //    globalRotX += 10.0f * deltaTime;

    //    glClearColor(0.08f, 0.08f, 0.1f, 1.0f);
    //    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    //    glUseProgram(shaderProgram);

    //    glm::mat4 projection = glm::perspective(glm::radians(45.0f),
    //        (float)SCR_WIDTH / (float)SCR_HEIGHT,
    //        0.1f, 100.0f);

    //    glm::mat4 view = glm::mat4(1.0f);
    //    view = glm::translate(view, glm::vec3(0.0f, 0.0f, -10.0f));
    //    view = glm::rotate(view, glm::radians(globalRotX), glm::vec3(1, 0, 0));
    //    view = glm::rotate(view, glm::radians(globalRotY), glm::vec3(0, 1, 0));

    //    for (const auto& c : cubies) {
    //        drawCubie(c, view, projection);
    //    }

    //    glfwSwapBuffers(window);
    //    glfwPollEvents();

    //    string title = "Rubik Cube OpenGL | Layer: " + to_string(currentLayerValue()) +
    //        " | Keys: 1/2/3 select layer, Q/W/E rotate, Shift reverse";
    //    glfwSetWindowTitle(window, title.c_str());
    //}

    //glDeleteVertexArrays(1, &VAO);
    //glDeleteBuffers(1, &VBO);
    //glDeleteProgram(shaderProgram);

    //glfwTerminate();
    //return 0;
    if (!glfwInit())
    {
        std::cerr << "Failed to initialize GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "Thrown Stick", nullptr, nullptr);
    if (!window)
    {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
    glfwSetScrollCallback(window, scroll_callback);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cerr << "Failed to initialize GLAD\n";
        glfwTerminate();
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    shaderProgram = createShaderProgram();
    buildCylinder(stickRadius, stickLength, 48);
    buildCube();
    buildLineBuffer();
    buildPreviewLineBuffer();
    buildRing();
    resetSimulation();

    while (!glfwWindowShouldClose(window))
    {
        float currentFrame = static_cast<float>(glfwGetTime());
        deltaTime = currentFrame - lastFrame;
        lastFrame = currentFrame;

        processInput(window);
        updateSimulation(deltaTime);

        glClearColor(0.58f, 0.78f, 0.96f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);

        int width, height;
        glfwGetFramebufferSize(window, &width, &height);

        glm::mat4 view = getViewMatrix();
        glm::mat4 projection = glm::perspective(
            glm::radians(45.0f),
            static_cast<float>(width) / static_cast<float>(height),
            0.1f,
            100.0f
        );

        drawEnvironment(view, projection);
        drawRing(view, projection);
        drawPreviewTrajectory(view, projection);
        drawTrail(view, projection);
        drawStick(view, projection);

        glfwSwapBuffers(window);
        glfwPollEvents();

        glfwSetWindowTitle(window, buildWindowTitle().c_str());
    }

    glDeleteVertexArrays(1, &cylinderVAO);
    glDeleteBuffers(1, &cylinderVBO);
    glDeleteVertexArrays(1, &cubeVAO);
    glDeleteBuffers(1, &cubeVBO);
    glDeleteVertexArrays(1, &lineVAO);
    glDeleteBuffers(1, &lineVBO);
    glDeleteProgram(shaderProgram);

    glDeleteVertexArrays(1, &ringVAO);
    glDeleteBuffers(1, &ringVBO);

    glDeleteVertexArrays(1, &previewLineVAO);
    glDeleteBuffers(1, &previewLineVBO);

    glfwTerminate();
    return 0;
}