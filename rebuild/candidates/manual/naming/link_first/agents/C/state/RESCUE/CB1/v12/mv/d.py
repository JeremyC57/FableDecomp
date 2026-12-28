"""d.py: helpers. norm(obj,leaf) listing with names, cmp to HEAD's object (equal to Fable.exe)"""
import sys,os,re,struct,difflib,subprocess
S=os.environ['S']; L=os.environ['L']; sys.dont_write_bytecode=True; sys.path.insert(0,S+'/tmp1/mv'); os.chdir(sorted(__import__('glob').glob(L+'/v12/kt/head_*'))[-1])
import v; from v import allrun
V12=L+'/v12/mv/'; v.T=V12
import capstone; md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
def secs(o):
    b=open(o,'rb').read(); n=struct.unpack_from('<H',b,2)[0]; p,c=struct.unpack_from('<II',b,8); st=p+18*c; N={}; F={}; i=0
    while i<c:
        e=b[p+18*i:p+18*i+18]; nm=e[:8].rstrip(b'\0').decode('latin-1') if e[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0].decode('latin-1')
        N[i]=nm; s=struct.unpack('<h',e[12:14])[0]
        if s>0 and e[16] in(2,3) and e[14:16]==b' \0': F[nm]=s
        i+=1+e[17]
    r={}
    for nm,s in F.items():
        h=20+40*(s-1); sz,rd,rp=struct.unpack_from('<III',b,h+16); rn=struct.unpack_from('<H',b,h+32)[0]; R={}
        for k in range(rn):
            va,si,ty=struct.unpack_from('<IIH',b,rp+10*k); R[va]=N[si]
        r[nm]=(b[rd:rd+sz],R)
    return r
def norm(o,leaf):
    q=secs(o); k=leaf if leaf in q else next((x for x in q if x.startswith(leaf)),None)
    if not k: return None
    b,R=q[k]; out=[]
    for x in md.disasm(b,0):
        n=[z for p,z in R.items() if x.address<=p<x.address+x.size]; t=x.op_str
        if n: t=re.sub(r'0x[0-9a-f]+|\b0\b','',t)+' '+re.sub(r'\$SG\d+|\$L\d+','$','|'.join(n))[:70]
        if x.mnemonic[0]=='j' : t='.'
        out.append((x.mnemonic,t))
    return out,len(b),b,R
def mask(l): return [m+' '+re.sub(r'\[(esp|ebp)[^\]]*\]',r'[\1..]',t) for m,t in l]
def headobj(a):
    p=V12+'o/head/%s/x.obj'%a
    if not os.path.exists(p):
        import glob
        f=glob.glob('rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a))[0]
        ps=open('rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); m=re.search(r"Address = '%s'.*?\n    \}"%a,ps,re.S|re.I)[0]; fl=re.search(r"CompilerFlags = '([^']*)'",m)
        fl=[x for x in (fl[1].split() if fl else []) if x not in('/O2','/Oy','/W3')]; print('HEAD flags',a,fl)
        r=allrun([('head/'+a,open(f,encoding='latin-1').read(),fl,[])],1)[0][1]
        if isinstance(r,str): print(r)
    return p
def leafof(t): return re.search(r'(?m)^// Leaf: (\S+)',t)[1]
def cmp(a,o,leaf,n=0,show=True):
    H=norm(headobj(a),leaf); X=norm(o,leaf)
    if not X: return 'no own'
    eq=H[2]==X[2] and [re.sub(r'\$(SG|L)\d+','$',z) for z in H[3].values()]==[re.sub(r'\$(SG|L)\d+','$',z) for z in X[3].values()]
    A,B=mask(H[0]),mask(X[0]); d=[l for l in difflib.unified_diff(A,B,'retail','new',lineterm='',n=n)][2:]
    if show:
        for l in d: print('  ',l[:150])
    k=sum(1 for l in d if l[0] in '+-'); return '%s size %d/%d difflines %d'%('EQUAL' if eq else 'not',X[1],H[1],k)
