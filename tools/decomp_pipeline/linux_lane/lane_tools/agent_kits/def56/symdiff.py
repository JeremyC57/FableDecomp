# symdiff.py <head.obj> <new.obj>: per function symbol (T/t) defined in either object, a symeq-style hash (normalised disasm +
# relocation targets); prints SAME count and every symbol that differs / is gained / is lost.
import sys,re,subprocess,hashlib
def funcs(o):
    out=subprocess.run(['llvm-objdump','-d','-r','--no-show-raw-insn',o],capture_output=True,text=True).stdout.splitlines()
    cur=None; body={}
    for l in out:
        m=re.match(r'^[0-9a-f]+ <(.*)>:$',l)
        if m: cur=m.group(1); body.setdefault(cur,[]); continue
        if cur is None or not l.strip() or l.startswith('Disassembly of section'): 
            if l.startswith('Disassembly of section'): cur=None
            continue
        if re.search(r'IMAGE_REL_I386',l): body[cur].append('R '+l.split()[-2]+' '+l.split()[-1]); continue
        body[cur].append(re.sub(r'0x[0-9a-f]+ <[^>]*>','<L>',re.sub(r'^\s*[0-9a-f]+:\s*','',l).strip()))
    return {k:hashlib.sha1("\n".join(v).encode()).hexdigest()[:12] for k,v in body.items()}
h,n=funcs(sys.argv[1]),funcs(sys.argv[2])
same=[k for k in h if k in n and h[k]==n[k]]
print(f"SAME {len(same)}")
for k in sorted(set(h)|set(n)):
    if k in h and k in n and h[k]!=n[k]: print(f"DIFF\t{h[k]}\t{n[k]}\t{k}")
    elif k not in n: print(f"LOST\t{h[k]}\t-\t{k}")
    elif k not in h: print(f"GAINED\t-\t{n[k]}\t{k}")
