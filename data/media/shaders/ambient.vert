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

#pragma optimize(on)

// for the fullscreen quad
uniform mat4 orthoViewMatrix;
uniform mat4 orthoProjectionMatrix;

uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

// eye-space
in vec4 position;

void main(void) {
  gl_Position = orthoProjectionMatrix * orthoViewMatrix * position;
}
