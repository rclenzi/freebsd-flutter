[Linux] Remove the platform OpenGL context (#198295)

--- engine/src/flutter/shell/platform/linux/fl_compositor_opengl_shader.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_compositor_opengl_shader.cc
@@ -35,9 +35,6 @@ static const char* fragment_shader_src =
 struct _FlCompositorOpenGLShader {
   GObject parent_instance;
 
-  // Flutter OpenGL contexts.
-  FlOpenGLManager* opengl_manager;
-
   // Shader program.
   GLuint program;
 
@@ -82,13 +79,6 @@ static gchar* get_program_log(GLuint program) {
 }
 
 static void setup_shader(FlCompositorOpenGLShader* self) {
-  if (!fl_opengl_manager_make_platform_current(self->opengl_manager)) {
-    g_warning(
-        "Failed to setup compositor shaders, unable to make OpenGL context "
-        "current");
-    return;
-  }
-
   GLuint vertex_shader = glCreateShader(GL_VERTEX_SHADER);
   glShaderSource(vertex_shader, 1, &vertex_shader_src, nullptr);
   glCompileShader(vertex_shader);
@@ -140,47 +130,15 @@ static void setup_shader(FlCompositorOpenGLShader* self) {
                GL_STATIC_DRAW);
 }
 
-static void fl_compositor_opengl_shader_dispose(GObject* object) {
-  FlCompositorOpenGLShader* self = FL_COMPOSITOR_OPENGL_SHADER(object);
-
-  if (self->opengl_manager != nullptr) {
-    if (fl_opengl_manager_make_platform_current(self->opengl_manager)) {
-      if (self->program != 0) {
-        glDeleteProgram(self->program);
-      }
-      if (self->vertex_buffer != 0) {
-        glDeleteBuffers(1, &self->vertex_buffer);
-      }
-    } else {
-      g_warning(
-          "Failed to cleanup compositor shaders, unable to make OpenGL context "
-          "current");
-    }
-  }
-  self->program = 0;
-  self->vertex_buffer = 0;
-
-  g_clear_object(&self->opengl_manager);
-
-  G_OBJECT_CLASS(fl_compositor_opengl_shader_parent_class)->dispose(object);
-}
-
 static void fl_compositor_opengl_shader_class_init(
-    FlCompositorOpenGLShaderClass* klass) {
-  G_OBJECT_CLASS(klass)->dispose = fl_compositor_opengl_shader_dispose;
-}
+    FlCompositorOpenGLShaderClass* klass) {}
 
 static void fl_compositor_opengl_shader_init(FlCompositorOpenGLShader* self) {}
 
-FlCompositorOpenGLShader* fl_compositor_opengl_shader_new(
-    FlOpenGLManager* opengl_manager) {
-  g_return_val_if_fail(FL_IS_OPENGL_MANAGER(opengl_manager), nullptr);
-
+FlCompositorOpenGLShader* fl_compositor_opengl_shader_new() {
   FlCompositorOpenGLShader* self = FL_COMPOSITOR_OPENGL_SHADER(
       g_object_new(fl_compositor_opengl_shader_get_type(), nullptr));
 
-  self->opengl_manager = FL_OPENGL_MANAGER(g_object_ref(opengl_manager));
-
   setup_shader(self);
 
   return self;
