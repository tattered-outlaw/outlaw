// This header contains both declarations and the loader implementation.
// Define GLAD_GL_IMPLEMENTATION in exactly one source file.
#define GLAD_GL_IMPLEMENTATION
#include <glad/glad.h>

#include <SFML/Window.hpp>

#include <iostream>
#include <stdexcept>

static GLuint compileShader(GLenum type, const char* source);

int main()
{
    // SFML owns the window and OpenGL context; OpenGL does the rendering.
    sf::ContextSettings settings;
    settings.majorVersion = 3;
    settings.minorVersion = 3;
    settings.attributeFlags = sf::ContextSettings::Core;

    sf::Window window(sf::VideoMode({1200, 1000}), "OpenGL 3.3 - Hello Triangle",
                      sf::Style::Default, sf::State::Windowed, settings);
    window.setVerticalSyncEnabled(true);

    // Load OpenGL functions only after creating an active context.
    if (!gladLoadGL(sf::Context::getFunction) || !GLAD_GL_VERSION_3_3)
    {
        std::cerr << "OpenGL 3.3 is required.\n";
        return 1;
    }

    std::cout << "OpenGL: " << glGetString(GL_VERSION) << '\n';

    // The vertex shader places each vertex in clip space.
    const char* vertexSource = R"(
        #version 330 core
        layout (location = 0) in vec3 position;

        void main()
        {
            gl_Position = vec4(position, 1.0);
        }
    )";

    // The fragment shader gives every fragment the same orange colour.
    const char* fragmentSource = R"(
        #version 330 core
        out vec4 colour;

        void main()
        {
            colour = vec4(1.0, 0.5, 0.2, 1.0);
        }
    )";

    GLuint vertexShader = 0;
    GLuint fragmentShader = 0;
    GLuint program = 0;
    try
    {
        vertexShader = compileShader(GL_VERTEX_SHADER, vertexSource);
        fragmentShader = compileShader(GL_FRAGMENT_SHADER, fragmentSource);
        program = glCreateProgram();
        glAttachShader(program, vertexShader);
        glAttachShader(program, fragmentShader);
        glLinkProgram(program);

        GLint success = GL_FALSE;
        glGetProgramiv(program, GL_LINK_STATUS, &success);
        if (success == GL_FALSE)
        {
            char log[1024]{};
            glGetProgramInfoLog(program, sizeof(log), nullptr, log);
            throw std::runtime_error(log);
        }
    }
    catch (const std::exception& error)
    {
        std::cerr << "Shader error: " << error.what() << '\n';
        glDeleteShader(vertexShader);
        glDeleteShader(fragmentShader);
        glDeleteProgram(program);
        return 1;
    }
    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    const float vertices[] = {
        -0.5f, -0.5f, 0.0f, // bottom left
         0.5f, -0.5f, 0.0f, // bottom right
         0.0f,  0.5f, 0.0f  // top
    };

    GLuint vbo = 0;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    GLuint vao = 0;
    glGenVertexArrays(1, &vao);
    glBindVertexArray(vao);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), nullptr);
    glEnableVertexAttribArray(0);
    
    glBindVertexArray(0);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    const auto size = window.getSize();
    glViewport(0, 0, static_cast<GLsizei>(size.x), static_cast<GLsizei>(size.y));

    bool running = true;
    while (running)
    {
        while (const auto event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                running = false;
            if (const auto* resized = event->getIf<sf::Event::Resized>())
                 glViewport(0, 0, static_cast<GLsizei>(resized->size.x),
                            static_cast<GLsizei>(resized->size.y));
        }
        if (!running)
            break;

        glClearColor(0.1f, 0.15f, 0.2f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);
        glUseProgram(program);
        glBindVertexArray(vao);
        glDrawArrays(GL_TRIANGLES, 0, 3);
        window.display();
    }

    // Release GPU resources while the window's context is still alive.
    glDeleteBuffers(1, &vbo);
    glDeleteVertexArrays(1, &vao);
    glDeleteProgram(program);
}

static GLuint compileShader(GLenum type, const char* source)
{
    const GLuint shader = glCreateShader(type);
    glShaderSource(shader, 1, &source, nullptr);
    glCompileShader(shader);

    GLint success = GL_FALSE;
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
    if (success == GL_FALSE)
    {
        char log[1024]{};
        glGetShaderInfoLog(shader, sizeof(log), nullptr, log);
        glDeleteShader(shader);
        throw std::runtime_error(log);
    }
    return shader;
}
