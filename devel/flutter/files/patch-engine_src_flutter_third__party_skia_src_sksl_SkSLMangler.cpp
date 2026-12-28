Do not read past the end of a name in the SkSL mangler

--- engine/src/flutter/third_party/skia/src/sksl/SkSLMangler.cpp.orig	2026-10-12 20:31:35 UTC
+++ engine/src/flutter/third_party/skia/src/sksl/SkSLMangler.cpp
@@ -30,13 +30,13 @@ std::string Mangler::uniqueName(std::string_view baseName, SymbolTable* symbolTa
     // prefix like "_123_x". Let's strip that prefix off to make the generated code easier to read.
     if (skstd::starts_with(baseName, '_')) {
         // Determine if we have a string of digits.
-        int offset = 1;
-        while (isdigit(baseName[offset])) {
+        size_t offset = 1;
+        while (offset < baseName.size() && isdigit(baseName[offset])) {
             ++offset;
         }
         // If we found digits, another underscore, and anything else, that's the mangler prefix.
         // Strip it off.
-        if (offset > 1 && baseName[offset] == '_' && baseName[offset + 1] != '\0') {
+        if (offset > 1 && offset + 1 < baseName.size() && baseName[offset] == '_') {
             baseName.remove_prefix(offset + 1);
         } else {
             // This name doesn't contain a mangler prefix, but it does start with an underscore.
