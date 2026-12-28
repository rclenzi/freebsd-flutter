build: build the engine on FreeBSD as a variant of Linux

--- engine/src/build/config/linux/pkg-config.py.orig	2026-12-18 23:50:26 UTC
+++ engine/src/build/config/linux/pkg-config.py
@@ -110,7 +110,7 @@ def main():
   # If this is run on non-Linux platforms, just return nothing and indicate
   # success. This allows us to "kind of emulate" a Linux build from other
   # platforms.
-  if "linux" not in sys.platform:
+  if not sys.platform.startswith(("linux", "freebsd")):
     print("[[],[],[],[],[]]")
     return 0
 
