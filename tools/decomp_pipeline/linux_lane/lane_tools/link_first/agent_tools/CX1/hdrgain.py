#!/usr/bin/env python3
# hdrgain.py KITDIR... : local class/struct definitions a kit source gains over HEAD whose name has a shared engine header (SHARED_HEADER_AVAILABLE policy)
import sys,re,glob,os
W='/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/wt_cx1'
def defs(s): return set(re.findall(r'(?:class|struct)\s+(\w+)\s*(?::[^;{]*)?\{',s))
for K in sys.argv[1:]:
    for f in sorted(glob.glob(K+'/src/*.cpp')):
        a=os.path.basename(f)[:8]; h=glob.glob(W+'/rebuild/src/compiled/*/*/*_%s.cpp'%a)
        if not h: continue
        new=defs(open(f,errors='replace').read()); old=defs(open(h[0],errors='replace').read())
        g=[n for n in new-old if os.path.exists(W+'/rebuild/include/engine/%s.h'%n) or glob.glob(W+'/rebuild/include/engine/*_%s.h'%n)]
        if g: print(os.path.basename(K),a,g)
