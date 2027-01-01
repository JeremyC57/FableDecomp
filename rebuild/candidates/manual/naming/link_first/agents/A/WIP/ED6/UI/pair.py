"""pair.py OBJ SYMPART ADDR [LEN]: Fable.exe's function at ADDR, then the copy in OBJ; one line each, calls and data by name"""
import os,sys,struct,re,capstone
S=os.environ['S']; A=sys.argv[:]; src=open(S+'/keep/ED6/cmp3.py').read(); sys.argv=['x']; exec(src[:src.index('\nimport re')])
E=open(next(p for p in (os.environ.get('FABLE_EXE') or '',S+'/Fable.exe',S+'/wine/Fable.exe') if p and os.path.exists(p)),'rb').read(); pe=struct.unpack_from('<I',E,0x3c)[0]; n=struct.unpack_from('<H',E,pe+6)[0]; op=struct.unpack_from('<H',E,pe+20)[0]
SEC=[struct.unpack_from('<IIII',E,pe+24+op+40*i+8) for i in range(n)]
def rd(va,n):
    r=va-0x400000
    for vs,v,rs,rp in SEC:
        if v<=r<v+rs: return E[rp+r-v:rp+r-v+n]
NM={}
for l in open(S+'/wt_ed2/rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.split('\t'); NM.setdefault(q[0],q[1][:70])
c=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32); va=int(A[3],16); ln=int(A[4],0) if len(A)>4 else 0
def show(L): print(' ; '.join(L))
o=[]; end=0
for i in c.disasm(rd(va,ln or 4000),va):
    t=i.op_str.replace('dword ptr ',''); m=re.search(r'0x[0-9a-f]{6,8}$',t)
    if i.mnemonic[0]=='j' or i.mnemonic=='call':
        if m:
            v=int(m[0],16)
            if i.mnemonic!='call' and va<=v<va+4000: t='+%x'%(v-va); end=max(end,v-va)
            else: t=m[0]+' '+NM.get('%08x'%v,'?')
    o.append('+%x %s %s'%(i.address-va,i.mnemonic,t))
    if not ln and i.mnemonic in('ret','jmp') and i.address-va>=end and (i.mnemonic=='ret' or not t.startswith('+')): break
import signal; signal.signal(signal.SIGPIPE,signal.SIG_DFL)
print('== Fable.exe',A[3],'%d bytes'%(i.address+i.size-va)); show(o)
F=funcs(A[1])
for k in F:
    if A[2] in k:
        s,b,R=F[k]; rel=dict(R); o=[]
        for i in c.disasm(bytes(b),0):
            t=i.op_str.replace('dword ptr ',''); r=next((x for x in rel if i.address<=x<i.address+i.size),None)
            if r is not None: t=(t if i.mnemonic!='call' else '')+' {'+rel[r][:80]+'}'
            elif i.mnemonic[0]=='j' and re.fullmatch(r'(0x)?[0-9a-f]+',t): t='+%x'%int(t,16)
            o.append('+%x %s %s'%(i.address,i.mnemonic,t))
        print('== copy',k[:120],len(b),'bytes'); show(o)
