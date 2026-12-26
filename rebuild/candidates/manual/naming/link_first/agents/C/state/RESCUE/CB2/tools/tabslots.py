"""tabslots.py OBJ : every class table the object holds, slot by slot: name in the object, address in Fable.exe (from a landed table address given as NAME=ADDR), landed name there"""
import sys,struct,os
p=sys.argv[1]; want=dict(a.split('=') for a in sys.argv[2:])
S=os.environ['S']; E=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; o=pe+24+struct.unpack_from('<H',E,pe+20)[0]
sec=[struct.unpack_from('<IIII',E,o+40*i+8) for i in range(n)]
def dw(va):
    r=va-0x400000
    for vs,v,rs,ra in sec:
        if v<=r<v+rs: return struct.unpack_from('<I',E,ra+r-v)[0]
nm={l.split('\t')[0]:l.split('\t')[1] for l in open('rebuild/oracles/self_symbols.tsv') if '\t' in l}
sys.path.insert(0,S+'/wt_cb2_g/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit')
from harmless_copy import Obj
d=open(p,'rb').read(); ob=Obj(p)
for i,(name,v,sc,ty,cl) in sorted(ob.sym.items()):
    k=[a for a in want if name.startswith('??_7'+a+'@@6B')]
    if not k or sc<=0: continue
    h=ob.sec[sc-1]; va=int(want[k[0]],16); print('==',name,want[k[0]])
    for j in range(h[7]):
        off,si,t=struct.unpack_from('<IIH',d,h[5]+10*j); s=(off-v)//4
        if s<0: continue
        a=dw(va+4*s); q=nm.get('%08x'%a,'(no self name)'); g=ob.sym[si][0]
        print(s,'%08x'%a,g[:75],'' if g==q else '<> '+q[:75])
