Support FreeBSD as a variant of Linux

--- engine/src/flutter/third_party/angle/src/common/system_utils_linux.cpp.orig	2026-09-25 17:54:43 UTC
+++ engine/src/flutter/third_party/angle/src/common/system_utils_linux.cpp
@@ -16,10 +16,34 @@
 #include <sys/types.h>
 #include <unistd.h>
 
+#if defined(__FreeBSD__)
+#    include <sys/sysctl.h>
+#endif
+
 #include <array>
 
+#if !defined(CLOCK_MONOTONIC_RAW)
+#    define CLOCK_MONOTONIC_RAW CLOCK_MONOTONIC
+#endif
+
 namespace angle
 {
+#if defined(__FreeBSD__)
+std::string GetExecutablePath()
+{
+    const int name[] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
+    char path[4096];
+    size_t length = sizeof(path);
+
+    // The length includes the terminating NUL.
+    if (sysctl(name, sizeof(name) / sizeof(name[0]), path, &length, nullptr, 0) != 0 ||
+        length == 0)
+    {
+        return "";
+    }
+    return std::string(path, length - 1);
+}
+#else
 std::string GetExecutablePath()
 {
     // We cannot use lstat to get the size of /proc/self/exe as it always returns 0
@@ -35,6 +59,7 @@ std::string GetExecutablePath()
     ANGLE_UNSAFE_TODO(path[result]) = '\0';
     return path;
 }
+#endif
 
 std::string GetExecutableDirectory()
 {
