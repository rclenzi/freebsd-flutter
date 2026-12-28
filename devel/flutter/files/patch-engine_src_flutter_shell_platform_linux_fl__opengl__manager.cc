[Linux] Don't terminate the shared EGL display when an engine is disposed (#194520)
[Linux] Remove the platform OpenGL context (#198295)

--- engine/src/flutter/shell/platform/linux/fl_opengl_manager.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_opengl_manager.cc
@@ -25,8 +25,9 @@ struct _FlOpenGLManager {
   // Context used by the Flutter engine to share resources.
   EGLContext resource_context;
 
-  // Context used by platform thread.
-  EGLContext platform_context;
+  // Shader used to composite frames, shared by all users of the contexts.
+  // Created and used only on the raster thread.
+  FlCompositorOpenGLShader* compositor_shader;
 };
 
 G_DEFINE_TYPE(FlOpenGLManager, fl_opengl_manager, G_TYPE_OBJECT)
@@ -34,10 +35,10 @@ G_DEFINE_TYPE(FlOpenGLManager, fl_opengl_manager, G_TYPE_OBJECT)
 static void fl_opengl_manager_dispose(GObject* object) {
   FlOpenGLManager* self = FL_OPENGL_MANAGER(object);
 
+  g_clear_object(&self->compositor_shader);
+
   eglDestroyContext(self->display, self->render_context);
   eglDestroyContext(self->display, self->resource_context);
-  eglDestroyContext(self->display, self->platform_context);
-  eglTerminate(self->display);
 
   G_OBJECT_CLASS(fl_opengl_manager_parent_class)->dispose(object);
 }
@@ -84,12 +85,6 @@ static void fl_opengl_manager_init(FlOpenGLManager* self) {
   if (self->resource_context == EGL_NO_CONTEXT) {
     g_warning("Failed to create EGL context for resource sharing");
   }
-
-  self->platform_context = eglCreateContext(
-      self->display, config, self->render_context, context_attributes);
-  if (self->platform_context == EGL_NO_CONTEXT) {
-    g_warning("Failed to create EGL context for platform thread");
-  }
 }
 
 FlOpenGLManager* fl_opengl_manager_new() {
@@ -108,11 +103,6 @@ gboolean fl_opengl_manager_make_resource_current(FlOpenGLManager* self) {
                         self->resource_context) == EGL_TRUE;
 }
 
-gboolean fl_opengl_manager_make_platform_current(FlOpenGLManager* self) {
-  return eglMakeCurrent(self->display, EGL_NO_SURFACE, EGL_NO_SURFACE,
-                        self->platform_context) == EGL_TRUE;
-}
-
 gboolean fl_opengl_manager_clear_current(FlOpenGLManager* self) {
   return eglMakeCurrent(self->display, EGL_NO_SURFACE, EGL_NO_SURFACE,
                         EGL_NO_CONTEXT) == EGL_TRUE;
@@ -126,6 +116,16 @@ EGLContext fl_opengl_manager_get_context(FlOpenGLManager* self) {
   return self->render_context;
 }
 
+FlCompositorOpenGLShader* fl_opengl_manager_get_compositor_shader(
+    FlOpenGLManager* self) {
+  g_return_val_if_fail(FL_IS_OPENGL_MANAGER(self), nullptr);
+
+  if (self->compositor_shader == nullptr) {
+    self->compositor_shader = fl_compositor_opengl_shader_new();
+  }
+  return self->compositor_shader;
+}
+
 // Checks if the current OpenGL driver is known to have a broken or unsupported
 // glBlitFramebuffer implementation.
 static gboolean driver_supports_blit() {
