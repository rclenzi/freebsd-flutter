[fml] Add a message loop with kqueue for FreeBSD

--- engine/src/flutter/fml/platform/freebsd/paths_freebsd.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/fml/platform/freebsd/paths_freebsd.cc
@@ -0,0 +1,33 @@
+// Copyright 2013 The Flutter Authors. All rights reserved.
+// Use of this source code is governed by a BSD-style license that can be
+// found in the LICENSE file.
+
+#include "flutter/fml/paths.h"
+
+#include <sys/types.h>
+
+#include <limits.h>
+#include <sys/sysctl.h>
+
+namespace fml {
+namespace paths {
+
+std::pair<bool, std::string> GetExecutablePath() {
+  // procfs(4) is not mounted by default.
+  const int mib[] = {CTL_KERN, KERN_PROC, KERN_PROC_PATHNAME, -1};
+  char path[PATH_MAX];
+  size_t length = sizeof(path);
+  if (::sysctl(mib, 4, path, &length, nullptr, 0) != 0 || length == 0) {
+    return {false, ""};
+  }
+  // The length includes the terminating null.
+  return {true, std::string{path, length - 1}};
+}
+
+fml::UniqueFD GetCachesDirectory() {
+  // Unsupported on this platform.
+  return {};
+}
+
+}  // namespace paths
+}  // namespace fml
