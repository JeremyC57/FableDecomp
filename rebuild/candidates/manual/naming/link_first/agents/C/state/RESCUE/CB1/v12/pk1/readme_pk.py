"""readme_pk.py: README of C_PKTABLES_1 from its lists; placeholders @@X@@ are filled after the checks"""
import os,re,glob,subprocess
L=os.environ['L']; D=L+'/v12/pk1/'; K='C_PKTABLES_1'; H=sorted(glob.glob(L+'/v12/kt/head_*'))[0]
A=[a for a in open(L+'/v12/C_PKTABLES_1.lst').read().split() if a!='00c37970']; HD=[l.rstrip('\n').split('\t') for l in open(L+f'/k/{K}/HAND.tsv')][1:]; own={q[0]:(q[1],q[2]) for q in HD if q[0]==q[3]}
KIT=set(l.split('\t')[0] for l in open(os.environ['KITS']+'/%s/OWNERS.tsv'%K).read().split('\n')[1:] if l.strip()); joined=sorted(KIT-set(A)); X=lambda a:'0x'+a.upper(); src={a:open(D+'src/%s.cpp'%a).read() for a in A}
thin=[a for a in A if re.search(r'#include "\.\./src/compiled/',src[a]) or re.search(r'#include "\.\./[^"]*_[0-9a-f]{8}\.cpp"',src[a])]
par={a:re.search(r'_([0-9a-f]{8})\.cpp"',src[a])[1] for a in thin}
def cls(n):
    m=re.match(r'\?\?(?:[01]|_G|_E)(\w+)@(LHA@)?@',n) or re.match(r'\?\w+@(\w+)@(LHA@)?@',n)
    return (('LHA::' if m[2] else '')+m[1]) if m else 'functions'
G={}
for a in A: G.setdefault(cls(own[a][1]) if a in own else 'functions',[]).append(a)
SDK={'CSalBufferBase','CSalBuffer','CCodaRefCounter','CSalOpenALBuffer'}
E={'LHA::CAllocator':'RTTI .?AVCAllocator@LHA@@; type records of Ego_r.pdb and FableWin.pdb','CDefaultAllocator':'descriptive; Malloc and Free are the virtual functions of its base LHA::CAllocator in both PDBs','PKCEventTriggers':'descriptive; the overridden function GetEventTriggers and its types are those of LHA::CEventTriggers (PDB type records)','CAmbientEmitter':'descriptive, landed name of the class'}
out=[]
for c in sorted(G):
    n=[a for a in G[c] if own.get(a,(0,0))[0]!=own.get(a,(0,0))[1]]; k=[a for a in G[c] if a not in n]
    out.append('| %s | %s | %s | %s |'%(c,' '.join(X(a) for a in n) or '-',' '.join(X(a) for a in k) or '-','one source: GameCODA SDK 2.10, CODAApi.lib' if c in SDK else E.get(c,'descriptive (libpk has no PDB and no RTTI)')))
FL=sorted(os.listdir(D+'flags'))
tab=subprocess.run(['python3',L+'/v12/ui/tabsum.py',L+f'/v12/kt/{K}.tabs.txt',L+f'/k/{K}/HAND.tsv','md'],capture_output=True,text=True).stdout.strip()
t=open(D+'readme.tpl').read()
FC=[]
for a in '00c19f20 00c19f40 00c2bf40 00c2bf70 00c366e0 00c36770 00c37ed0 00c3c600 00c3c810'.split():
    o=subprocess.run(['python3',L+'/t/disa.py',a,'30'],capture_output=True,text=True).stdout; m=re.search(r'^([0-9a-f]{8}) call\s+0x([0-9a-f]+)',o,re.M); FC.append('| %s | %s | %s |'%(X(a),'0x%08X'%int(m[2],16),X(m[1])))
F=dict(FLAGCALLS='\n'.join(FC),NROWS=len(A),NJOIN=len(joined),NALL=len(A)+len(joined),JOINED=', '.join(X(a) for a in joined),THIN='\n'.join('- %s of %s'%(', '.join(X(b) for b in thin if par[b]==p),X(p)) for p in sorted(set(par.values()))),CLASSES='\n'.join(out),TABLES=tab,NFLAG=len(FL),NNEW=sum(1 for a in A if a in own and own[a][0]!=own[a][1]))
for k,v in F.items(): t=t.replace('@@%s@@'%k,str(v))
open(L+f'/k/{K}.README.md','w').write(t); print(len(t),len(A),len(joined),len(thin),sorted(set(re.findall('@@[A-Z0-9]+@@',t))))
