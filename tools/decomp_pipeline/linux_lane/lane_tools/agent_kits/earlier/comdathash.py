# comdathash.py <symbol> <obj>...: per object, sha1 of the COMDAT section that defines <symbol>: raw bytes + relocation list (offset, type, symbol)
import sys,subprocess,re,hashlib
sym=sys.argv[1]
for o in sys.argv[2:]:
    t=subprocess.run(["objdump","-t",o],capture_output=True,text=True).stdout
    m=[l for l in t.splitlines() if l.rstrip().endswith(" "+sym) and "(sec " in l and "(sec  0)" not in l and "(scl   2)" in l]
    if not m: print(o.split("/")[-1],"NOT DEFINED"); continue
    sec=int(re.search(r"\(sec\s+(\d+)\)",m[0]).group(1))
    h=subprocess.run(["objdump","-h",o],capture_output=True,text=True).stdout
    name=[l.split()[1] for l in h.splitlines() if re.match(r"\s+%d\s"%(sec-1),l)][0]
    raw=subprocess.run(["objdump","-s","-j",name,o],capture_output=True,text=True).stdout
    # several sections may share the name (.text): select by index via -d of the symbol instead
    d=subprocess.run(["objdump","-dr","--disassemble="+sym,o],capture_output=True,text=True).stdout
    body=[re.sub(r"\s+"," ",l.strip()) for l in d.splitlines() if re.match(r"\s+[0-9a-f]+:",l)]
    s="\n".join(body); print(o.split("/")[-1],"sec",sec,"lines",len(body),"sha1",hashlib.sha1(s.encode()).hexdigest()[:12])
