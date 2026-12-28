Support FreeBSD as a variant of Linux

--- engine/src/flutter/third_party/angle/src/common/SimpleMutex.h.orig	2026-09-25 17:54:43 UTC
+++ engine/src/flutter/third_party/angle/src/common/SimpleMutex.h
@@ -32,7 +32,8 @@
 // - Windows 8+
 //
 // There is no TSAN support for futex currently, so it is disabled in that case
-#if !defined(ANGLE_WITH_TSAN)
+// and on FreeBSD, whose _umtx_op(2) has another interface.
+#if !defined(ANGLE_WITH_TSAN) && !defined(__FreeBSD__)
 #    if defined(ANGLE_PLATFORM_LINUX) || defined(ANGLE_PLATFORM_ANDROID)
 // Linux has had futexes for a very long time.  Assume support.
 #        define ANGLE_USE_FUTEX 1
@@ -42,7 +43,7 @@
 // Assume support.
 #        define ANGLE_USE_FUTEX 1
 #    endif  // defined(ANGLE_PLATFORM_LINUX) || defined(ANGLE_PLATFORM_ANDROID)
-#endif      // !defined(ANGLE_WITH_TSAN)
+#endif      // !defined(ANGLE_WITH_TSAN) && !defined(__FreeBSD__)
 
 namespace angle
 {
