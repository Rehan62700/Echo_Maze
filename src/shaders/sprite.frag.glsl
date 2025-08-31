#version 330 core
in vec2 vUV;
in vec4 vColor;
out vec4 FragColor;
uniform sampler2D uTex;
void main(){
    // if using texture: vec4 t = texture(uTex, vUV);
    // FragColor = t * vColor;
    FragColor = vColor;
}
