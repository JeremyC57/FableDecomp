# apclass.py <objdir> <census_raw> <syms>: per defined ??_G copy, a normalized body (mnemonic+operands, reloc symbol names, no addresses);
# groups copies by body; prints group id, count, one body, members.
import sys,subprocess,re,collections,os
od,cr,sf=sys.argv[1:4]; syms=[l.strip() for l in open(sf) if l.strip()]
groups=collections.defaultdict(list)
for l in open(cr):
    q=l.rstrip("\n").split("\t")
    if len(q)<3 or not q[1].startswith("D:") or q[1]=="D:": continue
    o=os.path.join(od,os.path.basename(q[0])[:-4]+".obj")
    dis=subprocess.run(["objdump","-dr","--no-show-raw-insn","-M","intel",o],capture_output=True,text=True).stdout
    for i in q[1][2:].split(","):
        s=syms[int(i)]; body=[]; on=False
        for line in dis.splitlines():
            if line.endswith(">:"):
                on = ("<"+s+">:") in line; continue
            if on and line.strip():
                t=line.split("\t")
                if "\tR_386" in line or re.match(r"\s+[0-9a-f]+: (dir32|DISP32|IMAGE_REL)",line) or "dir32" in line or "DISP32" in line:
                    body.append("  reloc "+line.split()[-1]); continue
                if len(t)>=2:
                    ins=t[-1].strip(); ins=re.sub(r"\s+"," ",ins); ins=re.sub(r"^(call|j\w+) +[0-9a-f]+ <.*>$",r"\1",ins); ins=re.sub(r"<[^>]*>","",ins)
                    body.append(ins)
        groups["\n".join(body)].append(q[0].split("/")[-1][:-4].rsplit("_",1)[-1]+":"+s.split("@")[0][3:])
for gi,(b,m) in enumerate(sorted(groups.items(),key=lambda x:-len(x[1]))):
    print(f"## G{gi} copies={len(m)}"); print(b); print("members:"," ".join(sorted(m))); print()
