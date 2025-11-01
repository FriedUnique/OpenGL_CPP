#pragma once

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

class Camera {
private:
	float radius = 5.0f;
	float yaw = -90.0f;
	float pitch = 0.0f;
	float speed = 0.2f;


public:
	glm::vec3 cameraPos = glm::vec3(0.0f, 1.0f, 5.0f);
	glm::vec3 cameraFront = glm::vec3(0.0f, 0.0f, -1.0f);
	glm::vec3 cameraTarget = glm::vec3(0.0f, 0.0f, 0.0f);
	glm::vec3 cameraUp = glm::vec3(0.0f, 1.0f, 0.0f);

	void mouse_callback(GLFWwindow* window, double xpos, double ypos);
	void key_callback(GLFWwindow* window, int key, int scanCode, int action, int mode);

	// ---- Static trampoline (required by GLFW) ----
	static void glfw_mouse_callback(GLFWwindow* window, double xpos, double ypos);
	static void glfw_key_callback(GLFWwindow* window, int key, int scanCode, int action, int mode);
};