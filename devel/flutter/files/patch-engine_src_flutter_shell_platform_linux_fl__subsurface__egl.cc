[Linux] Remove the platform OpenGL context (#198295)

--- engine/src/flutter/shell/platform/linux/fl_subsurface_egl.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_subsurface_egl.cc
@@ -33,17 +33,13 @@ struct _FlSubsurfaceEGL {
   EGLSurface egl_surface;
 
   // TRUE if glBlitFramebuffer can be used to copy the engine frame to the
-  // window surface. When FALSE the frame is drawn with [shader] instead.
+  // window surface. When FALSE the frame is drawn with a shader instead.
   gboolean can_blit;
 
   // Framebuffer used to read the engine's frame texture. Created lazily on the
   // first present and reused for subsequent frames. Only used when [can_blit].
   GLuint read_framebuffer;
 
-  // Shader used to draw the engine frame when glBlitFramebuffer is unavailable.
-  // NULL when [can_blit].
-  FlCompositorOpenGLShader* shader;
-
   // The buffer scale set on the subsurface. Buffer sizes have to be an integer
   // multiple of this.
   gint scale;
@@ -161,14 +157,6 @@ static void setup(FlSubsurfaceEGL* self,
   // with a shader, matching the OpenGL renderer.
   self->can_blit = fl_opengl_manager_can_blit(self->opengl_manager);
   eglMakeCurrent(egl_display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
-
-  if (!self->can_blit) {
-    // The shader is created in the engine's context, which the subsurface
-    // context shares, so its program and buffers are usable when the subsurface
-    // context is current.
-    self->shader = fl_compositor_opengl_shader_new(self->opengl_manager);
-    fl_opengl_manager_clear_current(self->opengl_manager);
-  }
 }
 
 static void fl_subsurface_egl_dispose(GObject* object) {
@@ -202,7 +190,6 @@ static void fl_subsurface_egl_dispose(GObject* object) {
     wl_egl_window_destroy(self->egl_window);
     self->egl_window = nullptr;
   }
-  g_clear_object(&self->shader);
   g_clear_object(&self->subsurface);
   g_clear_object(&self->opengl_manager);
 
@@ -321,10 +308,13 @@ void fl_subsurface_egl_present(FlSubsurfaceEGL* self,
     // glBlitFramebuffer is unavailable; draw the frame texture as a fullscreen
     // quad with the shader instead.
     glBindFramebuffer(GL_FRAMEBUFFER, 0);
+    // Usable here as this context shares resources with the engine's context.
+    FlCompositorOpenGLShader* shader =
+        fl_opengl_manager_get_compositor_shader(self->opengl_manager);
     glViewport(0, dst_y0, frame_width, frame_height);
-    fl_compositor_opengl_shader_use(self->shader);
-    fl_compositor_opengl_shader_set_offset(self->shader, 0, 0);
-    fl_compositor_opengl_shader_set_scale(self->shader, 1, 1);
+    fl_compositor_opengl_shader_use(shader);
+    fl_compositor_opengl_shader_set_offset(shader, 0, 0);
+    fl_compositor_opengl_shader_set_scale(shader, 1, 1);
     glBindTexture(GL_TEXTURE_2D, texture_id);
     glDrawArrays(GL_TRIANGLES, 0, 6);
   }
