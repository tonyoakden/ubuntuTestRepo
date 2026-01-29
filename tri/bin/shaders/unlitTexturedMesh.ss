#version 330 core

uniform mat4 modelViewProjection; // Declares a 4x4 matrix uniform
layout (location = 0) in vec3 aPos; // the position variable has attribute position 0
layout (location = 1) in vec2 aTexCoord; // the texture variable has attribute position 1
out vec2 TexCoord; // specify a color output to the fragment shader

void main()
{
    gl_Position = vec4(aPos, 1.0) * modelViewProjection; // see how we directly give a vec3 to vec4's constructor
    TexCoord = aTexCoord; 
}


<FRAGMENT>

#version 330 core
uniform sampler2D albedo;
uniform sampler2D normalMap;
out vec4 FragColor;
in vec2 TexCoord; // the input variable from the vertex shader (same name and same type)  

void main()
{
    FragColor = texture(albedo, TexCoord) *0.5 + texture(normalMap, TexCoord) *0.5;
} 
