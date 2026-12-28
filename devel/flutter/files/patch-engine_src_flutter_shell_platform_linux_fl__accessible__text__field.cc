[linux] Compile with GLib 2.90 and Pango 1.58

--- engine/src/flutter/shell/platform/linux/fl_accessible_text_field.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_accessible_text_field.cc
@@ -6,7 +6,10 @@
 #include "flutter/shell/platform/linux/public/flutter_linux/fl_standard_message_codec.h"
 #include "flutter/shell/platform/linux/public/flutter_linux/fl_value.h"
 
+// Pango defines this one since 1.58.
+#if !PANGO_VERSION_CHECK(1, 58, 0)
 G_DEFINE_AUTOPTR_CLEANUP_FUNC(PangoContext, g_object_unref)
+#endif
 // PangoLayout g_autoptr macro weren't added until 1.49.4. Add them manually.
 // https://gitlab.gnome.org/GNOME/pango/-/commit/0b84e14
 #if !PANGO_VERSION_CHECK(1, 49, 4)
