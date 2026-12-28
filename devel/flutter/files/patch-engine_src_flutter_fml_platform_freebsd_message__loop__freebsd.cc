[fml] Add a message loop with kqueue for FreeBSD

--- engine/src/flutter/fml/platform/freebsd/message_loop_freebsd.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/fml/platform/freebsd/message_loop_freebsd.cc
@@ -0,0 +1,69 @@
+// Copyright 2013 The Flutter Authors. All rights reserved.
+// Use of this source code is governed by a BSD-style license that can be
+// found in the LICENSE file.
+
+#include "flutter/fml/platform/freebsd/message_loop_freebsd.h"
+
+#include <sys/types.h>
+
+#include <sys/event.h>
+#include <time.h>
+
+#include "flutter/fml/eintr_wrapper.h"
+#include "flutter/fml/logging.h"
+#include "flutter/fml/platform/linux/timerfd.h"
+
+namespace fml {
+
+MessageLoopFreeBSD::MessageLoopFreeBSD()
+    : kqueue_fd_(::kqueue()),
+      timer_fd_(::timerfd_create(CLOCK_MONOTONIC, TFD_NONBLOCK | TFD_CLOEXEC)) {
+  FML_CHECK(kqueue_fd_.is_valid());
+  FML_CHECK(timer_fd_.is_valid());
+
+  struct kevent change;
+  EV_SET(&change, timer_fd_.get(), EVFILT_READ, EV_ADD, 0, 0, nullptr);
+  int result = FML_HANDLE_EINTR(
+      ::kevent(kqueue_fd_.get(), &change, 1, nullptr, 0, nullptr));
+  FML_CHECK(result == 0);
+}
+
+// Closing the descriptors also removes the event registration.
+MessageLoopFreeBSD::~MessageLoopFreeBSD() = default;
+
+// |fml::MessageLoopImpl|
+void MessageLoopFreeBSD::Run() {
+  running_ = true;
+
+  while (running_) {
+    struct kevent event;
+    int count = FML_HANDLE_EINTR(
+        ::kevent(kqueue_fd_.get(), nullptr, 0, &event, 1, nullptr));
+
+    // There is no timeout and only one source, so anything other than one
+    // event without an error is fatal.
+    if (count != 1 || (event.flags & EV_ERROR) != 0) {
+      running_ = false;
+      continue;
+    }
+
+    if (TimerDrain(timer_fd_.get())) {
+      RunExpiredTasksNow();
+    }
+  }
+}
+
+// |fml::MessageLoopImpl|
+void MessageLoopFreeBSD::Terminate() {
+  running_ = false;
+  WakeUp(fml::TimePoint::Now());
+}
+
+// |fml::MessageLoopImpl|
+void MessageLoopFreeBSD::WakeUp(fml::TimePoint time_point) {
+  bool result = TimerRearm(timer_fd_.get(), time_point);
+  (void)result;
+  FML_DCHECK(result);
+}
+
+}  // namespace fml
