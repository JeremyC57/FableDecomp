"""why.py [ROW..]: every place of ctl.log that no test noticed, with its neighbourhood and an automatic reading (what can still read the stack word before it is written again)"""
import re,sys
A=set(sys.argv[1:]);sys.argv=['x']
from ext import *
from capstone.x86 import *
LOG={}
for l in open(N+'ctl.log'):
    m=re.match(r'(\w{8}) size.*not noticed: (.*)',l)
    if m:LOG[m[1]]=(eval(m[2]) if m[2]!='none' else [],l)
HAND={}
try:
    for l in open(N+'why_hand.tsv'):
        q=l.rstrip('\n').split('\t')
        if len(q)>2:HAND[q[0],q[1]]=q[2]
except FileNotFoundError:pass
def load(r):
    o=N+'obj/n/%s.obj'%r;n=own_name(o,r)
    if r in('005c9a95','005cacb9','0066a1e0','008099b0'):o=N+'rt/%s.r.obj'%r;n=next(y[0] for y in syms(o) if y[2]>0 and re.sub('A0x[0-9a-f]{8}','A0x',y[0])==re.sub('A0x[0-9a-f]{8}','A0x',n))
    d,R=fn.fn(o,n);cs=Cs(CS_ARCH_X86,CS_MODE_32);cs.detail=True;m={a:b for a,b,c in R};I=[]
    for z in cs.disasm(bytes(d),0):I.append((z,next((m[q] for q in range(z.address,z.address+z.size) if q in m),'')))
    return I
DEP={}
def slot(z,i=None):
    for p in z.operands:
        if p.type==X86_OP_MEM and p.mem.base==X86_REG_ESP and p.mem.index==0 and i is not None and i in DEP:return p.mem.disp-DEP[i]-10**6,p.size
        if p.type==X86_OP_MEM and p.mem.base==X86_REG_EBP and p.mem.index==0:return p.mem.disp,p.size
def uses(I,k,s,stop=False):
    """what may touch the slot after instruction k: list of (index, kind) reached first"""
    ix={z.address:i for i,(z,_) in enumerate(I)};todo=[k+1];seen=set();out=[]
    while todo:
        i=todo.pop()
        if i in seen or i>=len(I):continue
        seen.add(i);z=I[i][0];q=slot(z,i)
        if q and q[0]<=s[0]<q[0]+max(q[1],1) or q and s[0]<=q[0]<s[0]+4:
            w=z.mnemonic in('mov','movss','fstp') and z.operands[0].type==X86_OP_MEM
            if w:
                if q[1]>=s[1]:continue
            else:
                out.append((i,z.mnemonic))
                if stop and z.mnemonic=='lea':out.pop();continue
                if z.mnemonic!='lea' and not(z.mnemonic in('and','or') and z.operands[0].type==X86_OP_MEM):pass
        if z.mnemonic.startswith('ret'):continue
        if z.mnemonic=='jmp' or z.mnemonic[0]=='j':
            if z.operands[0].type==X86_OP_IMM:
                t=z.operands[0].imm;todo.append(ix.get(t,10**9))
            else:out.append((i,'switch'))
            if z.mnemonic=='jmp':continue
        todo.append(i+1)
    return out
def auto(I,at,say):
    ix={z.address:i for i,(z,_) in enumerate(I)};k=ix[at];z=I[k][0]
    q=slot(z,k)
    if say.startswith('number') and z.mnemonic=='push':
        for y in range(k+1,min(k+6,len(I))):
            c=I[y][1]
            if I[y][0].mnemonic=='call':
                if 'ENullDef' in c:return 'NULLDEF'
                if 'bitset' in c:return 'KINDBIT'
                break
    if (say.startswith('store') or say.startswith('number') and z.mnemonic in('mov','and','or','test')) and q:
        u=uses(I,k,q)
        if not u:return 'DEAD the stack word is not read again before it gets a new value'
        if z.mnemonic in('mov','and','or') and {m for _,m in u}<={'test','or','and'}:return 'FLAG '+','.join('%x %s %s'%(I[i][0].address,m,I[i][0].op_str[-12:]) for i,m in u[:6])
        if not uses(I,k,q,True):return 'ANEW a call that gets the address of the word writes it before it is read again'
        return 'READ '+', '.join('%x %s'%(I[i][0].address,m) for i,m in sorted(u)[:5])
    if say.startswith('field'):
        c=[(i,I[i][1]) for i in range(max(0,k-12),k+1) if I[i][0].mnemonic=='call']
        if c and 'LowerBound' in c[-1][1]:return 'ENDOFMAP'
        if any('LowerBound' in y for _,y in I[k:k+8]):return 'BEFORE LowerBound'
    return '?'
if __name__=='__main__':
    n=0
    for r,(M,l) in LOG.items():
        if A and r not in A:continue
        if not M:continue
        I=load(r);DEP.clear()
        if any('esp + ' in z.op_str for z,_ in I):
            import espd;d_,b_=espd.depths(I,und);print('esp depth faults',b_[:3]) if b_ and b_!=[('ret',b_[0][1],-0)] else 0;DEP.update(d_)
        ix={z.address:i for i,(z,_) in enumerate(I)};print('=====',l[:l.index('| not')])
        for x in M:
            at,say=x[1:].split(' ',1);a=auto(I,int(at,16),say);h=HAND.get((r,at+' '+say.split()[0]))
            if A and '-s' not in A and (a[:4] in('DEAD','ANEW','FLAG','NULL','KIND') or a=='ENDOFMAP') and not h:continue
            print('  +%s %s  -> %s %s'%(at,say,a,'| HAND '+h if h else ''))
            if A and not h:
                k=ix[int(at,16)]
                for z,y in I[max(0,k-4):k+4]:print('        %s%x %s %s %s'%('>' if z.address==int(at,16) else ' ',z.address,z.mnemonic,z.op_str,y[:80]))
