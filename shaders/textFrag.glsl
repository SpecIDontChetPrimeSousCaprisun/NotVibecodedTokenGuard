#version 100
precision mediump float;

varying vec2 TexCoord;

uniform sampler2D tex;
uniform vec3 color;
uniform vec3 colorChange;
uniform vec2 resolution;
uniform float transparency;

void main() {
    float textAlpha = texture2D(tex, TexCoord).r;
    gl_FragColor = vec4(color + colorChange, textAlpha - transparency);
}
