# runreloc.py <run name> <addr> <leaf>: leaf relocations of the new object with their retail targets, against reloc_bindings.tsv
import sys,os,re,subprocess,struct
S=os.environ["S"]; A=S+"/w23/agentDEF4"; W=S+"/w23/wt_DEF4"
r,a,leaf=sys.argv[1:4]; K=f"{A}/runwork/{r}_work"
o=subprocess.run(["find",f"{K}/lvw_ev","-name",a+".obj"],capture_output=True,text=True).stdout.split()[0]
orc={l.split("\t")[0].lower():bytes.fromhex(l.rstrip("\n").split("\t")[3]) for l in list(open(f"{K}/head/oracle.tsv"))[1:]}[a]
bind=set()
for l in open(W+"/rebuild/oracles/reloc_bindings.tsv"):
    q=l.rstrip("\n").split("\t")
    if len(q)>=2: bind.add((q[0],q[1].lower()))
d=subprocess.run(["objdump","-dr","--no-show-raw-insn",o],capture_output=True,text=True).stdout
blk=re.search(r"<"+re.escape(leaf)+r"[^>]*>:\n(.*?)(?:\n\n|\Z)",d,re.S).group(1)
base=int(a,16)
for m in re.finditer(r"^\s+([0-9a-f]+): (dir32|DISP32)\s+(\S+)",blk,re.M):
    off=int(m.group(1),16); v=struct.unpack("<I",orc[off:off+4])[0]
    t=v if m.group(2)=="dir32" else (base+off+4+v)&0xffffffff
    print(f"{m.group(3)}\t{t:08x}\t{'BOUND' if (m.group(3),'%08x'%t) in bind else 'NOT_IN_TABLE'}")
