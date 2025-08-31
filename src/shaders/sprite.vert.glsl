#version 330 core
layout(location=0) in vec2 aPos;
layout(location=1) in vec2 aUV;
layout(location=2) in vec4 aColor;
out vec2 vUV;
out vec4 vColor;
uniform vec2 uResolution;
void main(){
    vec2 ndc = (aPos / uResolution) * 2.0 - 1.0;
    gl_Position = vec4(ndc.xy * vec2(1,-1), 0.0, 1.0);
    vUV = aUV;
    vColor = aColor;
}
