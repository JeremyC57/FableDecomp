#!/usr/bin/env python3
"""x.py click X Y | key NAME [...] | type TEXT : input on $DISPLAY through XTEST"""
import ctypes as C,sys,time
X=C.CDLL('libX11.so.6'); T=C.CDLL('libXtst.so.6'); X.XOpenDisplay.restype=C.c_void_p; X.XStringToKeysym.restype=C.c_ulong
d=C.c_void_p(X.XOpenDisplay(None)); assert d.value
def click(x,y):
    T.XTestFakeMotionEvent(d,-1,x,y,0); X.XSync(d,0); time.sleep(.3); T.XTestFakeButtonEvent(d,1,1,0); X.XSync(d,0); time.sleep(.15); T.XTestFakeButtonEvent(d,1,0,0); X.XSync(d,0)
def key(n):
    k=X.XKeysymToKeycode(d,C.c_ulong(X.XStringToKeysym(n.encode()))); T.XTestFakeKeyEvent(d,k,1,0); X.XSync(d,0); time.sleep(.5); T.XTestFakeKeyEvent(d,k,0,0); X.XSync(d,0); time.sleep(.2)
if sys.argv[1]=='click': click(int(sys.argv[2]),int(sys.argv[3]))
elif sys.argv[1]=='rel':   # rel DX DY [press]: small steps, the game reads relative motion
    x,y=int(sys.argv[2]),int(sys.argv[3]); n=max(abs(x),abs(y))//10 or 1
    for i in range(n): T.XTestFakeRelativeMotionEvent(d,x*(i+1)//n-x*i//n,y*(i+1)//n-y*i//n,0); X.XSync(d,0); time.sleep(.02)
    if len(sys.argv)>4: time.sleep(.6); T.XTestFakeButtonEvent(d,1,1,0); X.XSync(d,0); time.sleep(.5); T.XTestFakeButtonEvent(d,1,0,0); X.XSync(d,0)
elif sys.argv[1]=='hold':   # hold NAME SECONDS
    k=X.XKeysymToKeycode(d,C.c_ulong(X.XStringToKeysym(sys.argv[2].encode()))); T.XTestFakeKeyEvent(d,k,1,0); X.XSync(d,0); time.sleep(float(sys.argv[3])); T.XTestFakeKeyEvent(d,k,0,0); X.XSync(d,0)
else: [key(n) for n in sys.argv[2:]]
