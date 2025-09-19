#include <gtk/gtk.h>
#include <mpv/client.h>
#include <mpv/render_gl.h>
#include <iostream>
#ifdef GDK_WINDOWING_X11
    #include <GL/glx.h>
#elif defined(GDK_WINDOWING_WAYLAND)
    #include <EGL/egl.h>
#endif

// Global mpv handles
static mpv_handle *mpv = nullptr;
static mpv_render_context *mpv_gl = nullptr;

// Cleanup at program exit
__attribute__((destructor))
static void cleanup_mpv() {
    if (mpv_gl)
        mpv_render_context_free(mpv_gl);
    if (mpv)
        mpv_terminate_destroy(mpv);
}

// ---- GL proc address shim for mpv ----
static void *get_proc_address(void * /*ctx*/, const char *name) {
#ifdef GDK_WINDOWING_X11
    return reinterpret_cast<void *>(glXGetProcAddressARB(reinterpret_cast<const GLubyte *>(name)));
#elif defined(GDK_WINDOWING_WAYLAND)
    return reinterpret_cast<void *>(eglGetProcAddress(name));
#else
    (void)name;
    return nullptr;
#endif
}

// ---- GTK4 GLArea render callback ----
static gboolean render_cb(GtkGLArea *area, GdkGLContext * /*context*/, gpointer /*user_data*/) {
    if (!mpv_gl)
        return FALSE;

    gtk_gl_area_make_current(area);

    GLint fbo;
    glGetIntegerv(GL_FRAMEBUFFER_BINDING, &fbo);
    GLint vp[4];
    glGetIntegerv(GL_VIEWPORT, vp);

    mpv_opengl_fbo mpfbo;
    mpfbo.fbo = fbo;
    mpfbo.w = vp[2];
    mpfbo.h = vp[3];
    mpfbo.internal_format = GL_RGBA;

    int flip_y = 1;
    mpv_render_param params[] = {
        {MPV_RENDER_PARAM_OPENGL_FBO, &mpfbo},
        {MPV_RENDER_PARAM_FLIP_Y, &flip_y},
        {MPV_RENDER_PARAM_INVALID, nullptr}
    };

    int rc = mpv_render_context_render(mpv_gl, params);
    if (rc == MPV_ERROR_SUCCESS)
        return TRUE;

    std::cerr << "mpv render failed: " << rc << '\n';
    return FALSE;
}

// ---- Setup mpv ----
static void on_mpv_events(void * /*ctx*/) {
    while (mpv) {
        mpv_event *event = mpv_wait_event(mpv, 0);
        if (event->event_id == MPV_EVENT_NONE)
            break;

        if (event->event_id == MPV_EVENT_SHUTDOWN)
            return;
    }
}

static void on_mpv_redraw(void *ctx) {
    GtkGLArea *glarea = GTK_GL_AREA(ctx);
    gtk_gl_area_queue_render(glarea);
}

static bool init_mpv(GtkGLArea *glarea) {
    mpv = mpv_create();
    if (!mpv) {
        std::cerr << "mpv_create failed\n";
        return false;
    }

    mpv_set_option_string(mpv, "msg-level", "all=debug");

    if (mpv_initialize(mpv) < 0) {
        std::cerr << "mpv_initialize failed\n";
        mpv_terminate_destroy(mpv);
        mpv = nullptr;
        return false;
    }

    mpv_set_wakeup_callback(mpv, on_mpv_events, nullptr);

    mpv_opengl_init_params gl_init_params{
        get_proc_address,
        nullptr
    };

    mpv_render_param params[] = {
        {MPV_RENDER_PARAM_API_TYPE, (void *)MPV_RENDER_API_TYPE_OPENGL},
        {MPV_RENDER_PARAM_OPENGL_INIT_PARAMS, &gl_init_params},
        {MPV_RENDER_PARAM_INVALID, nullptr}
    };

    if (mpv_render_context_create(&mpv_gl, mpv, params) < 0) {
        std::cerr << "mpv_render_context_create failed\n";
        mpv_terminate_destroy(mpv);
        mpv = nullptr;
        return false;
    }

    mpv_render_context_set_update_callback(mpv_gl, on_mpv_redraw, glarea);

    const char *cmd[] = {
        "loadfile",
        "https://commondatastorage.googleapis.com/gtv-videos-bucket/sample/BigBuckBunny.mp4",
        nullptr
    };
    mpv_command_async(mpv, 0, cmd);

    return true;
}

// ---- GTK App setup ----
static void activate(GtkApplication *app, gpointer /*user_data*/) {
    GtkWidget *window = gtk_application_window_new(app);
    gtk_window_set_title(GTK_WINDOW(window), "GTK4 + mpv OpenGL");
    gtk_window_set_default_size(GTK_WINDOW(window), 960, 540);

    GtkWidget *glarea = gtk_gl_area_new();
    g_signal_connect(glarea, "render", G_CALLBACK(render_cb), nullptr);

    gtk_window_set_child(GTK_WINDOW(window), glarea);
    gtk_widget_set_visible(window, TRUE);

    gtk_gl_area_make_current(GTK_GL_AREA(glarea));
    if (gtk_gl_area_get_error(GTK_GL_AREA(glarea))) {
        std::cerr << "GtkGLArea init error\n";
        return;
    }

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

    return status;
}
