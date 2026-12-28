[embedder] Find the executable on FreeBSD

--- engine/src/flutter/shell/platform/glfw/flutter_glfw.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/glfw/flutter_glfw.cc
@@ -238,7 +238,7 @@ static FlutterDesktopWindowControllerState* GetWindowController(
 static UniqueGLFWwindowPtr CreateShareWindowForWindow(GLFWwindow* window) {
   glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
   glfwWindowHint(GLFW_VISIBLE, GLFW_FALSE);
-#if defined(__linux__)
+#if defined(__linux__) || defined(__FreeBSD__)
   glfwWindowHint(GLFW_CONTEXT_CREATION_API, GLFW_EGL_CONTEXT_API);
   glfwWindowHint(GLFW_CLIENT_API, GLFW_OPENGL_ES_API);
   glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
@@ -866,7 +866,7 @@ FlutterDesktopWindowControllerRef FlutterDesktopCreateWindow(
   if (window_properties.prevent_resize) {
     glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
   }
-#if defined(__linux__)
+#if defined(__linux__) || defined(__FreeBSD__)
   glfwWindowHint(GLFW_CONTEXT_CREATION_API, GLFW_EGL_CONTEXT_API);
 #endif
   state->window = UniqueGLFWwindowPtr(
