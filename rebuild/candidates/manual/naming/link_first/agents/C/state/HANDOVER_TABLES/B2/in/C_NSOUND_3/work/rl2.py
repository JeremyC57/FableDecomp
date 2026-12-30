"""rl2.py: rows of C_NSOUND_2 whose text there reads a header that this kit changes without a switch; rl.py and the comparison read the sources of the tree. Not needed once C_NSOUND_2 has landed"""
import re,os,glob
L='SCRATCH/lanes/CD2/'; I=L+'n3/t/rebuild/include/'; NS={'libpk/CSoundSystemOwner.h','libpk/CSoundEventGroup.h','libpk/PKCAutoFile.h'}; own=set(open(L+'n3/rows.txt').read().split())
inc=lambda t:re.findall(r'^\s*#\s*include\s*"([^"]+)"',t,re.M)
for f in sorted(glob.glob(L+'n2/src/*.cpp')):
    s=set(); q=inc(open(f).read())
    while q:
        h=q.pop(); p=I+h
        if h not in s: s.add(h); q+=inc(open(p,errors='replace').read()) if os.path.exists(p) else []
    if s&NS and os.path.basename(f)[:8] not in own: print(os.path.basename(f)[:8])
