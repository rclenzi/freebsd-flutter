[linux] Update parent surface on top level `map-event` (#197829)
linux: fix the subsurface renderer reading the engine after it has been released (#198172)

--- engine/src/flutter/shell/platform/linux/fl_view_renderer_subsurface.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_view_renderer_subsurface.cc
@@ -27,6 +27,10 @@ struct _FlViewRendererSubsurface {
   // Engine this widget is rendering.
   FlEngine* engine;
 
+  // The engine's OpenGL manager. Kept until finalize so the raster thread can
+  // use it after the engine has been released by a forced dispose.
+  FlOpenGLManager* opengl_manager;
+
   // TRUE if the view size should be controlled by Flutter.
   gboolean sized_to_content;
 
@@ -79,6 +83,9 @@ struct _FlViewRendererSubsurface {
   // the handler connected to it. NULL and zero when not synchronized.
   GdkFrameClock* frame_clock;
   gulong after_paint_handler;
+
+  // ID of the map-event handler, targetting this widget's toplevel window.
+  gulong map_event_handler;
 };
 
 G_DEFINE_TYPE(FlViewRendererSubsurface,
@@ -329,6 +336,13 @@ static gboolean frame_presented_cb(gpointer user_data) {
   return G_SOURCE_REMOVE;
 }
 
+// Update the parent surface whenever the toplevel widget is mapped.
+static gboolean toplevel_map_event_cb(FlViewRendererSubsurface* self,
+                                      GdkEvent* event) {
+  update_parent_surface(self);
+  return GDK_EVENT_PROPAGATE;
+}
+
 // Implements GtkWidget::realize.
 static void fl_view_renderer_subsurface_realize(GtkWidget* widget) {
   FlViewRendererSubsurface* self = FL_VIEW_RENDERER_SUBSURFACE(widget);
@@ -449,7 +463,7 @@ static void release_egl(FlViewRendererSubsurface* self) {
   self->egl_subsurface = nullptr;
 
   // Destroying the context leaves none current, so restore the engine's.
-  fl_opengl_manager_make_current(fl_engine_get_opengl_manager(self->engine));
+  fl_opengl_manager_make_current(self->opengl_manager);
 }
 
 // Implements FlViewRenderer::present_layers.
@@ -521,7 +535,7 @@ static void fl_view_renderer_subsurface_present_layers(
   // that they have finished.
   g_autoptr(FlGLFence) fence = nullptr;
   if (fl_compositor_opengl_can_fence(self->compositor)) {
-    fence = fl_gl_fence_new(fl_engine_get_opengl_manager(self->engine));
+    fence = fl_gl_fence_new(self->opengl_manager);
   } else {
     // No fences on this driver, wait for the rendering here instead.
     glFinish();
@@ -546,9 +560,9 @@ static void fl_view_renderer_subsurface_present_layers(
     if (self->egl_subsurface != subsurface || self->egl_scale != scale) {
       release_egl(self);
       // The EGL window is sized in logical pixels, rounded up to fit the frame.
-      self->egl = fl_subsurface_egl_new(
-          fl_engine_get_opengl_manager(self->engine), subsurface,
-          (width + scale - 1) / scale, (height + scale - 1) / scale, scale);
+      self->egl = fl_subsurface_egl_new(self->opengl_manager, subsurface,
+                                        (width + scale - 1) / scale,
+                                        (height + scale - 1) / scale, scale);
       self->egl_subsurface = subsurface;
       self->egl_scale = scale;
     }
@@ -584,13 +598,41 @@ static void fl_view_renderer_subsurface_notify(GObject* object,
   }
 }
 
+static void fl_view_renderer_subsurface_hierarchy_changed(
+    GtkWidget* widget,
+    GtkWidget* previous_toplevel) {
+  if (GTK_WIDGET_CLASS(fl_view_renderer_subsurface_parent_class)
+          ->hierarchy_changed != nullptr) {
+    GTK_WIDGET_CLASS(fl_view_renderer_subsurface_parent_class)
+        ->hierarchy_changed(widget, previous_toplevel);
+  }
+
+  FlViewRendererSubsurface* self = FL_VIEW_RENDERER_SUBSURFACE(widget);
+
+  if (previous_toplevel != nullptr && self->map_event_handler) {
+    g_signal_handler_disconnect(previous_toplevel, self->map_event_handler);
+    self->map_event_handler = 0;
+  }
+
+  GtkWidget* toplevel = gtk_widget_get_toplevel(widget);
+  if (!GTK_IS_WINDOW(toplevel)) {
+    return;
+  }
+
+  self->map_event_handler = g_signal_connect_object(
+      toplevel, "map-event", G_CALLBACK(toplevel_map_event_cb), self,
+      G_CONNECT_SWAPPED);
+
+  // Immediately update parent surface, as hierarchy could change without being
+  // unmapped/mapped.
+  update_parent_surface(self);
+}
+
 static void fl_view_renderer_subsurface_dispose(GObject* object) {
   FlViewRendererSubsurface* self = FL_VIEW_RENDERER_SUBSURFACE(object);
 
   end_synchronized_resize(self);
   g_clear_object(&self->engine);
-  g_clear_object(&self->task_runner);
-  g_mutex_clear(&self->frame_mutex);
 
   G_OBJECT_CLASS(fl_view_renderer_subsurface_parent_class)->dispose(object);
 }
@@ -598,14 +640,17 @@ static void fl_view_renderer_subsurface_dispose(GObject* object) {
 static void fl_view_renderer_subsurface_finalize(GObject* object) {
   FlViewRendererSubsurface* self = FL_VIEW_RENDERER_SUBSURFACE(object);
 
-  // The compositor is released here rather than in dispose() so it outlives a
-  // forced dispose (e.g. gtk_widget_destroy()) and is only freed once the last
-  // reference is dropped. This keeps it alive for the raster thread, which
+  // These are released here rather than in dispose() so they outlive a forced
+  // dispose (e.g. gtk_widget_destroy()) and are only freed once the last
+  // reference is dropped. This keeps them alive for the raster thread, which
   // holds a strong reference on the view (and thus this renderer) while
   // presenting.
   g_clear_object(&self->compositor);
   g_clear_object(&self->framebuffer);
   g_clear_object(&self->egl);
+  g_clear_object(&self->opengl_manager);
+  g_clear_object(&self->task_runner);
+  g_mutex_clear(&self->frame_mutex);
 
   G_OBJECT_CLASS(fl_view_renderer_subsurface_parent_class)->finalize(object);
 }
@@ -623,6 +668,8 @@ static void fl_view_renderer_subsurface_class_init(
   widget_class->map = fl_view_renderer_subsurface_map;
   widget_class->draw = fl_view_renderer_subsurface_draw;
   widget_class->size_allocate = fl_view_renderer_subsurface_size_allocate;
+  widget_class->hierarchy_changed =
+      fl_view_renderer_subsurface_hierarchy_changed;
 
   FlViewRendererClass* renderer_class = FL_VIEW_RENDERER_CLASS(klass);
   renderer_class->present_layers = fl_view_renderer_subsurface_present_layers;
@@ -647,6 +694,8 @@ FlViewRendererSubsurface* fl_view_renderer_subsurface_new(
   FlViewRendererSubsurface* self = FL_VIEW_RENDERER_SUBSURFACE(
       g_object_new(fl_view_renderer_subsurface_get_type(), nullptr));
   self->engine = FL_ENGINE(g_object_ref(engine));
+  self->opengl_manager =
+      FL_OPENGL_MANAGER(g_object_ref(fl_engine_get_opengl_manager(engine)));
   self->sized_to_content = sized_to_content;
   return self;
 }
