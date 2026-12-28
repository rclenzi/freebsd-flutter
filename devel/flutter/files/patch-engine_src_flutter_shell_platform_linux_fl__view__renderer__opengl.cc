[linux] Keep the frame mutex until the renderer is finalized

--- engine/src/flutter/shell/platform/linux/fl_view_renderer_opengl.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_view_renderer_opengl.cc
@@ -223,7 +223,6 @@ static void fl_view_renderer_opengl_dispose(GObject* object) {
   g_clear_object(&self->engine);
   g_clear_object(&self->render_context);
   g_clear_object(&self->task_runner);
-  g_mutex_clear(&self->frame_mutex);
 
   G_OBJECT_CLASS(fl_view_renderer_opengl_parent_class)->dispose(object);
 }
@@ -239,6 +238,10 @@ static void fl_view_renderer_opengl_finalize(GObject* object) {
   g_clear_object(&self->compositor);
   g_clear_object(&self->frame);
 
+  // The raster thread may use this until the last reference is gone, which is
+  // later than dispose() if the widget is destroyed.
+  g_mutex_clear(&self->frame_mutex);
+
   G_OBJECT_CLASS(fl_view_renderer_opengl_parent_class)->finalize(object);
 }
 
