#include <iostream>
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include "Shader.h"
#include "Camera.h"

#include "Utilities/Buffers/bufferLayout.h"
#include "Utilities/Buffers/buffer.h"

#include "Utilities/Texture/textureManager.h"
#include "Utilities/Texture/textureObject.h"

#include "Utilities/Mesh/Cube.h"
#include "Utilities/Mesh/TerrainMesh.h"

#include "Utilities/helper.h"

#include "stb_image.h"

const unsigned int WIDTH = 800;
const unsigned int HEIGHT = 600;


void onKeyPressed(GLFWwindow* window, int key, int scanCode, int action, int mode) {
    std::cout << "Key pressed [" << key << "]" << std::endl;
    if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
        std::cout << "Escape pressed. Window should close." << std::endl;
        glfwSetWindowShouldClose(window, GL_TRUE);
    }
}




int main() {
    std::cout << "Initializing GLFW" << std::endl;
    if (!glfwInit()) {
        std::cerr << "Could not initialize GLFW" << std::endl;
        return -1;
    }


    // GLFW window settings
    glfwSwapInterval(1);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
    glfwWindowHint(GLFW_RESIZABLE, GL_FALSE);
  

    // Creating the window
    GLFWwindow* window = glfwCreateWindow(WIDTH, HEIGHT, "Untitled", nullptr, nullptr);
    if (window == nullptr) {
        std::cerr << "Could not create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSetWindowTitle(window, "Gradinaru");

    glfwSetKeyCallback(window, onKeyPressed);

    Camera camera;
    glfwSetWindowUserPointer(window, &camera);
    glfwSetKeyCallback(window, Camera::glfw_key_callback);
    glfwSetCursorPosCallback(window, Camera::glfw_mouse_callback);
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);


    // GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cerr << "Could not initialize GLAD" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }

    std::cout << "Graphics context:" << std::endl;
    std::cout << "-- Vendor: " << glGetString(GL_VENDOR) << std::endl;
    std::cout << "-- Renderer: " << glGetString(GL_RENDERER) << std::endl;
    std::cout << "-- Version: " << glGetString(GL_VERSION) << std::endl;
    
    GLint maxTextureUnits;
    glGetIntegerv(GL_MAX_COMBINED_TEXTURE_IMAGE_UNITS, &maxTextureUnits);
    std::cout << "-- MAX TEXTURE UNITS: " << maxTextureUnits << std::endl;


    Shader shader("./Resources/Shaders/vertex.shade", "./Resources/Shaders/fragment.shade");
    shader.Bind();
    glm::mat4 projection = glm::perspective(glm::radians(45.0f),
        (float)WIDTH / HEIGHT, 0.01f, 100.0f);

    GLint _viewLoc = glGetUniformLocation(shader.GetProgram(), "view");
    GLint _projLoc = glGetUniformLocation(shader.GetProgram(), "projection");


    if (isGLError()) {
        std::cerr << "Failed to compile or link shaders" << std::endl;
        glfwDestroyWindow(window);
        glfwTerminate();
        return -1;
    }


    //// texture loading
    TextureManager textureManager;
    TextureObject ziltenerTexture = textureManager.Load("./Resources/ziltener.png", 1.0f, shader.GetProgram());
    

    //Cube cube(std::vector<float>(VERTICES, VERTICES + sizeof VERTICES / sizeof VERTICES[0]), std::vector<unsigned int>(INDICES, INDICES + sizeof INDICES / sizeof INDICES[0]), layout, wall);
    //Cube cube(ziltenerTexture, shader.GetProgram());
    //cube.Translate(glm::vec3(0.0f, 0.0f, -3.0f));

    // pass the address????
    TerrainMesh terrain(ziltenerTexture, shader.GetProgram());
    



    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glEnable(GL_DEPTH_TEST);

    float prevTime = 0.0f;

    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();

        float deltaTime = (float)glfwGetTime() - prevTime;
        prevTime = (float)glfwGetTime();
        //std::cout << deltaTime << std::endl;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        shader.Bind(); // Ensure shader is bound
        glm::mat4 view = glm::lookAt(camera.cameraPos, camera.cameraPos + camera.cameraFront, camera.cameraUp);

        glUniformMatrix4fv(_viewLoc, 1, GL_FALSE, glm::value_ptr(view));
        glUniformMatrix4fv(_projLoc, 1, GL_FALSE, glm::value_ptr(projection));



        //terrain.Rotate(deltaTime * 25.0f, glm::vec3(1.0f, 0.0f, 0.0f));
        terrain.Draw(shader.GetProgram());

        //if (isGLError()) {
        //    std::cerr << "Rendering error" << std::endl;
        //    break;
        //}

        glfwSwapBuffers(window);
    }

    // Cleanup
    ziltenerTexture.Delete();
    shader.Unbind();

    std::cout << "Destroying window" << std::endl;
    glfwDestroyWindow(window);
    std::cout << "Terminating GLFW" << std::endl;
    glfwTerminate();
    return 0;
}