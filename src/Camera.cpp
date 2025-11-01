#include "Camera.h"
#include "iostream"

void Camera::mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	static float lastX = 400, lastY = 300;
	static bool firstMouse = true;
	if (firstMouse) { lastX = xpos; lastY = ypos; firstMouse = false; }

	float xoffset = xpos - lastX;
	float yoffset = lastY - ypos;
	lastX = xpos; lastY = ypos;

	float sensitivity = 0.8f;
	yaw += glm::radians(xoffset * sensitivity);
	pitch += glm::radians(yoffset * sensitivity);

	//if (pitch > glm::radians(89.0f)) pitch = glm::radians(89.0f);
	//if (pitch < glm::radians(-89.0f)) pitch = glm::radians(-89.0f);


	glm::vec3 front;
	front.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
	front.y = sin(glm::radians(pitch));
	front.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
	cameraFront = glm::normalize(front);
}

void Camera::key_callback(GLFWwindow* window, int key, int scanCode, int action, int mode)
{
	switch (key){
	
		case GLFW_KEY_W:
			cameraPos += speed * cameraFront;
			break;
		case GLFW_KEY_A:
			cameraPos -= speed * glm::normalize(glm::cross(cameraFront, cameraUp));
			break;
		case GLFW_KEY_S:
			cameraPos -= speed * cameraFront;
			break;
		case GLFW_KEY_D:
			cameraPos += speed * glm::normalize(glm::cross(cameraFront, cameraUp));
			break;

	default:
		break;
	}

	//std::cout << "Key pressed [" << key << "]" << std::endl;
	if (key == GLFW_KEY_ESCAPE && action == GLFW_PRESS) {
		std::cout << "Escape pressed. Window should close." << std::endl;
		glfwSetWindowShouldClose(window, GL_TRUE);
	}
}



void Camera::glfw_mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	// Retrieve the Camera* we stored in the window
	void* ptr = glfwGetWindowUserPointer(window);
	Camera* cam = static_cast<Camera*>(ptr);
	if (cam) cam->mouse_callback(window, xpos, ypos);
}

void Camera::glfw_key_callback(GLFWwindow* window, int key, int scanCode, int action, int mode)
{
	void* ptr = glfwGetWindowUserPointer(window);
	Camera* cam = static_cast<Camera*>(ptr);
	if (cam) cam->key_callback(window, key, scanCode, action, mode);
}
