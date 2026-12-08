# relocdiff.py <headobj> <headleaf> <newobj> <newleaf>: relocation symbols of the leaf function, HEAD-only / new-only
import sys,subprocess,re
def rel(o,leaf):
    out=subprocess.run(['llvm-objdump','-d','-r',o,'--disassemble-symbols='+leaf],capture_output=True,text=True).stdout
    return {m.group(1) for m in re.finditer(r'IMAGE_REL_I386_\w+\s+(\S+)',out)}
h=rel(sys.argv[1],sys.argv[2]); n=rel(sys.argv[3],sys.argv[4])
for s in sorted(h-n): print('  HEAD-only',s)
for s in sorted(n-h): print('  NEW-only ',s)
print('  same',len(h&n))
