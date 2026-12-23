"""objcmp.py OLD.obj NEW.obj : functions gained, lost and changed between two objects (disassembly with relocations)"""
import sys,subprocess,re
def f(o):
    t=subprocess.run(['llvm-objdump','-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout; r={}
    for b in re.split(r'\n(?=[0-9a-f]+ <)',t):
        m=re.match(r'[0-9a-f]+ <(.*)>:\n',b)
        if m: r[m[1]]=b[m.end():].split('\nDisassembly')[0].strip()
    return r
H,N=f(sys.argv[1]),f(sys.argv[2]); print('functions',len(H),len(N))
for n,x in (('gained',[x for x in N if x not in H]),('lost',[x for x in H if x not in N]),('changed',[x for x in N if x in H and N[x]!=H[x]])): print(n,len(x),[y[:130] for y in x])
