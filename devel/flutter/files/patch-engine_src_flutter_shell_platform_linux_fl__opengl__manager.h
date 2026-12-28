[Linux] Remove the platform OpenGL context (#198295)

--- engine/src/flutter/shell/platform/linux/fl_opengl_manager.h.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_opengl_manager.h
@@ -12,6 +12,8 @@
 #include <epoxy/egl.h>
 #include <glib-object.h>
 
+#include "flutter/shell/platform/linux/fl_compositor_opengl_shader.h"
+
 G_BEGIN_DECLS
 
 G_DECLARE_FINAL_TYPE(FlOpenGLManager,
@@ -49,16 +51,6 @@ gboolean fl_opengl_manager_make_current(FlOpenGLManager* manager);
  */
 gboolean fl_opengl_manager_make_resource_current(FlOpenGLManager* manager);
 
-/**
- * fl_opengl_manager_make_platform_current:
- * @manager: an #FlOpenGLManager.
- *
- * Makes the platform rendering context current.
- *
- * Returns: %TRUE if the context made current.
- */
-gboolean fl_opengl_manager_make_platform_current(FlOpenGLManager* manager);
-
 /**
  * fl_opengl_manager_clear_current:
  * @manager: an #FlOpenGLManager.
@@ -92,6 +84,19 @@ EGLDisplay fl_opengl_manager_get_display(FlOpenGLManager* manager);
  */
 EGLContext fl_opengl_manager_get_context(FlOpenGLManager* manager);
 
+/**
+ * fl_opengl_manager_get_compositor_shader:
+ * @manager: an #FlOpenGLManager.
+ *
+ * Gets the shader used to composite frames. The shader is created the first
+ * time this is called, which must be on the raster thread with a context that
+ * shares resources with the engine's render context current.
+ *
+ * Returns: (transfer none): an #FlCompositorOpenGLShader.
+ */
+FlCompositorOpenGLShader* fl_opengl_manager_get_compositor_shader(
+    FlOpenGLManager* manager);
+
 /**
  * fl_opengl_manager_can_blit:
  * @manager: an #FlOpenGLManager.
