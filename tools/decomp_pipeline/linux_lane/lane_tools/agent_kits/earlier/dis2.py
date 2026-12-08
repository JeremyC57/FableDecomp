# dis2.py <oracle.tsv> [addr...]: retail disassembly from an oracle_from_exe.py oracle (col 1 address, col 4 bytes)
import sys,subprocess,os,tempfile
A=os.environ["S"]+"/w23/agentDEF4"
want={a.lower() for a in sys.argv[2:]}
for l in list(open(sys.argv[1]))[1:]:
    q=l.rstrip("\n").split("\t")
    if want and q[0].lower() not in want: continue
    f=tempfile.NamedTemporaryFile(delete=False,suffix=".bin",dir=A+"/gen/tmp"); f.write(bytes.fromhex(q[3])); f.close()
    out=subprocess.run(["objdump","-D","-b","binary","-mi386","-Mintel","--adjust-vma=0x"+q[0],f.name],capture_output=True,text=True).stdout
    print("=== %s %s"%(q[0],q[1]))
    for x in out.splitlines()[7:]:
        p=x.split("\t"); print("  "+p[0].strip()+" "+(p[2] if len(p)>2 else ""))
    os.unlink(f.name)
