"""unitcmp.py HEAD.obj NEW.obj : every function of the HEAD object must stand in the new object with the same bytes and the same relocations (place, type, name)"""
import subprocess,sys,re
def fn(p):
    d={}; cur=None
    for l in subprocess.run(['llvm-objdump','-dr','--no-show-raw-insn',p],capture_output=True,text=True).stdout.splitlines(): pass
    for l in subprocess.run(['llvm-objdump','-dr',p],capture_output=True,text=True).stdout.splitlines():
        m=re.match(r'[0-9a-f]+ <(.*)>:$',l)
        if m: cur=m[1]; d[cur]=[]; continue
        if l.startswith('Disassembly'): cur=None; continue
        if cur and l.strip():
            if 'IMAGE_REL' in l: d[cur].append(' '.join(re.sub(r'\$T\d+','$T',l).split()))
            else: d[cur].append(' '.join(l.split('\t')[0].split()))
    return d
h,n=fn(sys.argv[1]),fn(sys.argv[2]); bad=[k for k in h if h[k]!=n.get(k)]
print('functions at HEAD',len(h),'new',len(n),'different or missing',len(bad),bad[:5]); print('added:',[k for k in n if k not in h]); sys.exit(bool(bad))
