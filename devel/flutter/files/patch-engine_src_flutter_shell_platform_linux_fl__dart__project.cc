[embedder] Find the executable on FreeBSD

--- engine/src/flutter/shell/platform/linux/fl_dart_project.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_dart_project.cc
@@ -4,8 +4,16 @@
 
 #include "flutter/shell/platform/linux/public/flutter_linux/fl_dart_project.h"
 
+#include <errno.h>
 #include <gmodule.h>
 
+#if defined(__FreeBSD__)
+#include <sys/types.h>
+
+#include <limits.h>
+#include <sys/sysctl.h>
+#endif
+
 struct _FlDartProject {
   GObject parent_instance;
 
@@ -23,6 +31,17 @@ G_DEFINE_TYPE(FlDartProject, fl_dart_project, G_TYPE_OBJECT)
 
 // Gets the directory the current executable is in.
 static gchar* get_executable_dir() {
+#if defined(__FreeBSD__)
+  // procfs(4) is not mounted by default.
+  const int mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
+  gchar exe_path[PATH_MAX];
+  size_t length = sizeof(exe_path);
+  if (sysctl(mib, 4, exe_path, &length, nullptr, 0) != 0) {
+    g_critical("Failed to determine location of executable: %s",
+               g_strerror(errno));
+    return nullptr;
+  }
+#else
   g_autoptr(GError) error = nullptr;
   g_autofree gchar* exe_path = g_file_read_link("/proc/self/exe", &error);
   if (exe_path == nullptr) {
@@ -30,6 +49,7 @@ static gchar* get_executable_dir() {
                error->message);
     return nullptr;
   }
+#endif
 
   return g_path_get_dirname(exe_path);
 }
