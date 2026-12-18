#version 330 core
out vec4 FragColor;
  
in vec2 TexCoords;

uniform sampler2D screenTexture;
uniform bool gliched;
uniform vec3 color;

void main()
{ 
    vec4 tex = texture(screenTexture, TexCoords);
    
    if (gliched) FragColor = vec4(color, tex.rgb == vec3(0.0) ? 0.0 : 0.15);
    else FragColor = tex; 
}
