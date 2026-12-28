Move the ProcessSignal translation into a header

--- engine/src/flutter/third_party/dart/runtime/bin/process_macos.cc.orig	2026-12-15 08:00:34 UTC
+++ engine/src/flutter/third_party/dart/runtime/bin/process_macos.cc
@@ -23,6 +23,7 @@
 #include "bin/fdutils.h"
 #include "bin/lockers.h"
 #include "bin/namespace.h"
+#include "bin/process_signal_map.h"
 #include "bin/thread.h"
 #include "platform/syslog.h"
 
@@ -634,70 +635,6 @@ int Process::Exec(Namespace* namespc,
 #endif
 }
 
-static int SignalMap(intptr_t id) {
-  switch (static_cast<ProcessSignals>(id)) {
-    case kSighup:
-      return SIGHUP;
-    case kSigint:
-      return SIGINT;
-    case kSigquit:
-      return SIGQUIT;
-    case kSigill:
-      return SIGILL;
-    case kSigtrap:
-      return SIGTRAP;
-    case kSigabrt:
-      return SIGABRT;
-    case kSigbus:
-      return SIGBUS;
-    case kSigfpe:
-      return SIGFPE;
-    case kSigkill:
-      return SIGKILL;
-    case kSigusr1:
-      return SIGUSR1;
-    case kSigsegv:
-      return SIGSEGV;
-    case kSigusr2:
-      return SIGUSR2;
-    case kSigpipe:
-      return SIGPIPE;
-    case kSigalrm:
-      return SIGALRM;
-    case kSigterm:
-      return SIGTERM;
-    case kSigchld:
-      return SIGCHLD;
-    case kSigcont:
-      return SIGCONT;
-    case kSigstop:
-      return SIGSTOP;
-    case kSigtstp:
-      return SIGTSTP;
-    case kSigttin:
-      return SIGTTIN;
-    case kSigttou:
-      return SIGTTOU;
-    case kSigurg:
-      return SIGURG;
-    case kSigxcpu:
-      return SIGXCPU;
-    case kSigxfsz:
-      return SIGXFSZ;
-    case kSigvtalrm:
-      return SIGVTALRM;
-    case kSigprof:
-      return SIGPROF;
-    case kSigwinch:
-      return SIGWINCH;
-    case kSigpoll:
-      return -1;
-    case kSigsys:
-      return SIGSYS;
-  }
-  return -1;
-}
-
 bool Process::Kill(intptr_t id, int signal) {
 #if defined(DART_HOST_OS_IOS)
   return false;
