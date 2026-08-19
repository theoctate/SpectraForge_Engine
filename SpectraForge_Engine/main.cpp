#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>

// Include your OOP Shader Classes
#include "shaders/Glitch.h"
#include "shaders/PBR.h"

int main() {
  // 1. Initialize GLFW & Window
  if (!glfwInit())
    return -1;
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window =
      glfwCreateWindow(1280, 720, "SpectraForge Engine", nullptr, nullptr);
  if (!window) {
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1); // VSync

  // 2. Initialize GLEW
  glewExperimental = GL_TRUE;
  if (glewInit() != GLEW_OK)
    return -1;

  // 3. Setup Dear ImGui
  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init("#version 330");

  // --- SPECTRAFORGE LUXURY STYLE ---
  ImGuiStyle &style = ImGui::GetStyle();
  style.WindowRounding = 10.0f;
  style.FrameRounding = 6.0f;
  ImVec4 *colors = style.Colors;
  colors[ImGuiCol_WindowBg] = ImVec4(0.04f, 0.03f, 0.07f, 0.95f);
  colors[ImGuiCol_Header] = ImVec4(0.45f, 0.25f, 0.85f, 0.5f);

  // 4. Define 3D Geometry (A simple Triangle)
  float vertices[] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};
  unsigned int VBO, VAO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // 5. Instantiate OOP Shaders
  PBRShader pbrMaterial;
  GlitchShader glitchMaterial;

  pbrMaterial.CompileAndUse();
  glitchMaterial.CompileAndUse();

  // Set up our Polymorphic Pointer
  BaseShader *currentShader = &pbrMaterial;

  // 6. Main Render Loop
  while (!glfwWindowShouldClose(window)) {
    glfwPollEvents();

    // Start ImGui Frame
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    // Clear Screen to Midnight Black
    glClearColor(0.04f, 0.03f, 0.07f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    // --- SPECTRAFORGE UI ---
    ImGui::Begin("SpectraForge Architect");
    ImGui::Text("Active Core: %s", currentShader->GetName().c_str());
    ImGui::Separator();

    if (ImGui::Button("Load PBR Core"))
      currentShader = &pbrMaterial;
    ImGui::SameLine();
    if (ImGui::Button("Load Glitch Core"))
      currentShader = &glitchMaterial;

    ImGui::Spacing();

    // Dynamically show sliders based on the active class
    if (currentShader->GetName() == "Spectra PBR") {
      float r = pbrMaterial.GetRoughness();
      if (ImGui::SliderFloat("Roughness", &r, 0.0f, 1.0f))
        pbrMaterial.SetRoughness(r);
    } else {
      float i = glitchMaterial.GetIntensity();
      if (ImGui::SliderFloat("Glitch Sync", &i, 0.0f, 0.5f))
        glitchMaterial.SetIntensity(i);
    }
    ImGui::End();

    // --- POLYMORPHIC YAP CALL ---
    currentShader->Bind();
    currentShader->UpdateUniforms();

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    // Render UI yap over 3D graphics
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
  }

  // 
  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}