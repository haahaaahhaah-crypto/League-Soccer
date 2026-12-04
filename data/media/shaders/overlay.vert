#version 150

#ifdef GL_ES
// OpenGL ES 3.0 has no default float precision in fragment shaders. The
// renderer swaps the #version line above for "#version 300 es" on GLES
// builds, which is what activates this block.
precision highp float;
precision highp int;
precision highp sampler2D;
precision highp sampler2DShadow;
#endif

in vec4 vertex;

out vec2 TexCoords;

uniform mat4 model;
uniform mat4 projection;

void main()
{
   TexCoords = vertex.xy; // texture's x and y coordinates are the same as vertex coordinates
   gl_Position = projection * model * vertex;
}
