"""gsize.py KIT [SYMBOL] : size of the copy of SYMBOL (default ??_GCAnimFilterBase) in every trial object of a kit"""
import sys,glob,subprocess,re,collections
K=sys.argv[1]; Y=sys.argv[2] if len(sys.argv)>2 else '??_GCAnimFilterBase@@UAEPAXI@Z'; d=collections.defaultdict(list)
for o in sorted(glob.glob('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/%s/e/*.obj'%K)):
    b=open(o,'rb').read()
    if Y.encode() not in b: continue
    import struct
    n,sp,ns=struct.unpack_from('<2xH4xII',b); st=sp+18*ns
    for i in range(ns):
        q=b[sp+18*i:sp+18*i+18]
        if q[:4]!=b'\0\0\0\0': continue
        p=st+struct.unpack_from('<I',q,4)[0]; e=b.index(b'\0',p); s=struct.unpack_from('<h',q,12)[0]
        if b[p:e]==Y.encode(): d[struct.unpack_from('<I',b,20+40*(s-1)+16)[0] if s>0 else 'undef'].append(o[-12:-4])
for k,v in d.items(): print(k,len(v),*(v if len(v)<12 else v[:6]+['..']))
