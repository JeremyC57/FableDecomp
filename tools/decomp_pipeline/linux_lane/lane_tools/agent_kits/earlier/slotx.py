# slotx.py <after_dir> <targets,comma> <obj>...: every emitted ??_7 slot whose retail target is one of <targets>: emitted symbol, target,
# class vs the AFTER tables (mkafter dir: self_symbols.tsv / reloc_bindings.tsv): SELF / BOUND / NEW (a derived add) / CONFLICT
import sys,subprocess,re,collections,os
W=os.environ["W"]; aft=sys.argv[1]; want=set(sys.argv[2].split(","))
rt=collections.defaultdict(dict)
for l in open(W+"/rebuild/manifest/rtti-vtables-full.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>3 and q[2].isdigit(): rt[q[1]][int(q[2])]=q[3]
selfs=collections.defaultdict(set); bind=collections.defaultdict(set); vt={}
for l in open(aft+"/self_symbols.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>1: selfs[q[0]].add(q[1])
for l in open(aft+"/reloc_bindings.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>1:
        bind[q[1]].add(q[0])
        if q[0].startswith("??_7"): vt[q[0]]=q[1]
for o in sys.argv[3:]:
    t=subprocess.run(["llvm-objdump","-t",o],capture_output=True,text=True).stdout; sec={}
    for l in t.splitlines():
        m=re.search(r"\(sec\s+(\d+)\).*\s(\?\?_7\S+)$",l)
        if m: sec[int(m.group(1))]=m.group(2)
    r=subprocess.run(["llvm-readobj","-r",o],capture_output=True,text=True).stdout; cur=None; slots=collections.defaultdict(dict)
    for l in r.splitlines():
        m=re.match(r"\s*Section \((\d+)\)",l)
        if m: cur=int(m.group(1)); continue
        m=re.match(r"\s*0x([0-9A-F]+) IMAGE_REL_I386_DIR32 (\S+)",l)
        if m and cur in sec: slots[sec[cur]][int(m.group(1),16)//4]=m.group(2)
    for v,s in slots.items():
        va=vt.get(v)
        if not va: print(os.path.basename(o),v[:50],"UNBOUND vftable"); continue
        for i,sym in sorted(s.items()):
            tg=rt[va].get(i,"?")
            if tg not in want: continue
            k="SELF" if sym in selfs[tg] else "BOUND" if sym in bind[tg] else "NEW" if not (selfs[tg]|bind[tg]) else "CONFLICT"
            print(f"{os.path.basename(o)}\t{v}\t{va}#{i}\t{tg}\t{k}\t{sym}")
