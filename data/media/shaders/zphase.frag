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

#ifdef GL_ES
layout(location = 0)
#endif
out vec4 stdout;

void main(void) {
  //gl_FragData[0] = vec4(0, 0, 0, 0);
  stdout = vec4(0, 0, 0, 0);
}
