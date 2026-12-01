"""wait_marker.py: block (inotify read, no sleep, no polling) until the landing marker is gone; prints MARKER_GONE."""
import ctypes, os, sys
M = "/tmp/claude-0/-home-user-FableDecomp/8989a85f-726f-4dd9-a21f-585f8882e0cf/scratchpad/LANDING_IN_PROGRESS"
libc = ctypes.CDLL("libc.so.6", use_errno=True)
fd = libc.inotify_init()
libc.inotify_add_watch(fd, os.path.dirname(M).encode(), 0x200 | 0x40)   # IN_DELETE | IN_MOVED_FROM
while os.path.exists(M):
    os.read(fd, 4096)
print("MARKER_GONE")
