#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <random>

constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;
constexpr const char *WINDOW_TITLE = "OpenGL";

std::string readFile(const std::string &fileName)
{
    std::ifstream file(fileName);
    if (!file.is_open())
    {
        std::cout << "Failed to open file: " << fileName << std::endl;
    }
    std::stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

glm::vec3 generateRandomColor()
{
    static std::mt19937 gen(std::random_device{}());
    static std::uniform_real_distribution<float> dis(0.0f, 1.0f);
    return {dis(gen), dis(gen), dis(gen)};
}

int main()
{
    std::cout << "Hello OpenGL!" << std::endl;

    GLFWwindow *window;

    if (!glfwInit())
    {
        std::cout << "GLFW init failed" << std::endl;
        return -1;
    }

    window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, WINDOW_TITLE, NULL, NULL);
    if (!window)
    {
        std::cout << "Window creation failed" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
    glEnable(GL_DEPTH_TEST);
    glfwSwapInterval(1);

    // Information
    std::cout << glGetString(GL_VERSION) << std::endl;
    std::cout << glGetString(GL_RENDERER) << std::endl;

    // VBO & VAO Setup
    float vertices[] = {
        // Front (+Z)
        -0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        0.5f,

        // Back (-Z)
        -0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        -0.5f,
        -0.5f,

        // Right (+X)
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,

        // Left (-X)
        -0.5f,
        -0.5f,
        -0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        -0.5f,
        -0.5f,

        // Top (+Y)
        -0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        0.5f,

        // Bottom (-Y)
        -0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        0.5f,
        0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        0.5f,
        -0.5f,
        -0.5f,
        -0.5f,
    };

    // VBO is like opening lock to gpu memory to store data in it
    GLuint VBO;
    glGenBuffers(1, &VBO);
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    // VAO is like instructions on how to read this book (VBO in this case), things like textures, colors, so on get stored in here.
    GLuint VAO;
    glGenVertexArrays(1, &VAO);
    glBindVertexArray(VAO);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
    glEnableVertexAttribArray(0);

    // generate shader object, give source to object, compile object, check logs
    // create shader program, attach, link, check logs
    GLuint vertexShader = glCreateShader(GL_VERTEX_SHADER);
    GLint vertexSuccess = 0;
    std::string vertexCode = readFile("assets/shaders/vertex.glsl");
    const char *vertexShaderSource = vertexCode.c_str();
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);
    glGetShaderiv(vertexShader, GL_COMPILE_STATUS, &vertexSuccess);

    if (!vertexSuccess)
    {
        GLint logLength = 0;
        glGetShaderiv(vertexShader, GL_INFO_LOG_LENGTH, &logLength);

        std::string infoLog(logLength, '\0');
        glGetShaderInfoLog(vertexShader, logLength, nullptr, infoLog.data());

        std::cout << "Vertex shader failed to compile: " << infoLog << std::endl;
    }

    GLuint fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    GLint fragmentSuccess = 0;
    std::string fragmentCode = readFile("assets/shaders/fragment.glsl");
    const char *fragmentShaderSource = fragmentCode.c_str();
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);
    glGetShaderiv(fragmentShader, GL_COMPILE_STATUS, &fragmentSuccess);

    if (!fragmentSuccess)
    {
        GLint logLength = 0;
        glGetShaderiv(fragmentShader, GL_INFO_LOG_LENGTH, &logLength);

        std::string infoLog(logLength, '\0');
        glGetShaderInfoLog(fragmentShader, logLength, nullptr, infoLog.data());

        std::cout << "Fragment shader failed to compile: " << infoLog << std::endl;
    }

    GLuint shaderProgram = glCreateProgram();
    GLint shaderProgramSuccess = 0;
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);
    glGetProgramiv(shaderProgram, GL_LINK_STATUS, &shaderProgramSuccess);

    if (!shaderProgramSuccess)
    {
        GLint logLength = 0;
        glGetProgramiv(shaderProgram, GL_INFO_LOG_LENGTH, &logLength);

        std::string infoLog(logLength, '\0');
        glGetProgramInfoLog(shaderProgram, logLength, nullptr, infoLog.data());

        std::cout << "Shader program failed link: " << infoLog << std::endl;
    }

    // Camera
    float cameraSpeed = 5.0f;
    float mouseSensitivity = 0.1f;
    double prevMouseX = 0;
    double prevMouseY = 0;
    float yaw = -90.0f;
    float pitch = 0;
    bool firstMouse = true;

    glm::vec3 camPosition = glm::vec3(0.0f, 0.0f, 3.0f);
    glm::vec3 camFront = glm::vec3(0.0f, 0.0f, 0.0f);
    glm::vec3 camUp = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 direction;

    glm::mat4 view = glm::lookAt(camPosition, camFront, camUp);
    glm::mat4 projection = glm::perspective(
        glm::radians(45.0f),
        static_cast<float>(WINDOW_WIDTH) / static_cast<float>(WINDOW_HEIGHT),
        0.1f,
        100.0f);

    glm::mat4 model = glm::mat4(1.0f);
    model = glm::translate(model, glm::vec3(-1.0f, 0.0f, 0.0f));
    model = glm::rotate(model, glm::radians(30.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    glm::mat4 model2 = glm::mat4(1.0f);
    model2 = glm::translate(model2, glm::vec3(1.0f, 0.0f, 0.0f));
    model2 = glm::rotate(model2, glm::radians(-30.0f), glm::vec3(0.0f, 1.0f, 0.0f));

    glUseProgram(shaderProgram);
    GLint modelUniform = glGetUniformLocation(shaderProgram, "model");

    GLint viewUniform = glGetUniformLocation(shaderProgram, "view");
    glUniformMatrix4fv(viewUniform, 1, GL_FALSE, glm::value_ptr(view));
    GLint projectionUniform = glGetUniformLocation(shaderProgram, "projection");
    glUniformMatrix4fv(projectionUniform, 1, GL_FALSE, glm::value_ptr(projection));

    GLint colorUniform = glGetUniformLocation(shaderProgram, "color");
    glm::vec3 c = generateRandomColor();
    glUniform3fv(colorUniform, 1, glm::value_ptr(c));

    bool wireFrameToggle = false;
    float lastTime = glfwGetTime();
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    glClearColor(1.0f, 1.0f, 1.0f, 1.0f);
    while (!glfwWindowShouldClose(window))
    {
        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        // Logic
        // Mouse movement
        // Basically find offset, times offset by sensitivty, plus that by yaw and pitch then clamp yaw and pitch
        double mouseX = 0;
        double mouseY = 0;
        glfwGetCursorPos(window, &mouseX, &mouseY);
        if (firstMouse)
        {
            prevMouseX = mouseX;
            prevMouseY = mouseY;
            firstMouse = false;
        }
        float xMouseOffset = mouseX - prevMouseX;
        float yMouseOffset = prevMouseY - mouseY;
        xMouseOffset *= mouseSensitivity;
        yMouseOffset *= mouseSensitivity;
        yaw += xMouseOffset;
        pitch += yMouseOffset;
        if (pitch > 89.0f)
        {
            pitch = 89.0f;
        }
        if (pitch < -89.0f)
        {
            pitch = -89.0f;
        }
        direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        direction.y = sin(glm::radians(pitch));
        direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        camFront = glm::normalize(direction);
        view = glm::lookAt(camPosition, camPosition + camFront, camUp);
        glUniformMatrix4fv(viewUniform, 1, GL_FALSE, glm::value_ptr(view));

        prevMouseX = mouseX;
        prevMouseY = mouseY;

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
        {
            camPosition = glm::vec3(camPosition.x, camPosition.y, camPosition.z - cameraSpeed * deltaTime);
            view = glm::lookAt(camPosition, camPosition + camFront * cameraSpeed, camUp);
            glUniformMatrix4fv(viewUniform, 1, GL_FALSE, glm::value_ptr(view));
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
        {
            camPosition = glm::vec3(camPosition.x, camPosition.y, camPosition.z + cameraSpeed * deltaTime);
            view = glm::lookAt(camPosition, camPosition + camFront * cameraSpeed, camUp);
            glUniformMatrix4fv(viewUniform, 1, GL_FALSE, glm::value_ptr(view));
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
        {
            camPosition = glm::vec3(camPosition.x - cameraSpeed * deltaTime, camPosition.y, camPosition.z);
            view = glm::lookAt(camPosition, camPosition + camFront * cameraSpeed, camUp);
            glUniformMatrix4fv(viewUniform, 1, GL_FALSE, glm::value_ptr(view));
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
        {
            camPosition = glm::vec3(camPosition.x + cameraSpeed * deltaTime, camPosition.y, camPosition.z);
            view = glm::lookAt(camPosition, camPosition + camFront * cameraSpeed, camUp);
            glUniformMatrix4fv(viewUniform, 1, GL_FALSE, glm::value_ptr(view));
        }
        if (glfwGetKey(window, GLFW_KEY_Z) == GLFW_PRESS)
        {
            if (!wireFrameToggle)
            {
                glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
                wireFrameToggle = true;
            }
            else
            {
                glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
                wireFrameToggle = false;
            }
        }

        // Drawing
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glUseProgram(shaderProgram);
        glBindVertexArray(VAO);

        // Cube one
        glUniformMatrix4fv(modelUniform, 1, GL_FALSE, glm::value_ptr(model));
        model = glm::rotate(model, glm::radians(50.0f * deltaTime), glm::vec3(0.0f, 1.0f, 0.0f));
        glDrawArrays(GL_TRIANGLES, 0, 36);

        // Cube two
        glUniformMatrix4fv(modelUniform, 1, GL_FALSE, glm::value_ptr(model2));
        model2 = glm::rotate(model2, glm::radians(-50.0f * deltaTime), glm::vec3(0.0f, 1.0f, 0.0f));
        glDrawArrays(GL_TRIANGLES, 0, 36);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}