#include <SpriteRenderer.h>

#include <gtc/type_ptr.hpp>
#include "stb_image.h"


SpriteRender::SpriteRender(){
    scale = glm::vec3(1, 1, 1);
    color = glm::vec4(1.0f, 1.0f, 1.0f, 1.0f);

    // Create and compile vertex shader
    unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
    glShaderSource(vertexShader, 1, &vertexShaderSource, NULL);
    glCompileShader(vertexShader);

    // Create and compile fragment shader
    unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
    glShaderSource(fragmentShader, 1, &fragmentShaderSource, NULL);
    glCompileShader(fragmentShader);

    // Link shaders into a program
    shaderProgram = glCreateProgram();
    glAttachShader(shaderProgram, vertexShader);
    glAttachShader(shaderProgram, fragmentShader);
    glLinkProgram(shaderProgram);

    // Clean up shaders (no longer needed after linking)
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    // Create Vertex Array Object and Vertex Buffer Object
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);

    // Bind VAO first
    glBindVertexArray(VAO);

    // Bind and set vertex buffer
    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 5 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(1);

    glBindBuffer(GL_ARRAY_BUFFER, 0);
    glBindVertexArray(0);

    hasTexture = false;
    textureID = 0;

    colorLoc = glGetUniformLocation(shaderProgram, "color");
    transformLoc = glGetUniformLocation(shaderProgram, "transform");
    projectionLoc = glGetUniformLocation(shaderProgram, "projection");
    viewLoc = glGetUniformLocation(shaderProgram, "view");
    useTextureLoc = glGetUniformLocation(shaderProgram, "useTexture");
}

SpriteRender::~SpriteRender() {
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteProgram(shaderProgram);
}

void SpriteRender::loadTexture(std::string path) {
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);

    // Set texture parameters
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // Load image
    int width, height, nrChannels;
    stbi_set_flip_vertically_on_load(true);  // Flip Y axis
    unsigned char* data = stbi_load(path.c_str(), &width, &height, &nrChannels, 0);

    if (data) {
        GLenum format = (nrChannels == 4) ? GL_RGBA : GL_RGB;
        glTexImage2D(GL_TEXTURE_2D, 0, format, width, height, 0, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        hasTexture = true;
    }
    else {
        hasTexture = false;
    }

    stbi_image_free(data);
}

void SpriteRender::draw(glm::mat4 worldTransform, glm::mat4 projection, glm::mat4 view) {
    glUseProgram(shaderProgram);

    // Combine transforms
    glm::mat4 spriteLocal = glm::scale(glm::mat4(1.0f), scale);
    glm::mat4 finalTransform = worldTransform * spriteLocal;

    // Send uniforms
    glUniformMatrix4fv(projectionLoc, 1, GL_FALSE, glm::value_ptr(projection));

    glUniformMatrix4fv(viewLoc, 1, GL_FALSE, glm::value_ptr(view));

    glUniformMatrix4fv(transformLoc, 1, GL_FALSE, glm::value_ptr(finalTransform));
    glUniform4f(colorLoc, color.r, color.g, color.b, color.a);
    glUniform1i(useTextureLoc, hasTexture ? 1 : 0);

    if (hasTexture) {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);
    }

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 6);
}

void SpriteRender::setTextureRect(float x, float y, float width, float height) {
    float u_min = x;
    float u_max = x + width;
    float v_min = y;
    float v_max = y + height;

    vertices[3] = u_min; vertices[4] = v_max;
    vertices[8] = u_max; vertices[9] = v_max;
    vertices[13] = u_max; vertices[14] = v_min;

    vertices[18] = u_max; vertices[19] = v_min;
    vertices[23] = u_min; vertices[24] = v_min;
    vertices[28] = u_min; vertices[29] = v_max;

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
}

void SpriteRender::changeColor(float red, float green, float blue, float alpha) {
    color = glm::vec4(red, green, blue, alpha);
}

void SpriteRender::changeColor(glm::vec4 newColor) {
    color = newColor;
}
