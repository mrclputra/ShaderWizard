#version 460 core

in vec2 uv;
out vec4 FragColor;

// todo: pass more uniforms

void main() {
	FragColor = vec4(uv, 0.5, 1.0);
}