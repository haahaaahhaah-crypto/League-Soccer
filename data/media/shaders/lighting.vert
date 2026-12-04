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

uniform mat4 modelMatrix;
uniform mat4 viewMatrix;
uniform mat4 projectionMatrix;

// eye-space
in vec4 position;

out mat4 modelViewMatrix;
out vec4 modelViewPosition;

void main(void) {
  modelViewMatrix = viewMatrix * modelMatrix;
  modelViewPosition = modelViewMatrix * position;
  gl_Position = projectionMatrix * modelViewPosition;
}
