// FRAGMENT SHADER INFORMATION
#version 400 core

in vec2 texCoords;

uniform sampler2D tex;

out vec4 FragColour;

void main(){
	ivec2 size = textureSize(tex, 0);
	vec4 colour = texture(tex, texCoords);
	if(colour.a == 0) discard;
	//FragColour = vec4(size.x - 1.0, 1.0, 0.0, 1.0);
	FragColour = colour;
}