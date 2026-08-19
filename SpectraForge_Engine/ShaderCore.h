#pragma once
#include <GL/glew.h>
#include <iostream>
#include <string>


class BaseShader {
protected:
  unsigned int programID;
  std::string shaderName;

  
  unsigned int CompileShader(unsigned int type, const std::string &source) {
    unsigned int id = glCreateShader(type);
    const char *src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    // Error checking
    int result;
    glGetShaderiv(id, GL_COMPILE_STATUS, &result);
    if (result == GL_FALSE) {
      char message[512];
      glGetShaderInfoLog(id, 512, nullptr, message);
      std::cout << "Shader Error: " << message << std::endl;
    }
    return id;
  }

public:
  BaseShader(const std::string &name) : shaderName(name), programID(0) {}
  virtual ~BaseShader() { glDeleteProgram(programID); }

  // These are the Polymorphic functions main.cpp is looking for!
  virtual void CompileAndUse() = 0;
  virtual void UpdateUniforms() = 0;

  void Bind() { glUseProgram(programID); }
  std::string GetName() { return shaderName; }
};