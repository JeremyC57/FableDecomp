"""20 random entries (seed 20261223): for each, one using row; every call/jump of the row's own retail bytes that lands on the entry's address is shown with its disassembly, and the bytes at the address itself"""
import json,random,subprocess
from common import *
sys.path.insert(0,ME+'/tools');import prove as P
D=inp();dec={int(k):v for k,v in json.load(open(ME+'/tmp/decide.json')).items()};random.seed(20261223);pdb=load_pdb()
def dis(va,n):
    open(ME+'/tmp/s.bin','wb').write(rd(va,n))
    return [re.sub(r'\s+',' ',l.split('\t',1)[1]) if 0 else l.strip() for l in subprocess.run(['objdump','-D','-b','binary','-mi386','--no-show-raw-insn','--adjust-vma=0x%x'%va,ME+'/tmp/s.bin'],capture_output=True,text=True).stdout.splitlines() if re.match(r'\s*[0-9a-f]+:',l)]
for i in sorted(random.sample(range(len(D)),20)):
    d=D[i];a=d['rows'].split()[0];h=int(d['addr'],16);A=None
    # size of the row: from the landed object if there is one
    sz=None
    for o in(ME+'/tmp/p/%s_o.obj'%a,S+'/research/C1/obj/head/%s.obj'%a):
        if os.path.exists(o):
            for f in P.coff(o)[0]:
                for v,n in f['ext']:
                    if n==own(a):sz=f['size'];break
            break
    L=dis(int(a,16),sz or 0x400);hit=[l for l in L if re.search(r'(call|jmp)\s+0x%x$'%h,l)]
    vt=[] if hit else [l for l in L if '$0x' in l][:3]
    print('#%d %s row %s size %s\n   used %s\n   stands %s pdb %s\n   retail hits: %s'%(i,d['addr'],a,sz,d['used'][:110],(dec.get(i)or'-')[:110],sorted(pdb.get(dec.get(i),[])),hit[:2] or ('NONE',vt)));print('   home:','; '.join(x.split('\t')[-1].strip() for x in dis(h,24)[:6]))
print('== second step: entries reached through a vtable: vtable stored by the row, slot 0, its call')
for i in(280,348,519,525,562,566,569,661,666,680,683,724,749):
    a=D[i]['rows'].split()[0];L=dis(int(a,16),145)
    vt=[int(m.group(1),16) for l in L for m in [re.search(r'movl\s+\$0x(1[23][0-9a-f]{5}),',l)] if m];vt=[v for v in vt if v not in(0x12c3224,0x1238c8c)]
    for v in vt[:1]:
        s=struct.unpack('<I',rd(v,4))[0];print('#%d row %s vtable %08x slot0 %08x :'%(i,a,v,s),' | '.join(x.split('\t')[-1] for x in dis(s,30)[:11]),'|',D[i]['used'][:50])
