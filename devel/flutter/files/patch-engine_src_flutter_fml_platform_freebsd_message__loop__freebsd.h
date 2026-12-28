[fml] Add a message loop with kqueue for FreeBSD

--- engine/src/flutter/fml/platform/freebsd/message_loop_freebsd.h.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/fml/platform/freebsd/message_loop_freebsd.h
@@ -0,0 +1,41 @@
+// Copyright 2013 The Flutter Authors. All rights reserved.
+// Use of this source code is governed by a BSD-style license that can be
+// found in the LICENSE file.
+
+#ifndef FLUTTER_FML_PLATFORM_FREEBSD_MESSAGE_LOOP_FREEBSD_H_
+#define FLUTTER_FML_PLATFORM_FREEBSD_MESSAGE_LOOP_FREEBSD_H_
+
+#include "flutter/fml/macros.h"
+#include "flutter/fml/message_loop_impl.h"
+#include "flutter/fml/unique_fd.h"
+
+namespace fml {
+
+/// A message loop that waits on a timerfd(2) with kqueue(2).
+class MessageLoopFreeBSD : public MessageLoopImpl {
+ private:
+  fml::UniqueFD kqueue_fd_;
+  fml::UniqueFD timer_fd_;
+  bool running_ = false;
+
+  MessageLoopFreeBSD();
+
+  ~MessageLoopFreeBSD() override;
+
+  // |fml::MessageLoopImpl|
+  void Run() override;
+
+  // |fml::MessageLoopImpl|
+  void Terminate() override;
+
+  // |fml::MessageLoopImpl|
+  void WakeUp(fml::TimePoint time_point) override;
+
+  FML_FRIEND_MAKE_REF_COUNTED(MessageLoopFreeBSD);
+  FML_FRIEND_REF_COUNTED_THREAD_SAFE(MessageLoopFreeBSD);
+  FML_DISALLOW_COPY_AND_ASSIGN(MessageLoopFreeBSD);
+};
+
+}  // namespace fml
+
+#endif  // FLUTTER_FML_PLATFORM_FREEBSD_MESSAGE_LOOP_FREEBSD_H_
