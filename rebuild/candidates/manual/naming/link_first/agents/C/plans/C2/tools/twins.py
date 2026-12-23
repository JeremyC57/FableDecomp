"""twins.py : every input entry whose standing name is a member that a container and its base share (~list/~_List_base, ~map/~set/~_Rb_tree, clear, erase, vector/_Vector_base dtors):
its retail body with call/jump targets made absolute, and every other place of .text with the same body (search by the leading bytes)."""
import json
from common import *
D=inp();dec={int(k):v for k,v in json.load(open(ME+'/tmp/decide.json')).items()};SF=selfs()
pat=re.compile(r'\?\?1\?\$(_List_base|list|_Rb_tree|_Rb_tree_base|map|set|multimap|multiset|_Vector_base|vector|deque|_Deque_base)@|\?(clear|erase)@\?\$(_List_base|list|_Rb_tree|map|set|multimap|multiset)@|\?\?0\?\$(_List_base|list|_Rb_tree|map|set|_Vector_base|vector)@')
import subprocess
def body(va):
    """instructions up to the first ret/jmp-out at the end, rel32 targets absolute"""
    open(ME+'/tmp/tw.bin','wb').write(rd(va,400));out=[]
    for l in subprocess.run(['objdump','-D','-b','binary','-mi386','--adjust-vma=0x%x'%va,ME+'/tmp/tw.bin'],capture_output=True,text=True).stdout.splitlines()[7:]:
        q=l.split('\t')
        if len(q)<3:continue
        ins=q[2].strip();a=int(q[0].strip()[:-1],16);m=re.match(r'(call|jmp|j\w+)\s+0x([0-9a-f]+)$',ins)
        if m:
            t=int(m.group(2),16);ins=m.group(1)+(' +%x'%(t-va) if va<=t<va+400 and m.group(1)!='call' else ' =%x'%t)
        if ins.startswith('int3') or ins=='nop' and out and out[-1].startswith('ret'):break
        out.append(ins)
        if ins.startswith('ret'):
            nx=rd(a+len(q[1].split()),1)
            if nx in(b'\xcc',b'\x90') or True:break
    return out,a-va+len(q[1].split())
T=exe()[0x1000:0xe30000];seen={}
for i in sorted(dec):
    n=dec[i];h=D[i]['addr']
    if not pat.search(n) or h in seen:continue
    b,sz=body(int(h,16));tw=[];k=rd(int(h,16),10);k=k.split(b'\xe8')[0] if b'\xe8' in k[:10] else k;p=0
    while len(k)>=4:
        p=T.find(k,p)
        if p<0:break
        va=0x401000+p;p+=1
        if va!=int(h,16):
            c,_=body(va)
            if c==b:tw.append(('%08x'%va,(SF.get('%08x'%va) or '-')[:110]))
    seen[h]=1;print('#%d %s %s size %d\n     twins: %s'%(i,h,n[:130],sz,[x for x in tw if '00cc' < x[0] < '00f4'] or 'none in the script range (%d elsewhere)'%len(tw)))
