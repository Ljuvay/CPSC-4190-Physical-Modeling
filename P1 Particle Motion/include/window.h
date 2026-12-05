#ifndef WINDOW_H
#define WINDOW_H

#include <GLFW/glfw3.h>
#include "camera.h"

class Window {
public:
	Window(int w, int h, Camera* cam);
    ~Window();

    GLFWwindow* getWindow();
private:
    GLFWwindow* window;
    int SCR_WIDTH;
    int SCR_HEIGHT;
    Camera* camera;

    static void framebufferCallback(GLFWwindow* window, int w, int h);
    static void mouseCallback(GLFWwindow* window, double xpos, double ypos);
};

#endif