[tool] Cache the iOS USB tools only on macOS

--- packages/flutter_tools/lib/src/flutter_cache.dart.orig	2026-12-18 23:50:26 UTC
+++ packages/flutter_tools/lib/src/flutter_cache.dart
@@ -47,8 +47,12 @@ class FlutterCache extends Cache {
     registerArtifact(MacOSFuchsiaSDKArtifacts(this, platform: platform));
     registerArtifact(FlutterRunnerSDKArtifacts(this, platform: platform));
     registerArtifact(FlutterRunnerDebugSymbols(this, platform: platform));
-    for (final String artifactName in IosUsbArtifacts.artifactNames) {
-      registerArtifact(IosUsbArtifacts(artifactName, this, platform: platform));
+    // Never up to date where they are not downloaded, which would write to the
+    // cache, possibly a read-only one, each time the tool runs.
+    if (platform.isMacOS) {
+      for (final String artifactName in IosUsbArtifacts.artifactNames) {
+        registerArtifact(IosUsbArtifacts(artifactName, this, platform: platform));
+      }
     }
     registerArtifact(FontSubsetArtifacts(this, platform: platform));
     registerArtifact(
