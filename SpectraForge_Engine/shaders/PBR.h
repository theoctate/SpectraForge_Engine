#pragma once
#include "../ShaderCore.h"

class PBRShader : public BaseShader {
private:
  float roughness;
  float metallic;

public:
  PBRShader() : BaseShader("Spectra PBR"), roughness(0.5f), metallic(0.0f) {}

  void CompileAndUse() override {
    std::string vertexSrc = "#version 330 core\n"
                            "layout (location = 0) in vec3 aPos;\n"
                            "void main() { gl_Position = vec4(aPos, 1.0); }";

    std::string fragmentSrc = "#version 330 core\n"
                              "out vec4 FragColor;\n"
                              "uniform float u_Roughness;\n"
                              "uniform float u_Metallic;\n"
                              "void main() {\n"
                              "   vec3 baseColor = vec3(0.0, 0.8, 0.9);\n"
                              "   FragColor = vec4(baseColor * (1.0 - "
                              "u_Roughness) + u_Metallic, 1.0);\n"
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

  // This is the specific function the error is asking for
  void UpdateUniforms() override {
    int rLoc = glGetUniformLocation(programID, "u_Roughness");
    int mLoc = glGetUniformLocation(programID, "u_Metallic");
    glUniform1f(rLoc, roughness);
    glUniform1f(mLoc, metallic);
  }

  void SetRoughness(float r) { roughness = r; }
  void SetMetallic(float m) { metallic = m; }
  float GetRoughness() const { return roughness; }
  float GetMetallic() const { return metallic; }
};