# autocfg.py <Class> [header rel]: find the polymorphic class branch, the macros it needs, and which of Alloc/ctor/T/C/G it lacks.
# Prints: REQ <macros...> | MISSING <flags> | FORBID <macros> | NOTE ...
import sys,os,re
S=os.environ["S"]; W=S+"/w23/wt_DEF32"; A=S+"/w23/agentDEF32"
cq=sys.argv[1]; c=cq.split("::")[-1]
rel=sys.argv[2] if len(sys.argv)>2 else f"engine/{c}.h"
p=f"{A}/HEADERS/{rel}" if os.path.exists(f"{A}/HEADERS/{rel}") else f"{W}/rebuild/include/{rel}"
L=open(p,errors="replace").read().split("\n")
stack=[]  # list of [text, negated]
def conds():
    req=set(); forb=set(); manual=[]
    for t,neg in stack:
        m=re.match(r"#\s*ifdef\s+(\w+)",t) or re.match(r"#\s*if\s+defined\s*\(\s*(\w+)\s*\)\s*$",t)
        n=re.match(r"#\s*ifndef\s+(\w+)",t)
        if m: (forb if neg else req).add(m.group(1))
        elif n:
            if n.group(1).endswith("_H"): continue
            (req if neg else forb).add(n.group(1))
        else: manual.append(("!" if neg else "")+t)
    return req,forb,manual
classes=[]; cur=None
for i,l in enumerate(L):
    s=l.strip()
    if re.match(r"#\s*if",s): stack.append([s,False])
    elif re.match(r"#\s*elif",s): stack[-1]=[s,False]
    elif re.match(r"#\s*else",s): stack[-1][1]=not stack[-1][1]
    elif re.match(r"#\s*endif",s): stack.pop() if stack else None
    if cur is None and re.match(r"class\s+"+c+r"\s*:\s*public\b",s):
        cur={"line":i+1,"ctx":conds(),"depth":len(stack),"mem":{}}
        if "};" in s: cur["end"]=i+1; classes.append(cur); 
        body=s
    elif cur is not None:
        if s.startswith("};") and len(stack)==cur["depth"]:
            cur["end"]=i+1; classes.append(cur); cur=None; continue
        inner=[t for t,neg in stack[cur["depth"]:]]
        innerneg=[neg for t,neg in stack[cur["depth"]:]]
        for k,rx in (("ctor",r"^(public:\s*|private:\s*)?"+c+r"\s*\(\s*(void)?\s*\)\s*;"),("alloc",r"\bAlloc\s*\("),("T",r"virtual[^;]*\bTransfer\s*\("),("C",r"virtual[^;]*\bCopy\s*\("),("G",r"virtual[^;]*\bGetSizeofClass\s*\(")):
            if re.search(rx,s) and not s.startswith("//"):
                cur["mem"].setdefault(k,[]).append((inner,innerneg))
    if cur is not None and cur.get("end"): classes.append(cur); cur=None
if not classes: print("NOTE no polymorphic class found in",rel); sys.exit(1)
cl=classes[0]
req,forb,manual=cl["ctx"]
missing=[]
for k in ("alloc","ctor","T","C","G"):
    occ=cl["mem"].get(k)
    if not occ: missing.append(k); continue
    # prefer an occurrence with only positive ifdefs
    best=None
    for inner,neg in occ:
        if any(neg): continue
        ms=[]; ok=True
        for t in inner:
            m=re.match(r"#\s*ifdef\s+(\w+)",t) or re.match(r"#\s*if\s+defined\s*\(\s*(\w+)\s*\)\s*$",t)
            if m: ms.append(m.group(1))
            else: ok=False
        if ok and (best is None or len(ms)<len(best)): best=ms
    if best is None: print("NOTE",k,"only under complex/negated conditions",occ); missing.append(k+"?")
    else: req|=set(best)
print("CLASSLINE",cl["line"],"of",len(classes),"polymorphic class blocks; header",rel)
print("REQ"," ".join(sorted(req)))
print("FORBID"," ".join(sorted(forb)))
print("MISSING",",".join(missing))
if manual: print("NOTE manual conditions:",manual)
