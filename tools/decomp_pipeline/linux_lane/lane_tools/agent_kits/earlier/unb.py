# unb.py <obj>...: per object, undefined externals and their table state: BOUND(target,witnesses) / SELF(addr: a landed self, unbound) / NONE
import sys,subprocess,collections,os
W=os.environ["W"]; b=collections.defaultdict(list); selfs={}
for l in open(W+"/rebuild/oracles/reloc_bindings.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>=3: b[q[0]].append((q[1],q[2]))
for l in open(W+"/rebuild/oracles/self_symbols.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>=2: selfs.setdefault(q[1],q[0])
for e in os.environ.get("EXTRA","").split(","):
    if e: s,a=e.split("="); selfs[s]=a
for o in sys.argv[1:]:
    t=subprocess.run(["llvm-nm","-u",o],capture_output=True,text=True).stdout.split()
    for s in t:
        if s=="U": continue
        st="BOUND "+" ".join(f"{x}/w{y}" for x,y in b[s]) if s in b else ("SELF "+selfs[s] if s in selfs else "NONE")
        print(os.path.basename(o),st,s[:150])
