#version 460 core

in vec2 uv;
out vec4 FragColor;

uniform float iTime;
uniform float iYaw;
uniform float iPitch;
uniform vec3 iCameraPos;

mat2 rotate2D(float r) {
	return mat2(cos(r), sin(r), -sin(r), cos(r));
}

float map(vec3 p) {
	// function from Graphics Programming discord server
	vec3 q = p;
	float d, t = iTime * 0.5;
	q.xy = fract(q.xy) - 0.5;
	for(int j = 0; j++ < 9; q += q)
		q.xy = abs(q.xy * rotate2D(q.z + t)) - 0.15;
	d = (length(q.xy) - 0.2) / 1e3;
	return d;
}

float raymarch(vec3 ro, vec3 rd) {
	float t = 0.0;
	for(int i = 0; i < 100; i++) {
		vec3 p = ro + rd * t;
		float d = map(p);
		if(d < 0.001) break;
		t += d;
		if(t > 10.0) break;
	}
	return t;
}

vec3 calcNormal(vec3 p) {
	vec2 e = vec2(0.001, 0.0);
	return normalize(vec3(
		map(p + e.xyy) - map(p - e.xyy),
		map(p + e.yxy) - map(p - e.yxy),
		map(p + e.yyx) - map(p - e.yyx)
	));
}

mat3 rotateY(float angle) {
	float c = cos(angle);
	float s = sin(angle);
	return mat3(
		c, 0.0, s,
		0.0, 1.0, 0.0,
		-s, 0.0, c
	);
}

mat3 rotateX(float angle) {
	float c = cos(angle);
	float s = sin(angle);
	return mat3(
		1.0, 0.0, 0.0,
		0.0, c, -s,
		0.0, s, c
	);
}

void main() {
	vec2 fragCoord = (uv * 2.0 - 1.0);
	fragCoord.x *= 16.0/9.0;

	vec3 ro = iCameraPos;
	vec3 rd = normalize(vec3(fragCoord, -1.0));
	rd = rotateY(iYaw) * rotateX(iPitch) * rd;

	float t = raymarch(ro, rd);

	vec3 col = vec3(0.1, 0.1, 0.2);

	if(t < 10.0) {
		vec3 p = ro + rd * t;
		vec3 n = calcNormal(p);
		vec3 lightDir = normalize(vec3(1.0, 1.0, 1.0));
		float diff = max(dot(n, lightDir), 0.0);
		col = vec3(0.8, 0.7, 0.6) * (diff * 0.7 + 0.3);
	}

	FragColor = vec4(col, 1.0);
}