Fix socket code build on FreeBSD

--- engine/src/flutter/third_party/dart/runtime/bin/socket_base_linux.h.orig	2026-12-15 08:00:34 UTC
+++ engine/src/flutter/third_party/dart/runtime/bin/socket_base_linux.h
@@ -11,6 +11,7 @@
 
 #include <arpa/inet.h>
 #include <netdb.h>
+#include <netinet/in.h>
 #include <sys/socket.h>
 #include <sys/un.h>
 
