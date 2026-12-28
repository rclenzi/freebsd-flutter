[Linux] Remove the platform OpenGL context (#198295)

--- engine/src/flutter/shell/platform/linux/fl_compositor_opengl_shader.h.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_compositor_opengl_shader.h
@@ -7,8 +7,6 @@
 
 #include <glib-object.h>
 
-#include "flutter/shell/platform/linux/fl_opengl_manager.h"
-
 G_BEGIN_DECLS
 
 G_DECLARE_FINAL_TYPE(FlCompositorOpenGLShader,
@@ -26,15 +24,15 @@ G_DECLARE_FINAL_TYPE(FlCompositorOpenGLShader,
 
 /**
  * fl_compositor_opengl_shader_new:
- * @opengl_manager: an #FlOpenGLManager.
  *
- * Creates and compiles the compositor shader program. Requires a valid OpenGL
- * context to create.
+ * Creates and compiles the compositor shader program in the current OpenGL
+ * context. The program and buffers are shared objects that are not deleted
+ * when the shader is disposed; they are released when the contexts in the
+ * share group they were created in are destroyed.
  *
  * Returns: a new #FlCompositorOpenGLShader.
  */
-FlCompositorOpenGLShader* fl_compositor_opengl_shader_new(
-    FlOpenGLManager* opengl_manager);
+FlCompositorOpenGLShader* fl_compositor_opengl_shader_new();
 
 /**
  * fl_compositor_opengl_shader_use:
