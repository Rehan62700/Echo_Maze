#version 330 core
// Postprocess stub: implement chroma & scanlines later
in vec2 vUV;
out vec4 FragColor;
uniform sampler2D uScene;
void main(){
    vec4 c = texture(uScene, vUV);
    // subtle scanline
    float scan = sin(vUV.y * 800.0) * 0.002;
    FragColor = c + vec4(scan, scan, scan, 0.0);
}
