[linux] Compile with GLib 2.90 and Pango 1.58

--- engine/src/flutter/shell/platform/linux/fl_view_accessible.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_view_accessible.cc
@@ -2,6 +2,10 @@
 // Use of this source code is governed by a BSD-style license that can be
 // found in the LICENSE file.
 
+// The headers of GLib include some of C++, which must not be in the
+// extern "C" block below.
+#include <glib-object.h>
+
 // Workaround missing C code compatibility in ATK header.
 // Fixed in https://gitlab.gnome.org/GNOME/at-spi2-core/-/merge_requests/219
 extern "C" {
