#include <iostream>

#include "GameObject.h"
#include "Camera.h"

int main() {
    if (!glfwInit()) {
        std::cout << "Failed to initialize GLFW" << std::endl;
        return -1;
    }

    int windowWidth = 1600;
    int windowHeight = 1200;
    float aspectRatio = (float)windowWidth / (float)windowHeight;

    float deltaTime = 0;
    float lastTime = 0;

    glm::mat4 projection = glm::ortho(
        -aspectRatio, aspectRatio,
        -1.0f, 1.0f,
        -1.0f, 1.0f
    );

    // Tell GLFW we want OpenGL 3.3
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(windowWidth, windowHeight, "Ember Engine", NULL, NULL);
    if (!window) {
        std::cout << "Failed to create window" << std::endl;
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);

    // Initialize GLAD
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to initialize GLAD" << std::endl;
        return -1;
    }

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Configure vertex attributes
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // Unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    // Creating the Player
    GameObject player;
    player.transform.position = glm::vec3(0.5f, 0.0f, 0.0f);
    player.transform.scale = glm::vec3(.25f, .5f, .25f);

    std::shared_ptr<Animation> rightIdle= std::make_shared<Animation>(6, 0.18, GLFW_TRUE, 0, 0, 1.0f, 0.16f, "../assets/Player_Idle_Right.png");
    std::shared_ptr<Animation> leftIdle = std::make_shared<Animation>(6, 0.18, GLFW_TRUE, 0, 0, 1.0f, 0.16f, "../assets/Player_Idle_Left.png");
    std::shared_ptr<Animation> upIdle = std::make_shared<Animation>(6, 0.18, GLFW_TRUE, 0, 0, 1.0f, 0.16f, "../assets/Player_Idle_Up.png");
    std::shared_ptr<Animation> downIdle = std::make_shared<Animation>(6, 0.18, GLFW_TRUE, 0, 0, 1.0f, 0.16f, "../assets/Player_Idle_Down.png");
    
    std::shared_ptr<AnimatioTransition> rightTransition = std::make_shared<AnimatioTransition>(rightIdle, "Right");
    std::shared_ptr<AnimatioTransition> leftTransition = std::make_shared<AnimatioTransition>(leftIdle, "Left");
    std::shared_ptr<AnimatioTransition> upTransition = std::make_shared<AnimatioTransition>(upIdle, "Up");
    std::shared_ptr<AnimatioTransition> downTransition = std::make_shared<AnimatioTransition>(downIdle, "Down");

    rightIdle->addTransition(leftTransition);
    rightIdle->addTransition(upTransition);
    rightIdle->addTransition(downTransition);

    leftIdle->addTransition(rightTransition);
    leftIdle->addTransition(upTransition);
    leftIdle->addTransition(downTransition);

    upIdle->addTransition(rightTransition);
    upIdle->addTransition(leftTransition);
    upIdle->addTransition(downTransition);

    downIdle->addTransition(rightTransition);
    downIdle->addTransition(leftTransition);
    downIdle->addTransition(upTransition);

    std::shared_ptr<Animator> animator = std::make_shared<Animator>(downIdle, player.renderer);
    player.animator = animator;

    // Create the Enemy
    GameObject enemy;
    enemy.transform.position = glm::vec3(-0.5f, 0.0f, 0.0f);
    enemy.transform.scale = glm::vec3(.25f, .25f, .25f);
    enemy.renderer->color = glm::vec4(1.0f, .0f, .0f, 1.0f);

    float speed = 3;

    Camera camera;

    glfwSetScrollCallback(window, camera.zoomInOut);

    // Main loop
    while (!glfwWindowShouldClose(window)) {
        // Clear screen
        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
            player.transform.position.y += speed * deltaTime;
            animator->setTriger("Up");
        }
        if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
            player.transform.position.y -= speed * deltaTime;
            animator->setTriger("Down");
        }
        if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
            player.transform.position.x -= speed * deltaTime;
            animator->setTriger("Left");
        }
        if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
            player.transform.position.x += speed * deltaTime;
            animator->setTriger("Right");
        }

        float currentTime = glfwGetTime();
        deltaTime = currentTime - lastTime;
        lastTime = currentTime;

        camera.followTarget(player.transform.position);

        glm::mat4 view = camera.getViewMatrix();
        glm::mat4 projectionMatrix = camera.getProjectionMatrix(aspectRatio);

        player.draw(projectionMatrix, view, deltaTime);
        enemy.draw(projectionMatrix, view, deltaTime);


        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}