Support FreeBSD

--- engine/src/flutter/third_party/swiftshader/src/Reactor/Debug.cpp.orig	2026-07-31 16:27:21 UTC
+++ engine/src/flutter/third_party/swiftshader/src/Reactor/Debug.cpp
@@ -46,7 +46,7 @@ namespace {
 
 bool IsUnderDebugger()
 {
-#if defined(PTRACE) && !defined(__APPLE__) && !defined(__MACH__)
+#if defined(PTRACE) && !defined(__APPLE__) && !defined(__MACH__) && !defined(__FreeBSD__)
 	static bool checked = false;
 	static bool res = false;
 
