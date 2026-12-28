Support FreeBSD

--- engine/src/flutter/third_party/swiftshader/src/System/Linux/MemFd.cpp.orig	2026-07-31 16:27:21 UTC
+++ engine/src/flutter/third_party/swiftshader/src/System/Linux/MemFd.cpp
@@ -63,13 +63,16 @@ bool LinuxMemFd::allocate(const char *name, size_t size)
 {
 	close();
 
-#ifndef __NR_memfd_create
-	TRACE("memfd_create() not supported on this system!");
-	return false;
-#else
+#if defined(__FreeBSD__)
+	fd_ = memfd_create(name, MFD_CLOEXEC);
+#elif defined(__NR_memfd_create)
 	// In the event of no system call this returns -1 with errno set
 	// as ENOSYS.
 	fd_ = syscall(__NR_memfd_create, name, MFD_CLOEXEC);
+#else
+	TRACE("memfd_create() not supported on this system!");
+	return false;
+#endif
 	if(fd_ < 0)
 	{
 		TRACE("memfd_create() returned %d: %s", errno, strerror(errno));
@@ -82,7 +85,6 @@ bool LinuxMemFd::allocate(const char *name, size_t size)
 		close();
 		return false;
 	}
-#endif
 	return true;
 }
 
