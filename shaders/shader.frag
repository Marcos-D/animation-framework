#version 330 compatibility

in vec3 fragNormal;
out vec4 fragColor;

uniform vec3 LightDir1, LightColor1, LightDir2, LightColor2;
uniform vec3 AmbientColor;
uniform vec3 DiffuseColor;

void main() {
    vec3 N = normalize(fragNormal);
    float diff1 = max(dot(N, LightDir1), 0.0);
    float diff2 = max(dot(N, LightDir2), 0.0);
    vec3 lighting = AmbientColor + diff1*LightColor1 + diff2*LightColor2;
    fragColor = vec4(lighting * DiffuseColor, 1.0);
}
