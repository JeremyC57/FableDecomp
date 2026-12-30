"""why.py: reasons for the places of ctl.log that no test notices. Each place is judged by its own instruction and the ones round it; a place without a rule stays open. Hand-written reasons: miss_hand.tsv"""
import sys,re,os
B='SCRATCH/lanes/CD2/x24/'
from capstone import *; from capstone.x86 import *; import struct
s=open(B+'ctlx.py').read(); exec(s[s.index('def find('):s.index('def run(')])
md=Cs(CS_ARCH_X86,CS_MODE_32); NM=dict(l.rstrip('\n').split('\t') for l in open(B+'names.tsv')); H={}
for l in open(B+'miss_hand.tsv') if os.path.exists(B+'miss_hand.tsv') else ():
    q=l.rstrip('\n').split('\t')
    for z in q[1].split(): H[q[0],z]=q[2]
def names(r):
    b=open(B+f'obj/n/{r}.obj','rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns; i=0; S={}; w=None
    while i<ns:
        x=b[sp+18*i:sp+18*i+18]; nm=(b[st+struct.unpack_from('<I',x,4)[0]:].split(b'\0')[0] if x[:4]==b'\0'*4 else x[:8].rstrip(b'\0')).decode('latin1'); v,sc,t,c,a=struct.unpack_from('<IhHBB',x,8); S[i]=nm
        if nm==NM[r] and sc>0: w=(sc,v)
        i+=1+a
    ro,rp,_,nr=struct.unpack_from('<IIIH',b,20+oh+40*(w[0]-1)+20); return {struct.unpack_from('<I',b,rp+10*k)[0]-w[1]:S[struct.unpack_from('<I',b,rp+10*k+4)[0]] for k in range(nr)}
C={}
def rule(r,a,say):
    if r not in C: c,_=find(open(B+f'obj/n/{r}.obj','rb').read(),NM[r]); I=list(md.disasm(bytes(c),0)); C[r]=(I,names(r))
    if r=='00f3d200': return 'the function counts in lists of its own and gives nothing back (a check of a debug build whose outcome Fable.exe throws away); nothing of it can be seen from outside'
    I,R=C[r]; k=max(j for j,i in enumerate(I) if i.address<=a); i=I[k]; tx=lambda j:f'{I[j].mnemonic} {I[j].op_str}' if 0<=j<len(I) else ''
    call=lambda j:R.get(I[j].address+1,'') if 0<=j<len(I) and I[j].mnemonic=='call' else ''
    p=[j for j in range(k-1,max(-1,k-9),-1) if 'LowerBound' in call(j)]
    if i.mnemonic=='cmp' and 'constant' in say and p: return "the thing's bit for the component is set, so the search has found its key; the key is compared once more"
    if p and i.mnemonic=='mov' and '+ 4]' in i.op_str and 'displacement' in say and p[0]==k-1: return "the end of the list; the thing's bit for the component is set, so the search does not reach it"
    if i.mnemonic=='push' and 'constant' in say:
        n=next((j for j in range(k+1,k+5) if I[j].mnemonic=='call'),None)
        if n and call(n) in('_malloc','??2@YAPAXI@Z'): return 'the size asked of `%s`: one byte more is given'%('malloc' if call(n)=='_malloc' else 'operator new')
    q=k-1
    while tx(q).startswith('pop '): q-=1
    if i.mnemonic in('je','jbe') and 'turned round' in say and re.match(r'(test|cmp) (e\w\w), (\2|e\w\w)$',tx(q)):
        n=next((j for j in range(k+1,k+4) if I[j].mnemonic=='call'),None)
        if n and call(n) in('_free','??3@YAXPAX@Z'): return 'a local array is not given back to the heap'
    if i.mnemonic=='shr' and i.op_str.endswith('0x1f'): return 'the sign bit of a length that is never negative'
    if i.mnemonic=='lea' and re.match(r'(e\w\w), \[\1\]$',i.op_str): return 'filling between two parts of the code that nothing runs'
O=[];n=o=0
for l in open(B+'ctl.log'):
    m=re.match(r'(\w{8}) NOT CAUGHT at (\+\w+) (.*)',l)
    if not m: continue
    n+=1; w=H.get((m[1],m[2])) or rule(m[1],int(m[2][1:],16),m[3])
    if w: O.append((m[1],m[2],m[3],w))
    else: o+=1; print('OPEN',m[1],m[2],m[3])
open(B+'miss.tsv','w').write('row\tplace\twhat was changed\twhy no test notices it\n'+''.join('\t'.join(x)+'\n' for x in O)); print(n,'not noticed;',n-o,'with a reason;',o,'open')
