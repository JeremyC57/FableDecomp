# comsel.py <obj> [substr]: function COMDAT name -> selection (from llvm-readobj --symbols)
import sys,subprocess,re
out=subprocess.run(["llvm-readobj","--symbols",sys.argv[1]],capture_output=True,text=True).stdout
sel={}; cur=None; name=None; sec=None
for blk in out.split("Symbol {")[1:]:
    n=re.search(r"Name: (\S+)",blk).group(1); s=re.search(r"Section: \S+ \((\d+)\)",blk)
    s=s.group(1) if s else None
    m=re.search(r"Selection: (\w+)",blk)
    if m: sel[s]=m.group(1); continue
    if s in sel and n.startswith("?") and (len(sys.argv)<3 or sys.argv[2] in n): print(sel[s],n[:110])
