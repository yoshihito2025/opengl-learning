#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "glad/glad.h"
#include <GLFW/glfw3.h>
#include <iostream>

int main()
{
  // 頂点
  float vertices[] = {
      // vec3(位置XYZ), vec3（色RGB）
      0.5f,
      0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      -0.5f,
      0.5f,
      0.0f,
      1.0f,
      0.0f,
      -0.5f,
      0.5f,
      0.5f,
      0.0f,
      0.0f,
      1.0f,

      -0.5f,
      -0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      -0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      -0.5f,
      0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,

      0.5f,
      0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      -0.5f,
      -0.5f,
      0.0f,
      1.0f,
      0.0f,
      -0.5f,
      0.5f,
      -0.5f,
      0.0f,
      0.0f,
      1.0f,

      -0.5f,
      -0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      -0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      -0.5f,
      0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,

      0.5f,
      0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      0.5f,
      -0.5f,
      0.0f,
      1.0f,
      0.0f,
      0.5f,
      -0.5f,
      0.5f,
      0.0f,
      0.0f,
      1.0f,

      0.5f,
      -0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      -0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,

      -0.5f,
      0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      -0.5f,
      0.5f,
      -0.5f,
      0.0f,
      1.0f,
      0.0f,
      -0.5f,
      -0.5f,
      0.5f,
      0.0f,
      0.0f,
      1.0f,

      -0.5f,
      -0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      -0.5f,
      0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      -0.5f,
      -0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,

      0.5f,
      0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      0.5f,
      -0.5f,
      0.0f,
      1.0f,
      0.0f,
      -0.5f,
      0.5f,
      0.5f,
      0.0f,
      0.0f,
      1.0f,

      -0.5f,
      0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      -0.5f,
      0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,

      0.5f,
      -0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      -0.5f,
      -0.5f,
      0.0f,
      1.0f,
      0.0f,
      -0.5f,
      -0.5f,
      0.5f,
      0.0f,
      0.0f,
      1.0f,

      -0.5f,
      -0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      0.5f,
      -0.5f,
      -0.5f,
      1.0f,
      0.0f,
      0.0f,
      -0.5f,
      -0.5f,
      0.5f,
      1.0f,
      0.0f,
      0.0f,
  };

  // 頂点シェーダー
  const char *vertexShaderSource =
      "#version 330 core\n"
      "layout (location = 0) in vec3 aPos;\n"
      "layout (location = 1) in vec3 aColor;\n"
      "out vec3 ourColor;\n"
      "uniform mat4 model;\n"
      "uniform mat4 view;\n"
      "uniform mat4 projection;\n"
      "void main() {\n"
      // 投影 * ビュー * モデル * 頂点
      "  gl_Position = projection * view * model * vec4(aPos, 1.0);\n"
      "  ourColor = aColor;\n"
      "}\0";

  // フラグメントシェーダー
  const char *fragmentShaderSource =
      "#version 330 core\n"
      "in vec3 ourColor;\n"
      "out vec4 FragColor;\n"
      "void main() {\n"
      "  FragColor = vec4(ourColor, 1.0);\n"
      "}\n\0";

  // 初期化
  if (!glfwInit())
    return -1;

  // ウィンドウの作成
  GLFWwindow *window = glfwCreateWindow(800, 600, "Hello OpenGL", nullptr, nullptr);
  if (!window)
  {
    glfwTerminate();
    return -1;
  }
  glfwMakeContextCurrent(window);

  if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
    return -1;

  // シェーダーのコンパイルとリンク
  unsigned int vertexShader = glCreateShader(GL_VERTEX_SHADER);
  glShaderSource(vertexShader, 1, &vertexShaderSource, nullptr);
  glCompileShader(vertexShader);

  unsigned int fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
  glShaderSource(fragmentShader, 1, &fragmentShaderSource, nullptr);
  glCompileShader(fragmentShader);

  unsigned int shaderProgram = glCreateProgram();
  glAttachShader(shaderProgram, vertexShader);
  glAttachShader(shaderProgram, fragmentShader);
  glLinkProgram(shaderProgram);

  // 使い終えたシェーダーを削除
  glDeleteShader(vertexShader);
  glDeleteShader(fragmentShader);

  // Zバッファの有効化
  glEnable(GL_DEPTH_TEST);

  // バッファの設定
  unsigned int VBO, VAO;
  glGenVertexArrays(1, &VAO);
  glGenBuffers(1, &VBO);

  glBindVertexArray(VAO);
  glBindBuffer(GL_ARRAY_BUFFER, VBO);
  glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

  // 位置属性（location = 0）
  glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)0);
  glEnableVertexAttribArray(0);

  // 色属性（location = 1）
  glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 6 * sizeof(float), (void *)(3 * sizeof(float)));
  glEnableVertexAttribArray(1);

  // メインループ
  while (!glfwWindowShouldClose(window))
  {
    glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(shaderProgram);
    glBindVertexArray(VAO);

    // 行列を宣言
    // 物体の位置や向き
    glm::mat4 model = glm::rotate(glm::mat4(1.0f), (float)glfwGetTime(), glm::vec3(0.5f, 1.0f, 0.0f));
    // カメラの位置や向き
    glm::mat4 view = glm::translate(glm::mat4(1.0f), glm::vec3(0.0f, 0.0f, -3.0f));
    // 透視投影
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);

    // 行列をシェーダーに転送
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "model"), 1, GL_FALSE, glm::value_ptr(model));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "view"), 1, GL_FALSE, glm::value_ptr(view));
    glUniformMatrix4fv(glGetUniformLocation(shaderProgram, "projection"), 1, GL_FALSE, glm::value_ptr(projection));

    glDrawArrays(GL_TRIANGLES, 0, 36);

    glfwSwapBuffers(window);
    glfwPollEvents();
  }

  glfwTerminate();
  return 0;
}