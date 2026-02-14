#include <iostream>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <nfd.h>

#include "shader.h"

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 900

float mouseYaw = 0.0f;
float mousePitch = 0.0f;
float cameraPosX = 0.0f;
float cameraPosY = 0.0f;
float cameraPosZ = 2.0f;
float moveSpeed = 2.0f;
double lastX = WINDOW_WIDTH / 2.0;
double lastY = WINDOW_HEIGHT / 2.0;
bool mousePressed = false;

static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods) {
	if (button == GLFW_MOUSE_BUTTON_LEFT) {
		mousePressed = (action == GLFW_PRESS);
	}
}
void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
	glViewport(0, 0, width, height);
}

void mouse_callback(GLFWwindow* window, double xpos, double ypos) {
	if (!mousePressed) {
		lastX = xpos;
		lastY = ypos;
		return;
	}

	float xoffset = (float)(xpos - lastX) * 0.005f;
	float yoffset = (float)(ypos - lastY) * 0.005f;
	lastX = xpos;
	lastY = ypos;

	mouseYaw += xoffset;
	mousePitch += yoffset;
	if (mousePitch > 1.5f) mousePitch = 1.5f;
	if (mousePitch < -1.5f) mousePitch = -1.5f;
}

void scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
	moveSpeed += (float)yoffset * 0.2f;
	if (moveSpeed < 0.1f) moveSpeed = 0.1f;
	if (moveSpeed > 10.0f) moveSpeed = 10.0f;
}

int main() {
	//NFD_Init();

	//nfdchar_t* outPath;
	//nfdfilteritem_t filters[1] = { {"Video Files", "mp4"} };
	//nfdresult_t result = NFD_OpenDialog(&outPath, filters, 1, NULL);
	//if (result == NFD_OKAY) {
	//	std::cout << outPath << std::endl;
	//	readFileToString(outPath);
	//	NFD_FreePath(outPath);
	//}
	//else {
	//	std::cout << "No file selected" << std::endl;
	//	std::exit(EXIT_SUCCESS);
	//}

	//NFD_Quit();

	if (!glfwInit()) {
		std::cerr << "Failed to initialize GLFW" << std::endl;
		std::exit(EXIT_FAILURE);
	}
	std::cout << "Initialized GLFW" << std::endl;

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	GLFWwindow* window = glfwCreateWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "test window", nullptr, nullptr);
	if (window == NULL) {
		std::cerr << "Failed to create a window" << std::endl;
		glfwTerminate();
		std::exit(EXIT_FAILURE);
	}

	GLFWmonitor* primary = glfwGetPrimaryMonitor();
	const GLFWvidmode* mode = glfwGetVideoMode(primary);
	int xpos = (mode->width - WINDOW_WIDTH) / 2;
	int ypos = (mode->height - WINDOW_HEIGHT) / 2;
	glfwSetWindowPos(window, xpos, ypos);

	glfwMakeContextCurrent(window);
	glfwSetCursorPosCallback(window, mouse_callback);
	glfwSetMouseButtonCallback(window, mouse_button_callback);
	glfwSetScrollCallback(window, scroll_callback);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	glfwSwapInterval(0);

	// load opengl function pointers
	if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
		std::cerr << "Failed to initialize GLAD" << std::endl;
		std::exit(EXIT_FAILURE);
	}

	std::cout << std::endl;
	std::cout << "OpenGL Version: " << glGetString(GL_VERSION) << std::endl;
	std::cout << "GLSL Version: " << glGetString(GL_SHADING_LANGUAGE_VERSION) << std::endl;

	std::cout << "Vendor: " << glGetString(GL_VENDOR) << std::endl;
	std::cout << "Renderer: " << glGetString(GL_RENDERER) << std::endl;
	std::cout << std::endl;

	GLuint shaderProgram = createShaderProgram(SHADER_DIR "screen.vert", SHADER_DIR "screen.frag");

	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	GLint timeLocation = glGetUniformLocation(shaderProgram, "iTime");
	GLint yawLocation = glGetUniformLocation(shaderProgram, "iYaw");
	GLint pitchLocation = glGetUniformLocation(shaderProgram, "iPitch");
	GLint cameraPosLocation = glGetUniformLocation(shaderProgram, "iCameraPos");

	float lastFrameTime = 0.0f;

	while (!glfwWindowShouldClose(window)) {
		float time = (float)glfwGetTime();
		float deltaTime = time - lastFrameTime;
		lastFrameTime = time;

		float cosYaw = cos(mouseYaw);
		float sinYaw = sin(mouseYaw);

		float forwardX = sinYaw;
		float forwardZ = -cosYaw;
		float rightX = cosYaw;
		float rightZ = sinYaw;

		// flycam controls
		if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS) {
			cameraPosX += forwardX * moveSpeed * deltaTime;
			cameraPosZ += forwardZ * moveSpeed * deltaTime;
		}
		if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS) {
			cameraPosX -= forwardX * moveSpeed * deltaTime;
			cameraPosZ -= forwardZ * moveSpeed * deltaTime;
		}
		if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS) {
			cameraPosX -= rightX * moveSpeed * deltaTime;
			cameraPosZ -= rightZ * moveSpeed * deltaTime;
		}
		if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS) {
			cameraPosX += rightX * moveSpeed * deltaTime;
			cameraPosZ += rightZ * moveSpeed * deltaTime;
		}
		if (glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS) {
			cameraPosY += moveSpeed * deltaTime;
		}
		if (glfwGetKey(window, GLFW_KEY_Q) == GLFW_PRESS) {
			cameraPosY -= moveSpeed * deltaTime;
		}

		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
		glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
		glUniform1f(timeLocation, time);
		glUniform1f(yawLocation, mouseYaw);
		glUniform1f(pitchLocation, mousePitch);
		glUniform3f(cameraPosLocation, cameraPosX, cameraPosY, cameraPosZ);
		glBindVertexArray(vao);
		glDrawArrays(GL_TRIANGLES, 0, 3);

		glfwSwapBuffers(window);
		glfwPollEvents();
	}

	glDeleteVertexArrays(1, &vao);
	glDeleteProgram(shaderProgram);

	glfwDestroyWindow(window);
	window = nullptr;

	glfwTerminate();
	return 0;
}