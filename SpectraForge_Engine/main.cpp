#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_impl_opengl3.h>
#include <iostream>

#include "shaders/Glitch.h"
#include "shaders/PBR.h"

int main()
{
  if (!glfwInit())
    return -1;
  glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
  glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
  glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

  GLFWwindow *window =
      glfwCreateWindow(1280, 720, "SpectraForge Engine", nullptr, nullptr);
  if (!window)
  {
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);
  glfwSwapInterval(1);

  glewExperimental = GL_TRUE;
  if (glewInit() != GLEW_OK)
    return -1;

  IMGUI_CHECKVERSION();
  ImGui::CreateContext();
  ImGuiIO &io = ImGui::GetIO();
  (void)io;
  ImGui::StyleColorsDark();
  ImGui_ImplGlfw_InitForOpenGL(window, true);
  ImGui_ImplOpenGL3_Init("#version 330");

  ImGuiStyle &style = ImGui::GetStyle();
  style.WindowRounding = 10.0f;
  style.FrameRounding = 6.0f;
  ImVec4 *colors = style.Colors;
  colors[ImGuiCol_WindowBg] = ImVec4(0.04f, 0.03f, 0.07f, 0.95f);
  colors[ImGuiCol_Header] = ImVec4(0.45f, 0.25f, 0.85f, 0.5f);

  float vertices[] = {-0.5f, -0.5f, 0.0f, 0.5f, -0.5f, 0.0f, 0.0f, 0.5f, 0.0f};
  unsigned int VBO, VAO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);
  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  PBRShader pbrMaterial;
  GlitchShader glitchMaterial;

  pbrMaterial.CompileAndUse();
  glitchMaterial.CompileAndUse();

  BaseShader *currentShader = &pbrMaterial;
  while (!glfwWindowShouldClose(window))
  {
    glfwPollEvents();
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    glClearColor(0.04f, 0.03f, 0.07f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);

    ImGui::Begin("SpectraForge Architect");
    ImGui::Text("Active Core: %s", currentShader->GetName().c_str());
    ImGui::Separator();

    if (ImGui::Button("Load PBR Core"))
      currentShader = &pbrMaterial;
    ImGui::SameLine();
    if (ImGui::Button("Load Glitch Core"))
      currentShader = &glitchMaterial;

    ImGui::Spacing();
    if (currentShader->GetName() == "Spectra PBR")
    {
      float r = pbrMaterial.GetRoughness();
      if (ImGui::SliderFloat("Roughness", &r, 0.0f, 1.0f))
        pbrMaterial.SetRoughness(r);
    }
    else
    {
      float i = glitchMaterial.GetIntensity();
      if (ImGui::SliderFloat("Glitch Sync", &i, 0.0f, 0.5f))
        glitchMaterial.SetIntensity(i);
    }
    ImGui::End();

    currentShader->Bind();
    currentShader->UpdateUniforms();

    glBindVertexArray(VAO);
    glDrawArrays(GL_TRIANGLES, 0, 3);

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

    glfwSwapBuffers(window);
  }

  ImGui_ImplOpenGL3_Shutdown();
  ImGui_ImplGlfw_Shutdown();
  ImGui::DestroyContext();
  glfwDestroyWindow(window);
  glfwTerminate();

  return 0;
}

// USED AI(Gemini, Claude) UNDERSTAND THE HEADER FILES AND LEARN HOW TO IMPLEMENT THEM.