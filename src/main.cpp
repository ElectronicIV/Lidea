#include "gio/gio.h"
#include <gtk/gtk.h>
#include <mpv/client.h>
#include <mpv/render_gl.h>
#include <iostream>
#include <GL/glx.h>

// Global mpv handles
static mpv_handle *mpv = nullptr;
static mpv_render_context *mpv_gl = nullptr;

// ---- GL proc address shim for mpv ----
static void *get_proc_address(void *ctx, const char *name) {
    // gtk4 doesn't give a direct proc loader, so we use GLAD/GLEW or
    // gdk_gl_context_get_proc_address if available.
    // For a minimal example, try glXGetProcAddressARB on X11:
    #ifdef GDK_WINDOWING_X11
    return (void*)glXGetProcAddressARB((const GLubyte*)name);
    #else
    return nullptr;
    #endif
}

// ---- GTK4 GLArea render callback ----
static gboolean render_cb(GtkGLArea *area, GdkGLContext *context, gpointer user_data) {
    if (!mpv_gl) return FALSE;

    mpv_opengl_fbo fbo{};
    fbo.fbo = 0;  // default framebuffer
    fbo.w = gtk_widget_get_width(GTK_WIDGET(area));
    fbo.h = gtk_widget_get_height(GTK_WIDGET(area));
    fbo.internal_format = 0;

    int flip_y = 1;
    mpv_render_param params[] = {
        {MPV_RENDER_PARAM_OPENGL_FBO, &fbo},
        {MPV_RENDER_PARAM_FLIP_Y, &flip_y},
        {MPV_RENDER_PARAM_INVALID, nullptr}
    };

    mpv_render_context_render(mpv_gl, params);
    return TRUE;
}

// ---- Setup mpv ----
static void init_mpv(GtkGLArea *glarea) {
    mpv = mpv_create();
    if (!mpv) {
        std::cerr << "failed to create mpv\n";
        return;
    }

    if (mpv_initialize(mpv) < 0) {
        std::cerr << "failed to initialize mpv\n";
        return;
    }

    mpv_opengl_init_params gl_init_params{
        get_proc_address,
        nullptr // get_proc_address_ctx
    };

    mpv_render_param params[] = {
        {MPV_RENDER_PARAM_API_TYPE, (void*)MPV_RENDER_API_TYPE_OPENGL},
        {MPV_RENDER_PARAM_OPENGL_INIT_PARAMS, &gl_init_params},
        {MPV_RENDER_PARAM_INVALID, nullptr}
    };

    if (mpv_render_context_create(&mpv_gl, mpv, params) < 0) {
        std::cerr << "failed to create mpv render context\n";
        return;
    }

    // Simple: immediately play a video
    const char *cmd[] = {"loadfile", "https://commondatastorage.googleapis.com/gtv-videos-bucket/sample/BigBuckBunny.mp4", nullptr};
    mpv_command_async(mpv, 0, cmd);
}

// ---- GTK App setup ----
static void activate(GtkApplication *app, gpointer user_data) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK4 + mpv OpenGL-cb");
    gtk_window_set_default_size(GTK_WINDOW(window), 960, 540);

    GtkWidget *glarea = gtk_gl_area_new();
    gtk_gl_area_set_auto_render(GTK_GL_AREA(glarea), TRUE);

    g_signal_connect(glarea, "render", G_CALLBACK(render_cb), nullptr);

    gtk_window_set_child(GTK_WINDOW(window), glarea);
    gtk_widget_set_visible(window, TRUE);

    init_mpv(GTK_GL_AREA(glarea));
}

int main(int argc, char **argv) {
    GtkApplication *app = gtk_application_new(
      "com.example.gtk4mpv",
      G_APPLICATION_DEFAULT_FLAGS
    );
    g_signal_connect(app, "activate", G_CALLBACK(activate), nullptr);
    int status = g_application_run(G_APPLICATION(app), argc, argv);
    g_object_unref(app);

    if (mpv_gl) {
        mpv_render_context_free(mpv_gl);
    }
    if (mpv) {
        mpv_terminate_destroy(mpv);
    }
    return status;
}
