#version 330 core
// Placeholder: you will expand with emissive mask + bloom extract
in vec4 vColor;
out vec4 FragColor;
void main(){
    FragColor = vColor; // later add emissive bright pass
}
