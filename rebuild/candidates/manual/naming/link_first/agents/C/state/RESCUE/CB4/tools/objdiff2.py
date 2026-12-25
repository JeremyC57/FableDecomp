"""objdiff2.py ROW SYMPART: masked instruction diff of q/ROW.h.obj against q/ROW.n.obj for the function whose name contains SYMPART"""
import subprocess,re,difflib,sys
L='/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/'
def g(x):
    t=subprocess.run(['objdump','-dr','-M','intel','--no-show-raw-insn',L+'q/%s.%s.obj'%(sys.argv[1],x)],capture_output=True,text=True).stdout.split('\n')
    o=[];on=False
    for l in t:
        m=re.match(r'^[0-9a-f]+ <(.*)>:',l)
        if m: on=on and m.group(1).startswith('$') or (sys.argv[2] in m.group(1) and not m.group(1).startswith('??')); continue
        if l.startswith('Disassembly'): on=False
        if not on or not l.strip(): continue
        m=re.search(r'(DISP32|REL32|dir32)\s+(\S+)',l)
        if m: o[-1]+=' '+m.group(2)[:34]; continue
        s=re.sub(r'^\s*[0-9a-f]+:\s*','',l).strip(); s=re.sub(r'\b[0-9a-f]+ <.*','T',s); o.append(s)
    return o
import os
if not os.path.exists(L+'q/%s.n.obj'%sys.argv[1]): sys.exit('no new object')
a,b=g('h'),g('n'); print(len(a),len(b))
for l in list(difflib.unified_diff(a,b,lineterm='',n=1))[:int(sys.argv[3]) if len(sys.argv)>3 else 110]: print(l[:80])
