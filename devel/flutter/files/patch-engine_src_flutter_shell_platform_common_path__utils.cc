[embedder] Find the executable on FreeBSD

--- engine/src/flutter/shell/platform/common/path_utils.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/common/path_utils.cc
@@ -9,6 +9,11 @@
 #elif defined(__linux__)
 #include <linux/limits.h>
 #include <unistd.h>
+#elif defined(__FreeBSD__)
+#include <sys/types.h>
+
+#include <limits.h>
+#include <sys/sysctl.h>
 #endif
 
 namespace flutter {
@@ -29,6 +34,16 @@ std::filesystem::path GetExecutableDirectory() {
   }
   std::filesystem::path executable_path(std::string(buffer, length));
   return executable_path.remove_filename();
+#elif defined(__FreeBSD__)
+  const int mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
+  char buffer[PATH_MAX];
+  size_t length = sizeof(buffer);
+  if (sysctl(mib, 4, buffer, &length, nullptr, 0) != 0 || length == 0) {
+    return std::filesystem::path();
+  }
+  // The length includes the terminating null.
+  std::filesystem::path executable_path(std::string(buffer, length - 1));
+  return executable_path.remove_filename();
 #else
   return std::filesystem::path();
 #endif
