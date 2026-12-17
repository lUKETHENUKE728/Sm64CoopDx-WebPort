#define GL_GLEXT_PROTOTYPES 1
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengles2.h>
#include <stdio.h>
#include <string.h>
static int g_n = 0; static char g_prefix[64];
static void dump(unsigned type, const char *src) {
    char name[160]; snprintf(name, sizeof name, "/tmp/st/out/%s_%d.%s", g_prefix, g_n++, type == 0x8B31 ? "vert" : "frag");
    FILE *f = fopen(name, "w"); if (f) { fputs(src, f); fclose(f); }
}
static unsigned s_type[64]; static unsigned s_next = 1;
#define glCreateShader(t) (s_type[s_next % 64] = (t), s_next++)
#define glShaderSource(s,n,src,len) dump(s_type[(s) % 64], *(src))
#define glCompileShader(s) ((void)0)
#define glGetShaderiv(s,p,o) (*(o) = 1)
#define glGetShaderInfoLog(a,b,c,d) ((void)0)
#define glCreateProgram() 1
#define glAttachShader(a,b) ((void)0)
#define glLinkProgram(a) ((void)0)
#define glGetAttribLocation(a,b) 0
#define glGetUniformLocation(a,b) 0
#define glUseProgram(a) ((void)0)
#define glUniform1i(a,b) ((void)0)
#define glUniform1iv(a,b,c) ((void)0)
#define glUniform1fv(a,b,c) ((void)0)
#define glUniform1f(a,b) ((void)0)
#define glUniform2f(a,b,c) ((void)0)
#define glUniform3f(a,b,c,d) ((void)0)
#define glEnableVertexAttribArray(a) ((void)0)
#define glVertexAttribPointer(a,b,c,d,e,f) ((void)0)
#define glGetString(a) ((const unsigned char*)"OpenGL ES 2.0")
#include "/home/claude/sm64coopdx/src/pc/gfx/gfx_opengl.c"
#undef glCreateShader
int main(void) {
    struct ColorCombiner cc; 
    for (int combo = 0; combo < 64; combo++) {
        memset(&cc, 0, sizeof cc);
        cc.cm.use_alpha = combo & 1; cc.cm.use_fog = (combo >> 1) & 1; cc.cm.texture_edge = (combo >> 2) & 1;
        cc.cm.use_2cycle = (combo >> 3) & 1; cc.cm.world_geometry = (combo >> 4) & 1; cc.cm.use_dither = (combo >> 5) & 1;
        for (int i = 0; i < 16; i++) cc.shader_commands[i] = (i % 8 == 0) ? SHADER_TEXEL0 : (i % 8 == 2 ? SHADER_INPUT_1 : SHADER_0);
        snprintf(g_prefix, sizeof g_prefix, "c%02d", combo); g_n = 0;
        gfx_opengl_create_and_load_new_shader(&cc);
    }
    return 0;
}
Color gVertexColor; int gShaderFlags[SHADER_FLAG_MAX]; f32 gShaderFlagValues[SHADER_FLAG_MAX];
