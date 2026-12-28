[fml] Add a message loop with kqueue for FreeBSD

--- engine/src/flutter/fml/build_config.h.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/fml/build_config.h
@@ -43,7 +43,10 @@
 #elif defined(_WIN32)
 #define FML_OS_WIN 1
 #elif defined(__FreeBSD__)
+// FreeBSD is built as a variant of Linux, like in the Dart SDK.  Use
+// FML_OS_FREEBSD where the two differ.
 #define FML_OS_FREEBSD 1
+#define FML_OS_LINUX 1
 #elif defined(__OpenBSD__)
 #define FML_OS_OPENBSD 1
 #elif defined(__sun)
