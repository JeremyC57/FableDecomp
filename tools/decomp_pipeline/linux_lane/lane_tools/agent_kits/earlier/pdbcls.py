# pdbcls.py <types.txt> <class>... : from an llvm-pdbutil types dump, print each class's methods with attrs; ctor overloads with #args
import sys,re
txt=open(sys.argv[1],errors="replace").read()
recs={}
for m in re.finditer(r"^ *0x([0-9A-F]+) \| (LF_\w+) \[size = \d+\](.*?)(?=^ *0x[0-9A-F]+ \| LF_|\Z)",txt,re.M|re.S):
    recs[int(m.group(1),16)]=(m.group(2),m.group(3))
byname={}
for k,(t,b) in recs.items():
    if t in("LF_CLASS","LF_STRUCTURE"):
        n=re.match(r" `([^`]*)`",b)
        if n and "forward ref" not in b: byname.setdefault(n.group(1),[]).append(k)
def nargs(ti):
    t,b=recs.get(ti,("",""))
    m=re.search(r"# args = (\d+)",b); return int(m.group(1)) if m else -1
for cq in sys.argv[2:]:
    c=cq.split('::')[-1]
    for k in byname.get(cq,[]):
        b=recs[k][1]; fl=int(re.search(r"field list: 0x([0-9A-F]+)",b).group(1),16)
        size=re.search(r"sizeof (\d+)",b).group(1)
        out=[]
        fb=recs[fl][1]
        for m in re.finditer(r"- (LF_ONEMETHOD|LF_METHOD|LF_BCLASS) \[?(?:name = `([^`]*)`)?([^\n]*)\n(?: +type = 0x([0-9A-F]+)[^\n]*attrs = ([^\n]*))?",fb):
            kind,name,rest,ty,attrs=m.groups()
            if kind=="LF_BCLASS":
                bt=int(re.search(r"type = 0x([0-9A-F]+)",fb[m.start():m.start()+200]).group(1),16)
                out.append("base="+re.match(r" `([^`]*)`",recs[bt][1]).group(1)); continue
            if name in (c,"~"+c,"Transfer","Copy","GetSizeofClass","Alloc","operator="):
                if kind=="LF_METHOD":
                    ol=int(re.search(r"overload list = 0x([0-9A-F]+)",rest).group(1),16)
                    for mm in re.finditer(r"type = 0x([0-9A-F]+), vftable offset = [-\d]+, attrs = ([^\]]*)\]",recs[ol][1]):
                        out.append(f"{name}({nargs(int(mm.group(1),16))})[{mm.group(2)}]")
                else:
                    out.append(f"{name}({nargs(int(ty,16)) if ty else '?'})[{attrs}]")
        print(cq,"size="+size,"; ".join(out))
