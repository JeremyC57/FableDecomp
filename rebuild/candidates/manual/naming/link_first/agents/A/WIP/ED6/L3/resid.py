"""resid.py [write] : the delete lines that tab.py adds after the build need the answer of step 3b that the builder writes for its own (RESIDUAL_OK.tsv). Same text rule as the step, but all hits, and the proof is the object:
every landed row whose text is hit is compiled from HEAD's text (snap) in w/v8 and must neither define nor refer to the spelling. 'write' adds the lines only when every row has an object and none holds the name."""
import os,re,subprocess,sys,shutil,csv
S=os.environ['S']; N=S+'/lanes/ED2/n1/'; R=S+'/lanes/ED2/snap/'; KD=S+'/codex_review/kits/C_ONE_LEFT3/'
mine={r['staged_path'] for r in csv.DictReader(open(KD+'FILES.tsv'),delimiter='\t',quoting=csv.QUOTE_NONE)}
T=[l.rstrip('\n').split('\t') for l in open(KD+'TABLE_CHANGES.tsv',encoding='latin1')]; T=[q for q in T if q[0]=='delete' and q[-1].startswith('C_ONE_LEFT3:')]
def pat(old):
    dm=subprocess.run(['llvm-undname',old],capture_output=True,text=True).stdout.strip().splitlines()[-1]; m=re.search(r'(\w+)::(~?\w+)\(',dm) or re.search(r'(\w+)::(\w+)$',dm)
    return (r'\b%s::%s\b'%m.groups(),'%s::%s'%m.groups()) if m else (re.escape(old),old)
H={}
for q in T:
    p,t=pat(q[1]); h=[f for f in subprocess.run(['grep','-rlE',p,'rebuild/src/compiled','rebuild/tests'],cwd=R,capture_output=True,text=True).stdout.split() if f not in mine]; H[q[1]]=(t,q[2],[f for f in h if '/tests/' not in f],[f for f in h if '/tests/' in f])
rows=sorted({f for v in H.values() for f in v[2]}); ad=lambda f:f[-12:-4]; D=N+'w/v8/'
if 'write' not in sys.argv:
    shutil.rmtree(D,ignore_errors=True)
    for f in rows: os.makedirs(os.path.dirname(D+f),exist_ok=True); shutil.copyfile(R+f,D+f)
    open(D+'rows','w').write('\n'.join(map(ad,rows))+'\n'); print(len(rows),'rows to compile'); sys.exit()
A=[]; ok=True; READ=dict(l.rstrip('\n').split('\t') for l in open(S+'/keep/ED6/tests_read.tsv')) if os.path.exists(S+'/keep/ED6/tests_read.tsv') else {}   # address, what was seen when the tests were opened; a missing entry stops
for s,(t,a,src,tst) in H.items():
    if not src and not tst: print(a,'no hit'); continue
    miss=[ad(f) for f in src if not os.path.exists(D+'on/obj/%s.obj'%ad(f))]; hold=[ad(f) for f in src if ad(f) not in miss and b'\0'+s.encode()+b'\0' in open(D+'on/obj/%s.obj'%ad(f),'rb').read()]; assert len(s)>8   # an entry of the symbol table
    dr=[ad(f) for f in src if ad(f) not in miss+hold and s.encode() in open(D+'on/obj/%s.obj'%ad(f),'rb').read()]; assert all(b'/alternatename:??$' in open(D+'on/obj/%s.obj'%x,'rb').read().split(b'='+s.encode())[0][-700:] for x in dr),dr   # VC7.1 writes "template name = plain name" for a template function that the text only declares
    print(a,t,'rows',len(src),'tests',len(tst),'no object',miss,'HOLD',hold,'directive',dr); ok&=not miss and not hold
    A.append('%s\tC_ONE_LEFT3: the text census greps `%s`, rows hit: %s; tests hit: %s (0x%s)\n'%(s,t,'%d, each compiled from the head of this kit, none defines or refers to this spelling%s'%(len(src),'; in '+' '.join(dr)+' the compiler names it in a linker directive of its own, as the fallback for the template that the text only declares' if dr else '') if src else 'no rows',(READ[a] if tst else 'none'),a.upper()))
if not ok: sys.exit('NOT PROVEN, nothing written')
p=KD+'RESIDUAL_OK.tsv'; X=open(p,encoding='latin1').read(); have={l.split('\t')[0] for l in X.splitlines()}; n=[l for l in A if l.split('\t')[0] not in have]; open(p,'w',encoding='latin1').write(X.rstrip('\n')+'\n'+''.join(n)); print('lines added',len(n))
