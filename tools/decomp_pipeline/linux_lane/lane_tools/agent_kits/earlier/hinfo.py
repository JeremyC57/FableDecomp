# hinfo.py <Class> [header rel]: print the #if context of the polymorphic class and of its ctor / Alloc / Transfer / Copy / GetSizeofClass declarations
import sys,os,re
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
c=sys.argv[1]; rel=sys.argv[2] if len(sys.argv)>2 else f"engine/{c}.h"
p=f"{A}/HEADERS/{rel}" if os.path.exists(f"{A}/HEADERS/{rel}") else f"{W}/rebuild/include/{rel}"
L=open(p,errors="replace").read().split("\n")
stack=[]; incls=None
for i,l in enumerate(L):
    s=l.strip()
    if re.match(r"#\s*if",s): stack.append(s)
    elif re.match(r"#\s*elif",s): stack[-1]=s
    elif re.match(r"#\s*else",s): stack[-1]="!("+stack[-1]+")"
    elif re.match(r"#\s*endif",s): stack.pop() if stack else None
    ctx=" & ".join(x for x in stack if not x.split()[-1].endswith("_H"))
    if re.match(r"(class|struct)\s+"+c+r"\b[^;]*$",s):
        incls=True; print(f"{i+1:4} CLASS [{ctx}] {s[:100]}")
    elif incls and s.startswith("};"): print(f"{i+1:4} END"); incls=False
    elif incls:
        for k,rx in (("CTOR",r"^(public:\s*)?"+c+r"\s*\(\s*(void)?\s*\)"),("ALLOC",r"\bAlloc\s*\("),("TRANSFER",r"\bTransfer\s*\("),("COPY",r"\bCopy\s*\("),("SIZEOF",r"\bGetSizeofClass\s*\("),("DTOR",r"~"+c)):
            if re.search(rx,s): print(f"{i+1:4} {k:8} [{ctx}] {s[:90]}")
