[linux] Release the OpenGL context of GDK before the engine starts

--- engine/src/flutter/shell/platform/linux/fl_engine.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_engine.cc
@@ -5,6 +5,7 @@
 #include "flutter/shell/platform/linux/public/flutter_linux/fl_engine.h"
 
 #include <epoxy/egl.h>
+#include <gdk/gdk.h>
 #include <gmodule.h>
 
 #include <cstring>
@@ -773,6 +774,12 @@ gboolean fl_engine_start(FlEngine* self, GError** error) {
              size_t height) { return true; };
       break;
     case kOpenGL:
+      // The engine sets up its renderer on this thread, with an EGL context
+      // current. On X11, GDK uses GLX and leaves its context current after it
+      // draws a window, and libglvnd rejects a context of one API while there
+      // is one of the other. The renderer would then read the capabilities of
+      // the context of GDK. GDK makes its context current again when it draws.
+      gdk_gl_context_clear_current();
       config.open_gl.struct_size = sizeof(FlutterOpenGLRendererConfig);
       config.open_gl.gl_proc_resolver = fl_engine_gl_proc_resolver;
       config.open_gl.make_current = fl_engine_gl_make_current;
