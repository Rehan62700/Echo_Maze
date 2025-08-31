#include "glad/glad.h"
#include <stdio.h>

// OpenGL function pointers - stub implementations
static void stub_glClearColor(GLfloat red, GLfloat green, GLfloat blue, GLfloat alpha) {
    (void)red; (void)green; (void)blue; (void)alpha;
}

static void stub_glEnable(GLenum cap) {
    (void)cap;
}

static void stub_glBlendFunc(GLenum sfactor, GLenum dfactor) {
    (void)sfactor; (void)dfactor;
}

static void stub_glDeleteVertexArrays(GLsizei n, const GLuint *arrays) {
    (void)n; (void)arrays;
}

static void stub_glDeleteBuffers(GLsizei n, const GLuint *buffers) {
    (void)n; (void)buffers;
}

static void stub_glBufferSubData(GLenum target, GLintptr offset, GLsizei size, const void *data) {
    (void)target; (void)offset; (void)size; (void)data;
}

static void stub_glDrawArrays(GLenum mode, GLint first, GLsizei count) {
    (void)mode; (void)first; (void)count;
}

static void stub_glClear(GLbitfield mask) {
    (void)mask;
}

static GLuint stub_glCreateShader(GLenum type) {
    (void)type;
    return 1; // Return a fake shader ID
}

static void stub_glShaderSource(GLuint shader, GLsizei count, const GLchar *const*string, const GLint *length) {
    (void)shader; (void)count; (void)string; (void)length;
}

static void stub_glCompileShader(GLuint shader) {
    (void)shader;
}

static void stub_glGetShaderiv(GLuint shader, GLenum pname, GLint *params) {
    (void)shader; (void)pname;
    if (params) *params = GL_TRUE; // Always "successful"
}

static void stub_glGetShaderInfoLog(GLuint shader, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
    (void)shader; (void)bufSize;
    if (length) *length = 0;
    if (infoLog && bufSize > 0) infoLog[0] = '\0';
}

static GLuint stub_glCreateProgram(void) {
    return 1; // Return a fake program ID
}

static void stub_glAttachShader(GLuint program, GLuint shader) {
    (void)program; (void)shader;
}

static void stub_glLinkProgram(GLuint program) {
    (void)program;
}

static void stub_glGetProgramiv(GLuint program, GLenum pname, GLint *params) {
    (void)program; (void)pname;
    if (params) *params = GL_TRUE; // Always "successful"
}

static void stub_glGetProgramInfoLog(GLuint program, GLsizei bufSize, GLsizei *length, GLchar *infoLog) {
    (void)program; (void)bufSize;
    if (length) *length = 0;
    if (infoLog && bufSize > 0) infoLog[0] = '\0';
}

static void stub_glUseProgram(GLuint program) {
    (void)program;
}

static void stub_glDeleteShader(GLuint shader) {
    (void)shader;
}

static void stub_glGenVertexArrays(GLsizei n, GLuint *arrays) {
    for (GLsizei i = 0; i < n; ++i) {
        if (arrays) arrays[i] = i + 1;
    }
}

static void stub_glBindVertexArray(GLuint array) {
    (void)array;
}

static void stub_glGenBuffers(GLsizei n, GLuint *buffers) {
    for (GLsizei i = 0; i < n; ++i) {
        if (buffers) buffers[i] = i + 1;
    }
}

static void stub_glBindBuffer(GLenum target, GLuint buffer) {
    (void)target; (void)buffer;
}

static void stub_glBufferData(GLenum target, GLsizei size, const void *data, GLenum usage) {
    (void)target; (void)size; (void)data; (void)usage;
}

static void stub_glEnableVertexAttribArray(GLuint index) {
    (void)index;
}

static void stub_glVertexAttribPointer(GLuint index, GLint size, GLenum type, GLboolean normalized, GLsizei stride, const void *pointer) {
    (void)index; (void)size; (void)type; (void)normalized; (void)stride; (void)pointer;
}

static void stub_glDrawElements(GLenum mode, GLsizei count, GLenum type, const void *indices) {
    (void)mode; (void)count; (void)type; (void)indices;
}

static void stub_glDeleteProgram(GLuint program) {
    (void)program;
}

static GLint stub_glGetUniformLocation(GLuint program, const GLchar *name) {
    (void)program; (void)name;
    return 0; // Return dummy location
}

static void stub_glDeleteTextures(GLsizei n, const GLuint *textures) {
    (void)n; (void)textures;
}

static void stub_glGenTextures(GLsizei n, GLuint *textures) {
    for (GLsizei i = 0; i < n; ++i) {
        if (textures) textures[i] = i + 1;
    }
}

static void stub_glBindTexture(GLenum target, GLuint texture) {
    (void)target; (void)texture;
}

static void stub_glTexImage2D(GLenum target, GLint level, GLint internalformat, GLsizei width, GLsizei height, GLint border, GLenum format, GLenum type, const void *pixels) {
    (void)target; (void)level; (void)internalformat; (void)width; (void)height; (void)border; (void)format; (void)type; (void)pixels;
}

static void stub_glTexParameteri(GLenum target, GLenum pname, GLint param) {
    (void)target; (void)pname; (void)param;
}

static void stub_glActiveTexture(GLenum texture) {
    (void)texture;
}

// Function pointers
PFNGLCLEARCOLORPROC glClearColor = stub_glClearColor;
PFNGLCLEARPROC glClear = stub_glClear;
PFNGLENABLEPROC glEnable = stub_glEnable;
PFNGLBLENDFUNCPROC glBlendFunc = stub_glBlendFunc;
PFNGLCREATESHADERPROC glCreateShader = stub_glCreateShader;
PFNGLSHADERSOURCEPROC glShaderSource = stub_glShaderSource;
PFNGLCOMPILESHADERPROC glCompileShader = stub_glCompileShader;
PFNGLGETSHADERIVPROC glGetShaderiv = stub_glGetShaderiv;
PFNGLGETSHADERINFOLOGPROC glGetShaderInfoLog = stub_glGetShaderInfoLog;
PFNGLCREATEPROGRAMPROC glCreateProgram = stub_glCreateProgram;
PFNGLATTACHSHADERPROC glAttachShader = stub_glAttachShader;
PFNGLLINKPROGRAMPROC glLinkProgram = stub_glLinkProgram;
PFNGLGETPROGRAMIVPROC glGetProgramiv = stub_glGetProgramiv;
PFNGLGETPROGRAMINFOLOGPROC glGetProgramInfoLog = stub_glGetProgramInfoLog;
PFNGLUSEPROGRAMPROC glUseProgram = stub_glUseProgram;
PFNGLDELETESHADERPROC glDeleteShader = stub_glDeleteShader;
PFNGLDELETEVERTEXARRAYSPROC glDeleteVertexArrays = stub_glDeleteVertexArrays;
PFNGLDELETEBUFFERSPROC glDeleteBuffers = stub_glDeleteBuffers;
PFNGLGENVERTEXARRAYSPROC glGenVertexArrays = stub_glGenVertexArrays;
PFNGLBINDVERTEXARRAYPROC glBindVertexArray = stub_glBindVertexArray;
PFNGLGENBUFFERSPROC glGenBuffers = stub_glGenBuffers;
PFNGLBINDBUFFERPROC glBindBuffer = stub_glBindBuffer;
PFNGLBUFFERDATAPROC glBufferData = stub_glBufferData;
PFNGLBUFFERSUBDATAPROC glBufferSubData = stub_glBufferSubData;
PFNGLENABLEVERTEXATTRIBARRAYPROC glEnableVertexAttribArray = stub_glEnableVertexAttribArray;
PFNGLVERTEXATTRIBPOINTERPROC glVertexAttribPointer = stub_glVertexAttribPointer;
PFNGLDRAWELEMENTSPROC glDrawElements = stub_glDrawElements;
PFNGLDRAWARRAYSPROC glDrawArrays = stub_glDrawArrays;
PFNGLDELETEPROGRAMPROC glDeleteProgram = stub_glDeleteProgram;
PFNGLGETUNIFORMLOCATIONPROC glGetUniformLocation = stub_glGetUniformLocation;
PFNGLDELETETEXTURESPROC glDeleteTextures = stub_glDeleteTextures;
PFNGLGENTEXTURESPROC glGenTextures = stub_glGenTextures;
PFNGLBINDTEXTUREPROC glBindTexture = stub_glBindTexture;
PFNGLTEXIMAGE2DPROC glTexImage2D = stub_glTexImage2D;
PFNGLTEXPARAMETERIPROC glTexParameteri = stub_glTexParameteri;
PFNGLACTIVETEXTUREPROC glActiveTexture = stub_glActiveTexture;

int gladLoadGLLoader(GLADloadproc load) {
    (void)load;
    printf("GLAD: Using stub implementation\n");
    return 1; // Success
}