#include <glad/glad.h>
#include <stdio.h>
#include "../global.h"
#include "render.h"
#include "render_internal.h"

static Render_State_Internal state = {0};

void render_init(void)
{
    printf("Initializing window...\n");
    fflush(stdout);
    global.render.width = 800;
    global.render.height = 600;
    global.render.window = render_init_window(global.render.width, global.render.height);
    
    printf("Initializing quad...\n");
    fflush(stdout);
    render_init_quad(&state.vao_quad, &state.vbo_quad, &state.ebo_quad);

    printf("Initializing shaders...\n");
    fflush(stdout);
    render_init_shaders(&state);
    
    printf("Initializing color texture...\n");
    fflush(stdout);
    render_init_color_texture(&state.texture_color);
    
    printf("Render init complete!\n");
    fflush(stdout);
}
void render_begin(void)
{
    glClearColor(0.08, 0.1, 0.1, 1);
    glClear(GL_COLOR_BUFFER_BIT);
}
void render_end(void)
{
    SDL_GL_SwapWindow(global.render.window);
}
void render_quad(vec2 pos, vec2 size, vec4 color)
{
    glUseProgram(state.sharder_default);

    mat4x4 model;
    mat4x4_identity(model);

    mat4x4_translate(model, pos[0], pos[1], 0);
    mat4x4_scale_aniso(model, model, size[0], size[1], 1);

    glUniformMatrix4fv(glGetUniformLocation(state.sharder_default, "model"), 1, GL_FALSE, &model[0][0]);
    glUniform4fv(glGetUniformLocation(state.sharder_default, "color"), 1, color);
    
    glBindVertexArray(state.vao_quad);

    glBindTexture(GL_TEXTURE_2D, state.texture_color);
    glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, NULL);

    glBindVertexArray(0);
}