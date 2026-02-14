#include <iostream>
#include <fstream>
#include <string>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <nfd.h>

#define WINDOW_WIDTH 1600
#define WINDOW_HEIGHT 900

std::string readFileToString(const std::string& filepath) {
	std::ifstream file(filepath);
	std::string fileContent = "";
	std::string line;

	if (file.is_open()) {
		while (std::getline(file, line)) {
			fileContent += line + "\n";
		}
		file.close();
	}

	return fileContent;
}

GLuint compileShader(GLenum type, const std::string& source) {
	GLuint shader = glCreateShader(type);
	const char* src = source.c_str();
	glShaderSource(shader, 1, &src, NULL);
	glCompileShader(shader);

	GLint success;
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		char infoLog[512];
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
		std::cerr << "Shader compilation failed:\n" << infoLog << std::endl;
	}

	return shader;
}

GLuint createShaderProgram(const std::string& vertPath, const std::string& fragPath) {
	std::string vertSource = readFileToString(vertPath);
	std::string fragSource = readFileToString(fragPath);

	GLuint vertShader = compileShader(GL_VERTEX_SHADER, vertSource);
	GLuint fragShader = compileShader(GL_FRAGMENT_SHADER, fragSource);

	GLuint program = glCreateProgram();
	glAttachShader(program, vertShader);
	glAttachShader(program, fragShader);
	glLinkProgram(program);

	GLint success;
	glGetProgramiv(program, GL_LINK_STATUS, &success);
	if (!success) {
		char infoLog[512];
		glGetProgramInfoLog(program, 512, NULL, infoLog);
		std::cerr << "Program linking failed:\n" << infoLog << std::endl;
	}

	glDeleteShader(vertShader);
	glDeleteShader(fragShader);

	return program;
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
	glfwSetWindowUserPointer(window, nullptr);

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

	while (!glfwWindowShouldClose(window)) {
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
		glViewport(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT);
		glClearColor(0.05f, 0.05f, 0.05f, 1.0f);
		glClear(GL_COLOR_BUFFER_BIT);

		glUseProgram(shaderProgram);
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