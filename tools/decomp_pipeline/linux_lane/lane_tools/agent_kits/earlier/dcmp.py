# dcmp.py <obj> <symbol-substring> <retail start hex> <retail end hex>: mnemonic-level compare (operands normalised: branch / call targets dropped)
import sys,subprocess,re,os
obj,sym,s,e=sys.argv[1:5]
def norm(lines):
    out=[]
    for l in lines:
        p=l.split("\t")
        if len(p)<3: continue
        ins=p[2].strip() if len(p)>2 else ""
        ins=re.sub(r"\s+"," ",ins)
        m=ins.split(" ",1)
        if m[0] in("call","jmp") or m[0].startswith("j"): ins=m[0]
        ins=re.sub(r"<.*?>","",ins).strip()
        if ins in ("int3","nop") : continue
        out.append(ins)
    return out
d=subprocess.run(["objdump","-d","-M","intel",obj],capture_output=True,text=True).stdout
blk=[];on=False
for l in d.splitlines():
    if re.match(r"^[0-9a-f]+ <",l): on = sym in l and not blk
    elif on: blk.append(l)
r=subprocess.run(["objdump","-d","-M","intel",f"--start-address=0x{s}",f"--stop-address=0x{e}",os.environ["FABLE_EXE"]],capture_output=True,text=True).stdout.splitlines()
a=norm(blk); b=norm([l for l in r if re.match(r"^\s+[0-9a-f]+:",l)])
import difflib
diff=[x for x in difflib.unified_diff(b,a,"retail","ours",n=1,lineterm="")]
print(f"ours {len(a)} retail {len(b)} :", "SAME" if a==b else "DIFF")
for x in diff[:40]: print(x)
