[Linux] Remove the platform OpenGL context (#198295)

--- engine/src/flutter/shell/platform/linux/fl_compositor_opengl.h.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_compositor_opengl.h
@@ -69,8 +69,10 @@ gboolean fl_compositor_opengl_can_fence(FlCompositorOpenGL* compositor);
  * @layers_count: number of layers.
  *
  * Composite @layers into the OpenGL framebuffer bound to the current OpenGL
- * context. The caller is responsible for binding the target framebuffer before
- * calling this function.
+ * context. The caller is responsible for making a context current that shares
+ * resources with the engine's render context, and for binding the target
+ * framebuffer before calling this function. Must be called on the raster
+ * thread.
  */
 void fl_compositor_opengl_composite_layers(FlCompositorOpenGL* compositor,
                                            const FlutterLayer** layers,
