# closure.py <root> <target-rel-path> <out>: over-approximate textual include closure. Every #include "s"/<s> in rebuild/include,
# rebuild/src/compiled, rebuild/tests (and rebuild/sdk, rebuild/runtime if present). An edge F->H exists if H's normalized path equals
# normpath(dir(F)/s) OR H's path ends with "/"+normpath(s) (any search dir). Prints every source/test whose closure reaches the target.
import os,re,sys,collections
root,tgt,out=sys.argv[1],sys.argv[2],sys.argv[3]; os.chdir(root)
inc=re.compile(r'^\s*#\s*include\s*["<]([^">]+)[">]',re.M)
files=[]
for d in sys.argv[4:] or ["rebuild"]:
    for dp,dn,fn in os.walk(d):
        for f in fn:
            if f.endswith((".h",".hpp",".cpp",".c",".inl",".cxx",".hh")): files.append(os.path.normpath(os.path.join(dp,f)))
fs=set(files); bysuf=collections.defaultdict(list)
for f in files:
    p=f.split("/")
    for i in range(len(p)): bysuf["/".join(p[i:])].append(f)
rev=collections.defaultdict(set); unres=0; nmacro=0
for f in files:
    try: t=open(f,encoding="latin1").read()
    except: continue
    for s in inc.findall(t):
        s=s.replace("\\","/")
        tg=set()
        r=os.path.normpath(os.path.join(os.path.dirname(f),s))
        if r in fs: tg.add(r)
        ns=os.path.normpath(s)
        if not ns.startswith(".."): tg.update(bysuf.get(ns,[]))
        else:
            # ../ include: also any file whose path ends with the part after the ../ chain (over-approx)
            tail=re.sub(r'^(\.\./)+','',s); tg.update(bysuf.get(os.path.normpath(tail),[]))
        for h in tg: rev[h].add(f)
seen={tgt}; q=[tgt]
while q:
    h=q.pop()
    for f in rev.get(h,()):
        if f not in seen: seen.add(f); q.append(f)
res=sorted(x for x in seen if x.startswith(("rebuild/src/compiled/","rebuild/tests/")) and x.endswith(".cpp"))
hdr=sorted(x for x in seen if not x.endswith(".cpp"))
open(out+".all","w").write("\n".join(sorted(seen))+"\n"); open(out,"w").write("\n".join(res)+"\n"); open(out+".headers","w").write("\n".join(hdr)+"\n")
print("files",len(files),"closure",len(seen),"cpp",len(res),"headers",len(hdr))
