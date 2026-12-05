#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>

#include "window.h"

#include <iostream>

Window::Window(int w, int h, Camera* cam) 
	: SCR_WIDTH(w), SCR_HEIGHT(h), camera(cam), window(nullptr) {

	// Initialize GLFW
	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW\n";
		return;
	}

	// Create OpenGL context (3.3 Core)
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	// Create GLFW Window
	window = glfwCreateWindow(SCR_WIDTH, SCR_HEIGHT, "CPSC 4190 - Project 1", nullptr, nullptr);
	if (!window) {
		std::cerr << "Failed to create GLFW window\n";
		glfwTerminate();
		return;
	}

	glfwMakeContextCurrent(window);

	// Load GLAD
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD\n";
		return;
	}

	glViewport(0, 0, SCR_WIDTH, SCR_HEIGHT);
	glfwSetWindowUserPointer(window, this);
	glfwSetFramebufferSizeCallback(window, framebufferCallback);
	glfwSetCursorPosCallback(window, mouseCallback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glEnable(GL_DEPTH_TEST);
}

Window::~Window() {
	if (window) {
		glfwSetWindowUserPointer(window, nullptr);
		glfwDestroyWindow(window);
		window = nullptr;
	}
	glfwTerminate();
}

GLFWwindow* Window::getWindow() {
	return window;
}

void Window::mouseCallback(GLFWwindow* window, double xpos, double ypos)
{
	if (!window) return;

	Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
	if (!win || !win->camera) { return; }

	static float lastX;
	static float lastY;
	static bool firstMouse = true;

	if (firstMouse) {
		lastX = win->SCR_WIDTH / 2.0f;
		lastY = win->SCR_HEIGHT / 2.0f;
		firstMouse = false;
	}

	float xoffset = (float)xpos - lastX;
	float yoffset = lastY - (float)ypos; // reversed

	lastX = (float)xpos;
	lastY = (float)ypos;

	win->camera->ProcessMouseMovement(xoffset, yoffset);
}

void Window::framebufferCallback(GLFWwindow* window, int width, int height)
{
	if (!window) return;

	Window* win = static_cast<Window*>(glfwGetWindowUserPointer(window));
	if (!win) { return; }

	win->SCR_WIDTH = (float)width;
	win->SCR_HEIGHT = (float)height;
	glViewport(0, 0, width, height);
}