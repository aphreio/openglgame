#include <cstdio>
#include <cmath>
#include <cstddef>
#include <cstdlib>
#include <iostream>
#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include "../HeaderFiles/shaderClass.h"
#include "../HeaderFiles/VAO.h"
#include "../HeaderFiles/VBO.h"
#include "../HeaderFiles/EBO.h"


void error_callback(int error, const char* description) {
    fprintf(stderr, "Error: %s\n", description);
}

// Vertices coordinates
GLfloat vertices[] =
{
    -0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // Lower left corner
     0.5f, -0.5f * float(sqrt(3)) / 3, 0.0f, // Lower right corner
     0.0f,  0.5f * float(sqrt(3)) * 2 / 3, 0.0f,  // Upper corner
    -0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f, // Inner left
     0.5f / 2, 0.5f * float(sqrt(3)) / 6, 0.0f, // Inner right
     0.0f, -0.5f * float(sqrt(3)) / 3, 0.0f // Inner down
};

GLuint indices[] =
	{
		0, 3, 5, // Lower left triangle
		3, 2, 4, // Upper triangle
		5, 4, 1 // Lower right triangle
	};

int main() {

    glfwSetErrorCallback(error_callback);

    // Initialize GLFW
    if (!glfwInit()) {
        exit(EXIT_FAILURE);
    }

    // Tell what version of OpenGl we are using
    // Using 4.6
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    // Tell GLFW we are using CORE PROFILE
    // So that means we only have mondern functions
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    // Create GLFWwindow object of 800 by 800 pixels
    GLFWwindow* window = glfwCreateWindow(800, 800, "OpenGL Voxel Game", NULL, NULL);
    // Error check if window fails to be created
    if (window == NULL) {
        std::cout << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return -1;
    }
    // Intoduce the window into the current context
    glfwMakeContextCurrent(window);

    // Load GLAD so it configures OpenGl
    gladLoadGL(glfwGetProcAddress);

    // Specify the viewport of OpenGL in the window
    // In the case the viewport goes from x=0, y=0, to x=800, y=800
    glViewport(0, 0, 800, 800);

    Shader shaderProgram(SHADER_DIR "default.vert", SHADER_DIR "default.frag");

    VAO VAO1;
    VAO1.Bind();

    VBO VBO1(vertices, sizeof(vertices));
    EBO EBO1(indices, sizeof(indices));

    VAO1.LinkVBO(VBO1, 0);
    VAO1.Unbind();
    VBO1.Unbind();
    EBO1.Unbind();

    // Set the background color
    glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
    // Clearn the back buffer and assign the new color to it
    glClear(GL_COLOR_BUFFER_BIT);
    // Swap the back buffer with the font buffer
    glfwSwapBuffers(window);

    // The main window loop
    while (!glfwWindowShouldClose(window)) {
        glClearColor(0.07f, 0.13f, 0.17f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        // Bind the VAO so OpenGL knows to use it
        shaderProgram.Activate();
        // Bind the VAO so OpenGL knows to use it
        VAO1.Bind();
        // Draw the triagle using GL_TRIANGLES
        glDrawElements(GL_TRIANGLES, 9, GL_UNSIGNED_INT, 0);
        // Swap the back buffer with the font buffer
        glfwSwapBuffers(window);

        // Take care of all GLFW events
        glfwPollEvents();
    }

    VAO1.Delete();
    VBO1.Delete();
    EBO1.Delete();
    shaderProgram.Delete();

    // Shut everything down
    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
