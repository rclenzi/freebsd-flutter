[linux] Do not wait for tasks that are already due

--- engine/src/flutter/shell/platform/linux/fl_task_runner.cc.orig	2026-12-18 23:50:26 UTC
+++ engine/src/flutter/shell/platform/linux/fl_task_runner.cc
@@ -179,7 +179,11 @@ void fl_task_runner_wait(FlTaskRunner* self, gint64 expiry_time) {
     expiry_time = task_expiry_time;
   }
 
-  g_cond_wait_until(&self->cond, &self->mutex, expiry_time);
+  // Tasks to run at once may have a time of zero, for which GLib waits forever
+  // on FreeBSD.
+  if (expiry_time > g_get_monotonic_time()) {
+    g_cond_wait_until(&self->cond, &self->mutex, expiry_time);
+  }
   fl_task_runner_process_expired_tasks_locked(self);
   fl_task_runner_tasks_did_change_locked(self);
 }
