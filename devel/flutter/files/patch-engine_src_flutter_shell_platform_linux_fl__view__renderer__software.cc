[linux] Keep the frame mutex until the renderer is finalized

--- engine/src/flutter/shell/platform/linux/fl_view_renderer_software.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_view_renderer_software.cc
@@ -231,7 +231,6 @@ static void fl_view_renderer_software_dispose(GObject* object) {
 
   g_clear_object(&self->engine);
   g_clear_object(&self->task_runner);
-  g_mutex_clear(&self->frame_mutex);
 
   G_OBJECT_CLASS(fl_view_renderer_software_parent_class)->dispose(object);
 }
@@ -247,6 +246,10 @@ static void fl_view_renderer_software_finalize(GObject* object) {
   g_clear_object(&self->compositor);
   g_clear_pointer(&self->surface, cairo_surface_destroy);
 
+  // The raster thread may use this until the last reference is gone, which is
+  // later than dispose() if the widget is destroyed.
+  g_mutex_clear(&self->frame_mutex);
+
   G_OBJECT_CLASS(fl_view_renderer_software_parent_class)->finalize(object);
 }
 
