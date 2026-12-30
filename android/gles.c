/* OpenGL ES renderer: the game hands over already-projected screen-space triangles. */
#include <GLES2/gl2.h>
#include <math.h>
#include <stdio.h>
#include "gpu.h"

static GLuint program, white;
static GLint u_fog, u_range, u_xscale;
static float sky[3];
static int vp_x, vp_y, vp_w, vp_h;

static const char *vs =
    "uniform float u_xscale;\n"
    "attribute vec4 a_pos; attribute vec4 a_color; attribute vec2 a_uv;\n"
    "varying vec4 v_color; varying vec2 v_uv; varying highp float v_z;\n"
    "void main() {\n"
    "  float rhw = max(a_pos.w, 0.000001);\n"
    "  vec3 ndc = vec3((a_pos.x / 320.0 - 1.0) * u_xscale, 1.0 - a_pos.y / 240.0, 2.0 * a_pos.z - 1.0);\n" /* the game's depth, 1 - zNear * rhw: straight across a triangle on screen */
    "  gl_Position = vec4(ndc, 1.0) / rhw;\n" /* w = 1/rhw keeps textures perspective-correct */
    "  v_color = a_color.bgra; v_uv = a_uv; v_z = 1.0 / rhw;\n" /* view depth, for fog */
    "}\n";
static const char *fs =
    "precision mediump float;\n"
    "uniform sampler2D u_tex; uniform vec4 u_fog; uniform highp vec2 u_range;\n"
    "varying vec4 v_color; varying vec2 v_uv; varying highp float v_z;\n"
    "void main() {\n"
    "  vec4 c = v_color * texture2D(u_tex, v_uv);\n"
    "  if (c.a <= 0.01) discard;\n"
    "  if (u_fog.a > 0.5) c.rgb = mix(c.rgb, u_fog.rgb, clamp((v_z - u_range.x) / (u_range.y - u_range.x), 0.0, 1.0));\n"
    "  gl_FragColor = c;\n"
    "}\n";

static GLuint shader(GLenum type, const char *src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    GLint ok; glGetShaderiv(s, GL_COMPILE_STATUS, &ok);
    if (!ok) { char log[512]; glGetShaderInfoLog(s, sizeof log, NULL, log); fprintf(stderr, "shader: %s\n", log); }
    return s;
}

static void clear(void) {
    glDepthMask(GL_TRUE);
    glClearDepthf(1.0f);
    glDisable(GL_SCISSOR_TEST); /* the whole screen black first: side bars */
    glClearColor(0, 0, 0, 1);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_SCISSOR_TEST); /* then the picture; also keeps geometry out of the bars */
    glClearColor(sky[0], sky[1], sky[2], 1);
    glClear(GL_COLOR_BUFFER_BIT);
}

/* Screen size in pixels. A screen wider than 4:3 is filled: the game squeezes a wider view into its
   640 columns (port_widescreen) and 3D is stretched back over the whole width, while 2D elements
   stay 4:3 in the middle. Call again whenever the size may have changed: at startup Android can
   still report the portrait size. */
void gles_resize(int width, int height) {
    static int last_w, last_h;
    if (width == last_w && height == last_h) return;
    last_w = width; last_h = height;
    float wide = (float)width / height * 0.75f;
    port_widescreen = wide > 1.0f ? wide : 1.0f;
    vp_w = width; vp_h = wide >= 1.0f ? height : width * 3 / 4;
    vp_x = 0; vp_y = (height - vp_h) / 2;
    glViewport(vp_x, vp_y, vp_w, vp_h);
    glScissor(vp_x, vp_y, vp_w, vp_h);
    fprintf(stderr, "picture %dx%d on a %dx%d screen, width factor %.2f\n", vp_w, vp_h, width, height, port_widescreen);
}

int gles_init(int width, int height) {
    program = glCreateProgram();
    glAttachShader(program, shader(GL_VERTEX_SHADER, vs));
    glAttachShader(program, shader(GL_FRAGMENT_SHADER, fs));
    glBindAttribLocation(program, 0, "a_pos");
    glBindAttribLocation(program, 1, "a_color");
    glBindAttribLocation(program, 2, "a_uv");
    glLinkProgram(program);
    GLint ok; glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok) return 0;
    glUseProgram(program);
    for (int i = 0; i < 3; i++) glEnableVertexAttribArray(i);
    u_fog = glGetUniformLocation(program, "u_fog");
    u_range = glGetUniformLocation(program, "u_range");
    u_xscale = glGetUniformLocation(program, "u_xscale");
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    static const unsigned char pixel[4] = { 255, 255, 255, 255 };
    glGenTextures(1, &white);
    glBindTexture(GL_TEXTURE_2D, white);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, pixel);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    gles_resize(width, height);
    glEnable(GL_DEPTH_TEST); glDepthFunc(GL_LEQUAL);
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    clear();
    return 1;
}

void gles_draw(GpuTex *t, int clamp_u, int clamp_v, int zwrite, const void *verts, const uint16_t *idx, int ni,
               const float *fog, int flat) {
    glUniform1f(u_xscale, flat ? 1.0f / port_widescreen : 1.0f);
    if (!t) glBindTexture(GL_TEXTURE_2D, white);
    else if (t->gpu_id) glBindTexture(GL_TEXTURE_2D, t->gpu_id);
    else {
        glGenTextures(1, &t->gpu_id);
        glBindTexture(GL_TEXTURE_2D, t->gpu_id);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, t->w, t->h, 0, GL_RGBA, GL_UNSIGNED_BYTE, t->rgba);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    }
    if (t) {
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, clamp_u ? GL_CLAMP_TO_EDGE : GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, clamp_v ? GL_CLAMP_TO_EDGE : GL_REPEAT);
    }
    glDepthMask(zwrite ? GL_TRUE : GL_FALSE);
    if (fog) {
        glUniform4f(u_fog, fog[0], fog[1], fog[2], 1.0f);
        glUniform2f(u_range, fog[3], fog[4]);
    } else glUniform4f(u_fog, 0, 0, 0, 0);
    const char *v = verts;
    glVertexAttribPointer(0, 4, GL_FLOAT, GL_FALSE, 32, v);
    glVertexAttribPointer(1, 4, GL_UNSIGNED_BYTE, GL_TRUE, 32, v + 16);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 32, v + 24);
    glDrawElements(GL_TRIANGLES, ni, GL_UNSIGNED_SHORT, idx);
}
void gles_clear(void) { clear(); }

/* keeps the side bars black: the clear is limited to the picture */
void gles_background(uint8_t r, uint8_t g, uint8_t b) { sky[0] = r / 255.0f; sky[1] = g / 255.0f; sky[2] = b / 255.0f; }
