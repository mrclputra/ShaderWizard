#version 460 core

out vec2 uv; // to frag

void main() {
	float x = float((gl_VertexID & 1) << 2);  // 0,4,0 -> -1,3,-1
	float y = float((gl_VertexID & 2) << 1);  // 0,0,4 -> -1,-1,3
	uv = vec2(x * 0.5, y * 0.5);

	gl_Position = vec4(
		x - 1.0, 
		y - 1.0, 
		0.0, 
		1.0
	);
}
