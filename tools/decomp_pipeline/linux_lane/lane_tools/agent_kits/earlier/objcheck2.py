# objcheck2.py <batch> [<lvw dir>]: per graded object: the leaf's relocations with the retail target at each offset (from the
# oracle bytes) checked against rebuild/oracles/reloc_bindings.tsv; other defined COMDAT/sections; .drectve contents.
import os,re,subprocess,sys,json,struct
S=os.environ["S"]; A=S+"/w23/agentDEF32"; W=S+"/w23/wt_DEF32"
b=sys.argv[1]; lvw=sys.argv[2] if len(sys.argv)>2 else f"{A}/lvw_{b}"
orc={}
for l in list(open(f"{S}/batch/DEF_{b}_oracle.tsv"))[1:]:
    q=l.rstrip("\n").split("\t"); orc[q[0].lower()]=bytes.fromhex(q[3])
bind={}
for l in open(W+"/rebuild/oracles/reloc_bindings.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>=2: bind.setdefault(q[0],set()).add(q[1].lower())
out=[]
for x in json.load(open(f"{A}/batches/{b}/payload.json"))["result"]["authored"]:
    a=x["address"]; o=f"{lvw}/{a[:2]}/{a[2:4]}/{a}/{a}.obj"
    if not os.path.exists(o): out.append(f"MISSING {a}"); continue
    d=subprocess.run(["objdump","-dr","--no-show-raw-insn",o],capture_output=True,text=True).stdout
    # find leaf function block
    blk=re.search(r"<"+re.escape(x["leaf"])+r"[^>]*>:\n(.*?)(?=\n[0-9a-f]+ <(?!\$)[^>]+>:\n|\nDisassembly of section|\Z)",d,re.S)
    if not blk:
        # leaf is a prefix match (e.g. ??0X@)
        m=[k for k in re.findall(r"<([^>+]+)>:\n",d) if k.startswith(x["leaf"])]
        blk=re.search(r"<"+re.escape(m[0])+r">:\n(.*?)(?=\n[0-9a-f]+ <(?!\$)[^>]+>:\n|\nDisassembly of section|\Z)",d,re.S) if m else None
    rb=orc.get(a,b""); base=int(a,16); notes=[]
    if blk:
        for m in re.finditer(r"^\s+([0-9a-f]+): (DISP32|dir32|REL32)\s+(\S+)",blk.group(1),re.M):
            off=int(m.group(1),16); kind=m.group(2); sym=m.group(3)
            if off+4>len(rb): notes.append(f"{sym}@+{off:x}:beyond-oracle"); continue
            v=struct.unpack_from("<i" if kind!="dir32" else "<I",rb,off)[0]
            tgt=(base+off+4+v)&0xffffffff if kind!="dir32" else v
            bt=bind.get(sym)
            st="BOUND-OK" if bt and f"{tgt:08x}" in bt else ("BOUND-MISMATCH(%s)"%",".join(sorted(bt)) if bt else "UNBOUND")
            notes.append(f"{sym}->0x{tgt:08X}:{st}")
    else: notes.append("LEAF-NOT-FOUND")
    t=subprocess.run(["objdump","-t",o],capture_output=True,text=True).stdout
    defined=sorted(set(m.group(1) for m in re.finditer(r"\(sec +[1-9]\d*\)\(fl 0x00\)\(ty +\w+\)\(scl +2\) \(nx \d+\) 0x[0-9a-f]+ (\S+)",t)))
    extra=[s for s in defined if s!=x["leaf"] and not s.startswith(x["leaf"])]
    h=subprocess.run(["objdump","-h",o],capture_output=True,text=True).stdout
    secs=sorted(set(re.findall(r"^\s+\d+ (\S+)",h,re.M)))
    dr=subprocess.run(["objdump","-s","-j",".drectve",o],capture_output=True,text=True).stdout
    drs=" ".join(re.findall(r"/DEFAULTLIB:\"?(\w+)",bytes.fromhex("".join(re.findall(r"^ [0-9a-f]{4} ((?:[0-9a-f]{8} ?){1,4})",dr,re.M)).replace(" ","")).decode("latin1")))
    out.append(f"{a}\t{x['leaf']}\trelocs={' '.join(notes) or '-'}\textra_defined={' '.join(extra) or '-'}\tsecs={','.join(secs)}\tdrectve={drs}")
open(f"{A}/batches/{b}/OBJCHECK.tsv","w").write("\n".join(out)+"\n"); print("\n".join(out))
