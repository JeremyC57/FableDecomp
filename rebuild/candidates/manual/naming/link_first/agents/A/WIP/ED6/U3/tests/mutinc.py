"""mutinc.py : planted mistakes for the tests that hold the row's text: every mistake that mut.py's rules give in the bodies of the cured functions that the test runs (TG: file, start of the body), one at a time;
the test is compiled as the verifier does and run -> w/mutinc.tsv. Lines that change nothing in the test's object are left out (another body is chosen by the switches)."""
import sys,os,re,random,shutil,collections; S=os.environ['S']; N0=S+'/lanes/ED2/n1/'; sys.path.insert(0,S+'/keep/ED6/U3/tests'); from lib7 import *; from pathlib import Path
RUN=N0+'w/U3T/'; M=RUN+'mi/'; shutil.rmtree(M,ignore_errors=True); shutil.copytree(N0+'w/USED3A/rebuild',M+'rebuild'); os.makedirs(M+'rebuild/include',exist_ok=True)
os.environ['FABLE_ROOT']=os.environ['FABLE_REPO']=W[:-1]; os.environ['FABLE_HDR_OVERLAY']=M+'rebuild/include'; sys.path.insert(0,W+'tools/decomp_pipeline'); import verify_and_land as V
x=open(S+'/keep/ED6/U3/mut.py').read(); g={'re':re}; exec(x[x.index('def muts(t):'):x.index('random.seed(7)')],g); WR='005c3e91 005c47d5 005c66b2 005c8176 005c8459 005c9a95'.split()

H=lambda f:'rebuild/include/'+f; R=lambda a:'rebuild/src/compiled/'+C()[a]['Source'].replace('\\','/')
GROW=[(H('stlport/fable_containers.h'),r'    void push_back\(const _Tp& x\) \{$'),(H('stlport/fable_containers.h'),r'template<class _Tp,class _Alloc> FABLE_STLP_OVERFLOW_OUTOFLINE void vector.*__true_type')]
U=R('005c3e91'); LB=[(H('engine/CVectorMap.h'),r'.*LowerBound\(const (ETCInterfaceType|K)& key\)')]
TG={'004c1060':[(R('004c0560'),r'.*::GetHelperPoint\(')],'004ff920':[(H('engine/CThingSearchTools.h'),r'bool CThingSearchTools::ForEachInRoughArea\(')],
 '005c66b2':GROW+[(U,r'void CTCInventoryWeapons::FinalConstructWeaponItemEntries\('),(U,r'void CTCInventoryWeapons::ConstructWeaponItemEntries\(')],
 '005c8176':[(U,r'void CTCInventoryWeapons::FinalConstructWeaponItemEntriesPC\('),(U,r'void CTCInventoryWeapons::ConstructWeaponItemEntriesPC\(')],
 '005c8459':LB,'005f519f':LB+GROW[:1]+[(R('005f4c8f'),r'.*::GetExpressionsListUIComponent\(')]}; TG['004c10e0']=TG['004c1060']
e=V.env(); out=open(N0+'w/mutinc.tsv','w'); cnt=collections.Counter(); sh=lambda b:(lambda d:d[:4]+d[8:])(open(b,'rb').read())
def comp(a):
    b=Path(M+'t.obj'); b.unlink(missing_ok=True); V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%b,M+'rebuild/tests/'+C()[a]['TestSource'].replace('\\','/')],e); return b
def run(b,a):
    z=Path(M+'t.exe'); z.unlink(missing_ok=True); V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%z,str(b)],V.toolset_env(e))
    if not z.exists(): return 'NO LINK'
    h=subprocess.Popen([V.WINE,str(z)],stdout=subprocess.PIPE,stderr=subprocess.DEVNULL,text=True,errors='replace',env=e,start_new_session=True)
    try: s=h.communicate(timeout=25)[0]; return 'PASS' if h.returncode==0 and C()[a]['PassPattern'] in s else 'FAIL'
    except subprocess.TimeoutExpired: os.killpg(h.pid,9); h.wait(); return 'NO END (stopped after 25 s)'
for f in {f for T in TG.values() for f,_ in T}:
    if not os.path.exists(M+f): os.makedirs(os.path.dirname(M+f),exist_ok=True); shutil.copy(W+f,M+f)
if len(sys.argv)>1: TG={a:GROW for a in sys.argv[1:]}
for a,T in TG.items():
    b=comp(a); base=sh(b); assert run(b,a)=='PASS',a
    for f,rx in T:
        p=M+f
        t0=open(p,encoding='latin1',newline='').read(); L0=t0.split('\n'); rg=set()
        for i,l in enumerate(L0):
            if re.match(rx,l.rstrip('\r')) and not l.rstrip().endswith(';'):
                d=0; k=i; op=False
                while 1:
                    c=re.sub(r'//.*','',L0[k]); d+=c.count('{')-c.count('}'); op|='{' in c; rg.add(k); k+=1
                    if op and d<=0: break
        assert rg,(a,f); n=0
        for i,o,w in g['muts'](t0):
            if i not in rg: continue
            L=list(L0); L[i]=w; open(p,'w',encoding='latin1',newline='').write('\n'.join(L)); b=comp(a)
            if b.exists() and sh(b)==base: continue
            r=run(b,a) if b.exists() else 'NO COMPILE'; n+=1; cnt[r]+=1; out.write('\t'.join((a,f.split('/')[-1],str(i+1),o.strip(),w.strip(),r))+'\n'); out.flush()
        print(a,f.split('/')[-1],len(rg),'lines',n,'mistakes'); sys.stdout.flush(); open(p,'w',encoding='latin1',newline='').write(t0)
print(dict(cnt)); shutil.rmtree(M)
