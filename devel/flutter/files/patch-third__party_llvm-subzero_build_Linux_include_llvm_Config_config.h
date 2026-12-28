Support FreeBSD

--- engine/src/flutter/third_party/swiftshader/third_party/llvm-subzero/build/Linux/include/llvm/Config/config.h.orig	2026-07-31 16:27:21 UTC
+++ engine/src/flutter/third_party/swiftshader/third_party/llvm-subzero/build/Linux/include/llvm/Config/config.h
@@ -5,7 +5,9 @@
 #include "llvm/Config/llvm-config.h"
 
 /* For detecting __GLIBC__ usage */
+#if !defined(__FreeBSD__)
 #include <features.h>
+#endif
 
 /* Bug report URL. */
 #define BUG_REPORT_URL "http://llvm.org/bugs/"
@@ -27,7 +29,11 @@
 
 /* Define to 1 if you have the declaration of `arc4random', and to 0 if you
    don't. */
+#if defined(__FreeBSD__)
+#define HAVE_DECL_ARC4RANDOM 1
+#else
 #define HAVE_DECL_ARC4RANDOM 0
+#endif
 
 /* Define to 1 if you have the declaration of `FE_ALL_EXCEPT', and to 0 if you
    don't. */
@@ -124,16 +130,22 @@
 #define HAVE_LINK_H 1
 
 /* Define to 1 if you have the `lseek64' function. */
+#if !defined(__FreeBSD__)
 #define HAVE_LSEEK64 1
+#endif
 
 /* Define to 1 if you have the <mach/mach.h> header file. */
 /* #undef HAVE_MACH_MACH_H */
 
 /* Define to 1 if you have the `mallctl' function. */
-/* #undef HAVE_MALLCTL */
+#if defined(__FreeBSD__)
+#define HAVE_MALLCTL 1
+#endif
 
 /* Define to 1 if you have the `mallinfo' function. */
+#if !defined(__FreeBSD__)
 #define HAVE_MALLINFO 1
+#endif
 
 /* Some projects using SwiftShader bypass cmake (eg Chromium via gn) */
 /* so we need to check glibc version for the new API to be safe */
@@ -142,7 +154,9 @@
 #endif
 
 /* Define to 1 if you have the <malloc.h> header file. */
+#if !defined(__FreeBSD__)
 #define HAVE_MALLOC_H 1
+#endif
 
 /* Define to 1 if you have the <malloc/malloc.h> header file. */
 /* #undef HAVE_MALLOC_MALLOC_H */
@@ -163,7 +177,9 @@
 /* #undef HAVE_NDIR_H */
 
 /* Define to 1 if you have the `posix_fallocate' function. */
+#if !defined(__FreeBSD__)
 #define HAVE_POSIX_FALLOCATE 1
+#endif
 
 /* Define to 1 if you have the `posix_spawn' function. */
 #define HAVE_POSIX_SPAWN 1
@@ -187,7 +203,9 @@
 #define HAVE_REALPATH 1
 
 /* Define to 1 if you have the `sbrk' function. */
+#if !defined(__FreeBSD__)
 #define HAVE_SBRK 1
+#endif
 
 /* Define to 1 if you have the `setenv' function. */
 #define HAVE_SETENV 1
