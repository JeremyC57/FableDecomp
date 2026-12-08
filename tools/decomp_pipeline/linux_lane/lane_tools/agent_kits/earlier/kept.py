# kept.py <linkdir> <symbol>: the body the link kept for <symbol> (from t.map), disassembled from t.dll up to its first ret
import sys,subprocess
d,sym=sys.argv[1],sys.argv[2]
a=[l.split() for l in open(d+"/t.map") if " "+sym+" " in l][0]
va=int(a[2],16); obj=a[-1]
out=subprocess.run(["objdump","-d","-M","intel","--no-show-raw-insn",f"--start-address={va:#x}",f"--stop-address={va+0x60:#x}",d+"/t.dll"],capture_output=True,text=True).stdout
ins=[]
for l in out.splitlines():
    p=l.split("\t")
    if len(p)>=2 and p[0].strip().endswith(":"):
        ins.append((int(p[0].strip()[:-1],16)," ".join(p[1].split())))
        if p[1].startswith("ret"): break
n=ins[-1][0]-va+(3 if ins[-1][1].startswith("ret ") else 1)
print(f"kept from {obj}: {len(ins)} insns, {n} bytes")
for x,i in ins: print(f"  {x-va:#04x} {i}")
