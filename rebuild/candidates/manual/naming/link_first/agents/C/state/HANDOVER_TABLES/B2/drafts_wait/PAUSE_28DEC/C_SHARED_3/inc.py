"""inc.py FILE INCDIR: includes that no file answers (all branches)"""
import re,os,sys
I=sys.argv[2]; S=set(); Q=[(sys.argv[1],os.path.dirname(sys.argv[1]))]
while Q:
    f,d=Q.pop()
    if f in S: continue
    S.add(f)
    for m in re.finditer(r'^[ \t]*#[ \t]*include[ \t]*["<]([^">]+)[">]',open(f,errors='replace').read(),re.M):
        for c in (os.path.join(d,m[1]),os.path.join(I,m[1])):
            if os.path.exists(c): Q.append((os.path.realpath(c),os.path.dirname(c))); break
        else: print(os.path.basename(f),'->',m[1])
