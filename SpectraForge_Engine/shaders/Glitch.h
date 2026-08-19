#pragma once
#include "../ShaderCore.h"
#include <GLFW/glfw3.h>
#include <cmath>

class GlitchShader : public BaseShader {
private:
  float intensity;

public:
  GlitchShader() : BaseShader("Neural Glitch"), intensity(0.15f) {}

  void CompileAndUse() override {
    std::string vertexSrc =
        "#version 330 core\n"
        "layout (location = 0) in vec3 aPos;\n"
        "uniform float u_Time;\n"
        "uniform float u_Intensity;\n"
        "void main() {\n"
        "   // Make the X position glitch back and forth\n"
        "   float shift = sin(u_Time * 30.0) * u_Intensity;\n"
        "   gl_Position = vec4(aPos.x + shift, aPos.y, aPos.z, 1.0);\n"
        "}";

    std::string fragmentSrc = "#version 330 core\n"
                              "out vec4 FragColor;\n"
                              "void main() {\n"
                              "   // Cyberpunk Neon Magenta\n"
                              "   FragColor = vec4(0.9, 0.05, 0.6, 1.0);\n"
                              "}";

    unsigned int vs = CompileShader(GL_VERTEX_SHADER, vertexSrc);
    unsigned int fs = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);
    programID = glCreateProgram();
    glAttachShader(programID, vs);
    glAttachShader(programID, fs);
    glLinkProgram(programID);

    glDeleteShader(vs);
    glDeleteShader(fs);
  }

  void UpdateUniforms() override {
    int timeLoc = glGetUniformLocation(programID, "u_Time");
    int intensityLoc = glGetUniformLocation(programID, "u_Intensity");

    // Push the current time and slider intensity to the GPU
    glUniform1f(timeLoc, (float)glfwGetTime());
    glUniform1f(intensityLoc, intensity);
  }

  void SetIntensity(float i) { intensity = i; }
  float GetIntensity() const { return intensity; }
};