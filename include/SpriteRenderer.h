#pragma once

#include <glm.hpp>
#include <glad/glad.h>

#include <string>

class SpriteRender {
public:
    glm::vec3 scale;

    glm::vec4 color;

    unsigned int VAO;
    unsigned int VBO;
    unsigned int shaderProgram;
    int transformLoc;
    int projectionLoc;
    int viewLoc;
    int colorLoc;

    unsigned int textureID;
    bool hasTexture;
    int useTextureLoc;

    /// <summary>
    /// Initializes a SpriteRender object by setting default scale and color, 
    /// compiling and linking shaders, creating and configuring vertex array and buffer objects, 
    /// and retrieving uniform locations for rendering sprites.
    /// </summary>
    SpriteRender();

    /// <summary>
    /// Destroys the SpriteRender object and releases associated OpenGL resources.
    /// </summary>
    ~SpriteRender();

    /// <summary>
    /// Load an image as a texture
    /// </summary>
    /// <param name="path">Path to the image</param>
    void loadTexture(std::string path);

    /// <summary>
    /// Renders a sprite using the specified world and projection transforms.
    /// </summary>
    /// <param name="worldTransform">The transformation matrix representing the sprite's position and orientation in world space.</param>
    /// <param name="projection">The projection matrix used to transform vertices from world space to screen space.</param>
    void draw(glm::mat4 worldTransform, glm::mat4 projection, glm::mat4 view);

    /// <summary>
    /// Sets the texture coordinates for a rectangular region and updates the vertex buffer object (VBO) with the new data.
    /// </summary>
    /// <param name="x">The x-coordinate of the top-left corner of the texture rectangle.</param>
    /// <param name="y">The y-coordinate of the top-left corner of the texture rectangle.</param>
    /// <param name="width">The width of the texture rectangle.</param>
    /// <param name="height">The height of the texture rectangle.</param>
    void setTextureRect(float x, float y, float width, float height);

    /// <summary>
    /// Sets the color using red, green, blue, and alpha components.
    /// </summary>
    /// <param name="red">The red component of the color (0.0 to 1.0).</param>
    /// <param name="green">The green component of the color (0.0 to 1.0).</param>
    /// <param name="blue">The blue component of the color (0.0 to 1.0).</param>
    /// <param name="alpha">The alpha (opacity) component of the color (0.0 to 1.0). Defaults to 1.0 (fully opaque).</param>
    void changeColor(float red, float green, float blue, float alpha = 1.0f);

    /// <summary>
    /// Sets the current color to the specified value.
    /// </summary>
    /// <param name="newColor">The new color value to assign, represented as a glm::vec4.</param>
    void changeColor(glm::vec4 newColor);

private: 
    float vertices[30] = {
       -0.5f, 0.5f, 0.0f, 0.0f, 1.0f,
        0.5f, 0.5f, 0.0f, 1.0f, 1.0f,
        0.5f,-0.5f, 0.0f, 1.0f, 0.0f,

        0.5f,-0.5f, 0.0f, 1.0f, 0.0f,
       -0.5f,-0.5f, 0.0f, 0.0f,  0.0f,
       -0.5f, 0.5f, 0.0f, 0.0f,  1.0f
    };

    // Vertex shader source code
    const char* vertexShaderSource = R"(
        #version 460 core
        layout (location = 0) in vec3 aPos;
        layout (location = 1) in vec2 aTexCoord;

        out vec2 TexCoord;

        uniform mat4 transform;
        uniform mat4 view;
        uniform mat4 projection;

        void main() {
            gl_Position = projection * view * transform * vec4(aPos, 1.0);
            TexCoord = aTexCoord;
        }
    )";

    // Fragment shader source code
    const char* fragmentShaderSource = R"(
        #version 460 core
        out vec4 FragColor;
    
        in vec2 TexCoord;  // Received from vertex shader
    
        uniform vec4 color;
        uniform sampler2D texture1;  // The texture
        uniform bool useTexture;     // Whether to use texture or solid color

        void main() {
            if (useTexture) {
                FragColor = texture(texture1, TexCoord) * color;  // Texture × color tint
            } else {
                FragColor = color;  // Just solid color
            }
        }
    )";
};