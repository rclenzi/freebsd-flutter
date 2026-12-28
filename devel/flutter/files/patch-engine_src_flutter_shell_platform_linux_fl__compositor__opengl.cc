[Linux] Don't take the render context on the platform thread (#197420)
[Linux] Remove the platform OpenGL context (#198295)

--- engine/src/flutter/shell/platform/linux/fl_compositor_opengl.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_compositor_opengl.cc
@@ -15,20 +15,23 @@
 #include "flutter/shell/platform/linux/fl_engine_private.h"
 #include "flutter/shell/platform/linux/fl_framebuffer.h"
 
+typedef enum {
+  FL_BLIT_SUPPORT_UNKNOWN,
+  FL_BLIT_SUPPORT_SUPPORTED,
+  FL_BLIT_SUPPORT_UNSUPPORTED,
+} FlBlitSupport;
+
 struct _FlCompositorOpenGL {
   GObject parent_instance;
 
-  // TRUE if glBlitFramebuffer can be used to composite the first layer.
-  gboolean can_blit;
+  // If glBlitFramebuffer can be used to composite the first layer.
+  FlBlitSupport blit_support;
 
   // TRUE if fences can be used to synchronize frames with other contexts.
   gboolean can_fence;
 
   // Flutter OpenGL contexts.
   FlOpenGLManager* opengl_manager;
-
-  // Shader program used to composite layers.
-  FlCompositorOpenGLShader* shader;
 };
 
 G_DEFINE_TYPE(FlCompositorOpenGL, fl_compositor_opengl, G_TYPE_OBJECT)
@@ -36,7 +39,6 @@ G_DEFINE_TYPE(FlCompositorOpenGL, fl_compositor_opengl, G_TYPE_OBJECT)
 static void fl_compositor_opengl_dispose(GObject* object) {
   FlCompositorOpenGL* self = FL_COMPOSITOR_OPENGL(object);
 
-  g_clear_object(&self->shader);
   g_clear_object(&self->opengl_manager);
 
   G_OBJECT_CLASS(fl_compositor_opengl_parent_class)->dispose(object);
@@ -53,17 +55,13 @@ FlCompositorOpenGL* fl_compositor_opengl_new(FlOpenGLManager* opengl_manager) {
       g_object_new(fl_compositor_opengl_get_type(), nullptr));
 
   self->opengl_manager = FL_OPENGL_MANAGER(g_object_ref(opengl_manager));
-  self->shader = fl_compositor_opengl_shader_new(opengl_manager);
-
-  // Determine once whether glBlitFramebuffer is available on this driver.
-  fl_opengl_manager_make_current(opengl_manager);
-  self->can_blit = fl_opengl_manager_can_blit(opengl_manager);
   self->can_fence = fl_opengl_manager_can_fence(opengl_manager);
 
   return self;
 }
 
 static void composite_layer(FlCompositorOpenGL* self,
+                            FlCompositorOpenGLShader* shader,
                             FlFramebuffer* framebuffer,
                             double x,
                             double y,
@@ -73,10 +71,10 @@ static void composite_layer(FlCompositorOpenGL* self,
       static_cast<double>(fl_framebuffer_get_width(framebuffer)) / width;
   double scale_y =
       static_cast<double>(fl_framebuffer_get_height(framebuffer)) / height;
-  fl_compositor_opengl_shader_set_offset(self->shader,
+  fl_compositor_opengl_shader_set_offset(shader,
                                          (2 * x / width) + scale_x - 1.0,
                                          1.0 - (2 * y / height) - scale_y);
-  fl_compositor_opengl_shader_set_scale(self->shader, scale_x, scale_y);
+  fl_compositor_opengl_shader_set_scale(shader, scale_x, scale_y);
 
   GLuint texture_id = fl_framebuffer_get_texture_id(framebuffer);
   glBindTexture(GL_TEXTURE_2D, texture_id);
@@ -113,6 +111,17 @@ void fl_compositor_opengl_composite_layers(FlCompositorOpenGL* self,
   GLfloat saved_clear_color[4] = {0.0, 0.0, 0.0, 0.0};
   glGetFloatv(GL_COLOR_CLEAR_VALUE, saved_clear_color);
 
+  // Requires a current context, which isn't available in
+  // fl_compositor_opengl_new(). Done after the bindings are saved as creating
+  // the shader changes them.
+  if (self->blit_support == FL_BLIT_SUPPORT_UNKNOWN) {
+    self->blit_support = fl_opengl_manager_can_blit(self->opengl_manager)
+                             ? FL_BLIT_SUPPORT_SUPPORTED
+                             : FL_BLIT_SUPPORT_UNSUPPORTED;
+  }
+  FlCompositorOpenGLShader* shader =
+      fl_opengl_manager_get_compositor_shader(self->opengl_manager);
+
   size_t width = layers_count > 0 ? layers[0]->size.width : 0;
   size_t height = layers_count > 0 ? layers[0]->size.height : 0;
 
@@ -125,7 +134,7 @@ void fl_compositor_opengl_composite_layers(FlCompositorOpenGL* self,
   glEnable(GL_BLEND);
   glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
 
-  fl_compositor_opengl_shader_use(self->shader);
+  fl_compositor_opengl_shader_use(shader);
 
   // Disable the scissor test as it can affect blit operations.
   // Prevents regressions like: https://github.com/flutter/flutter/issues/140828
@@ -146,7 +155,7 @@ void fl_compositor_opengl_composite_layers(FlCompositorOpenGL* self,
         // The first layer can be blitted, and following layers composited with
         // this. If glBlitFramebuffer is unavailable, composite the first layer
         // with the shader instead.
-        if (first_layer && self->can_blit) {
+        if (first_layer && self->blit_support == FL_BLIT_SUPPORT_SUPPORTED) {
           glBindFramebuffer(GL_READ_FRAMEBUFFER,
                             fl_framebuffer_get_id(layer_framebuffer));
           glBlitFramebuffer(layer->offset.x, layer->offset.y, layer->size.width,
@@ -155,7 +164,7 @@ void fl_compositor_opengl_composite_layers(FlCompositorOpenGL* self,
                             layer->size.height, GL_COLOR_BUFFER_BIT,
                             GL_NEAREST);
         } else {
-          composite_layer(self, layer_framebuffer, layer->offset.x,
+          composite_layer(self, shader, layer_framebuffer, layer->offset.x,
                           layer->offset.y, width, height);
         }
         first_layer = FALSE;
