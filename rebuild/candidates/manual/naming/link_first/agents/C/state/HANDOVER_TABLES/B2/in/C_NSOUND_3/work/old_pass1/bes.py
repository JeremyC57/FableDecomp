"""dis.py LANE ROW: own function of the lane's object beside Fable.exe"""
import sys,os; L='SCRATCH/lanes/CD2/'; sys.path[:0]=[L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/naming_batch',L+'tree/tools/decomp_pipeline/linux_lane/lane_tools/coordinator',L+'x5']
import decl_check as DC,fn,capstone,difflib
c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); N,r=sys.argv[1:3]; k=sys.argv[3] if len(sys.argv)>3 else 'n'; nm=dict(l.rstrip('\n').split('\t') for l in open(L+N+'/names.tsv'))[r]
s,y=DC.read(L+f'{N}/obj/v/{r}.obj'); K=DC._key(s); i=[K[q] for q in K if q[2]==nm][0]; b=bytes(s[i]['raw']); R={o:y[j]['name'] for o,j,_ in s[i]['rel']}
def D(b,a,R=None):
    o=[]
    for z in c.disasm(b,a):
        t=f'{z.mnemonic} {z.op_str}'
        if z.mnemonic[0]=='j' and z.op_str[:2]=='0x': t=f'{z.mnemonic} +{int(z.op_str,16)-a:x}'
        o.append((z.address-a,t,(R or {}).get(z.address-a+1) or (R or {}).get(z.address-a+2) or ''))
    return o
sz=int(sys.argv[4]) if len(sys.argv)>4 else len(b); e=D(bytes(fn.rd(int(r,16),sz)),int(r,16)); m=D(b,0,R)
for t,i1,i2,j1,j2 in difflib.SequenceMatcher(None,[x[1] for x in e],[x[1] for x in m],autojunk=False).get_opcodes():
    if t=='equal': print(f'   = {i2-i1} lines, to +{e[i2-1][0]:x} / +{m[j2-1][0]:x}'); continue
    for x in e[i1:i2]: print(f'  F +{x[0]:x} {x[1]}')
    for x in m[j1:j2]: print(f'  O +{x[0]:x} {x[1]} {x[2][:60]}')
