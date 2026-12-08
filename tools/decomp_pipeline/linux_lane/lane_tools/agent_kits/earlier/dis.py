# dis.py <addr...>: retail disassembly from the catalog bytes (rebuild/oracles/auto-re-candidates.tsv)
import sys,subprocess,os,tempfile
W=os.environ["S"]+"/w23/wt_DEF4"
want={a.lower() for a in sys.argv[1:]}
for l in open(W+"/rebuild/oracles/auto-re-candidates.tsv"):
    q=l.rstrip("\n").split("\t")
    if q[0].lower() in want:
        want.discard(q[0].lower())
        f=tempfile.NamedTemporaryFile(delete=False,suffix=".bin",dir=os.environ["S"]+"/w23/agentDEF4/gen/tmp"); f.write(bytes.fromhex(q[3])); f.close()
        out=subprocess.run(["objdump","-D","-b","binary","-mi386","--adjust-vma=0x"+q[0],f.name],capture_output=True,text=True).stdout
        print("=== %s %s %s"%(q[0],q[1],q[2]))
        for x in out.splitlines()[7:]:
            p=x.split("\t"); print("  "+p[0].strip()+" "+(p[2] if len(p)>2 else ""))
        os.unlink(f.name)
for a in want: print("=== %s NOT IN CATALOG"%a)
