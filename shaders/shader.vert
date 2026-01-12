#version 330 compatibility

out vec3 fragNormal;

void main()
{
    // gl_Normal, gl_Vertex, gl_ModelViewProjectionMatrix 
    fragNormal = normalize(gl_NormalMatrix * gl_Normal);
    gl_Position = gl_ModelViewProjectionMatrix * gl_Vertex;
}
