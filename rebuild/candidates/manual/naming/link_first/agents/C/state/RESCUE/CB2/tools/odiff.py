# odiff.py OBJ_A OBJ_B MANGLED_PREFIX : instruction diff of one function (relocation names shown), A = head, B = draft
import subprocess,sys,re,difflib
def fn(o,p):
    t=subprocess.run(['llvm-objdump','-dr','--no-show-raw-insn',o],capture_output=True,text=True).stdout; out=[];on=0
    for l in t.split('\n'):
        m=re.match(r'^[0-9a-f]+ <(.*)>:',l)
        if m:
            n=m.group(1)
            if n.startswith(p): on=1; continue
            if not n.startswith('$'): on=0
            continue
        if on and l.strip():
            l=re.sub(r'^\s*[0-9a-f]+:\s*','',l); l=re.sub(r'<.*?>','',l) if 'REL32' not in l and 'DIR32' not in l else l
            l=re.sub(r'\b(j\w+)\s+0x[0-9a-f]+','\\1 L',l); out.append(re.sub(r'\s+',' ',l).strip())
    return out
a,b=fn(sys.argv[1],sys.argv[3]),fn(sys.argv[2],sys.argv[3])
print('lines',len(a),len(b))
for l in list(difflib.unified_diff(a,b,'head','draft',lineterm='',n=2))[:int(sys.argv[4]) if len(sys.argv)>4 else 80]: print(l[:170])
