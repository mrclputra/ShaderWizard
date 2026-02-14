#include "shader.h"
#include <iostream>
#include <fstream>

// this is generic, we can use in any case
//	should probably move this to a utils file when things get more complicated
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
