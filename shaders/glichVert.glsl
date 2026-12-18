#version 330 core
layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTexCoords;

out vec2 TexCoords;

uniform vec2 displacement;

void main()
{
    gl_Position = vec4(aPos.x * 2 - 1.0, aPos.y * 2 - 1.0, 0.0, 1.0) + vec4(displacement, 0.0, 0.0); 
    TexCoords = aTexCoords;
}  
