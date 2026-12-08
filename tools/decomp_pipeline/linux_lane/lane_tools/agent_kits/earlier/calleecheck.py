# calleecheck.py <OBJCHECK.tsv...>: each referenced callee against the landed row at its address (Leaf line, else the defined name)
import re,glob,os,sys
W=os.environ["S"]+"/w23/wt_DEF4"
leaf={}; src={}
for f in glob.glob(W+"/rebuild/src/compiled/**/*.cpp",recursive=True):
    m=re.search(r"_([0-9a-f]{8})\.cpp$",f)
    if not m: continue
    t=open(f,errors="replace").read(); src[m.group(1)]=f
    for l in re.findall(r"^// Leaf: (\S+)",t,re.M): leaf.setdefault(m.group(1),set()).add(l)
seen=set()
for p in sys.argv[1:]:
    for m in re.finditer(r"([^\s=]+)->0x([0-9A-F]{8}):(\S+)",open(p).read()):
        s,t,st=m.group(1),m.group(2).lower(),m.group(3)
        if (s,t) in seen: continue
        seen.add((s,t)); L=leaf.get(t)
        if t not in src: print("NOLANDED",t,s,st)
        elif L is None: print("NOLEAF  ",t,s,st,os.path.basename(src[t]))
        elif s in L or any(s.startswith(x) for x in L): print("OK      ",t,s[:70],st)
        else: print("MISMATCH",t,s,"landed:",",".join(L),st)
