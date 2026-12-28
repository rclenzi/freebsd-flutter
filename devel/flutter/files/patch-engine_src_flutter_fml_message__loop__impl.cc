[fml] Add a message loop with kqueue for FreeBSD

--- engine/src/flutter/fml/message_loop_impl.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/fml/message_loop_impl.cc
@@ -18,6 +18,8 @@
 #include "flutter/fml/platform/android/message_loop_android.h"
 #elif OS_FUCHSIA
 #include "flutter/fml/platform/fuchsia/message_loop_fuchsia.h"
+#elif FML_OS_FREEBSD
+#include "flutter/fml/platform/freebsd/message_loop_freebsd.h"
 #elif FML_OS_LINUX
 #include "flutter/fml/platform/linux/message_loop_linux.h"
 #elif FML_OS_WIN
@@ -33,6 +35,8 @@ fml::RefPtr<MessageLoopImpl> MessageLoopImpl::Create() {
   return fml::MakeRefCounted<MessageLoopAndroid>();
 #elif OS_FUCHSIA
   return fml::MakeRefCounted<MessageLoopFuchsia>();
+#elif FML_OS_FREEBSD
+  return fml::MakeRefCounted<MessageLoopFreeBSD>();
 #elif FML_OS_LINUX
   return fml::MakeRefCounted<MessageLoopLinux>();
 #elif FML_OS_WIN
