# disdiff.py KDIR ADDR SYMBOLPREFIX [LEN]: side by side mnemonics of the object's function and retail (relocated operands shown as 0)
import sys,struct,difflib,re; from capstone import *
sys.path.insert(0,'LANEROOT/p9_b7/krw/toolpatch/new/tools/decomp_pipeline/linux_lane/lane_tools/coordinator'); from objeq_rename import coff
K,A,S=sys.argv[1:4]; s,y=coff('LANEROOT/p9_b7/%s/g/%s/%s.obj'%(K,A,A)); q=[v for v in y.values() if v['name'].startswith(S) and v['sec']>0][0]; sec=s[q['sec']-1]; raw=bytes(sec.get('raw') or sec.get('data')); off=q.get('val',0) or 0
L=int(sys.argv[4]) if len(sys.argv)>4 else len(raw); d=open('/opt/fable_retail/Fable.exe','rb').read(); a=int(A,16); R=d[a-0x401000+0x1000:][:L]
m=Cs(CS_ARCH_X86,CS_MODE_32); f=lambda b:[(i.address,i.mnemonic+' '+i.op_str) for i in m.disasm(b,0)]
N=lambda t: re.sub(r'^(j\w+|call) .*',r'\1',t); X=f(raw); Y=f(R); a1=[N(t) for _,t in X]; b1=[N(t) for _,t in Y]
for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,a1,b1,autojunk=False).get_opcodes():
    if t!='equal':
        print('@%x/%x'%(X[min(i1,len(X)-1)][0],Y[min(j1,len(Y)-1)][0])); [print('  obj ',X[i][1]) for i in range(i1,i2)]; [print('  ret ',Y[j][1]) for j in range(j1,j2)]
