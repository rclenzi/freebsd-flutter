Support FreeBSD as a variant of Linux

--- engine/src/flutter/third_party/angle/src/common/platform.h.orig	2026-09-25 17:54:43 UTC
+++ engine/src/flutter/third_party/angle/src/common/platform.h
@@ -20,10 +20,10 @@
 #elif defined(ANDROID) && !defined(ANGLE_ANDROID_DMA_BUF)
 #    define ANGLE_PLATFORM_ANDROID 1
 #    define ANGLE_PLATFORM_POSIX 1
-#elif defined(__linux__) || defined(EMSCRIPTEN)
+#elif defined(__linux__) || defined(EMSCRIPTEN) || defined(__FreeBSD__)
 #    define ANGLE_PLATFORM_LINUX 1
 #    define ANGLE_PLATFORM_POSIX 1
-#elif defined(__FreeBSD__) || defined(__OpenBSD__) || defined(__NetBSD__) ||              \
+#elif defined(__OpenBSD__) || defined(__NetBSD__) ||                                      \
     defined(__DragonFly__) || defined(__sun) || defined(__GLIBC__) || defined(__GNU__) || \
     defined(__QNX__) || defined(__Fuchsia__) || defined(__HAIKU__)
 #    define ANGLE_PLATFORM_POSIX 1
