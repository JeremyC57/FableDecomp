"""rdm.py: figures of the logs into the README draft of C_NSOUND_3: error controls (k1.log), tries with the shared headers (hc/go.log), readers (readers.log), unwind rows (lists.log). Build figures stay as tokens"""
import re,glob,os,sys
L='SCRATCH/lanes/CD2/'; N=L+'n3/'; sys.path.insert(0,N); USE=lambda f,w:any(w+'(' in x and not x.startswith('#define') for x in open(N+'tests/'+f)); SWN=[f for f in os.listdir(N+'tests') if USE(f,'SWEEP')]
t=open(L+'readme_nsound3.md').read(); R=open(N+'rows.txt').read().split(); T=sorted(f[:8] for f in os.listdir(N+'tests')); k=open(N+'k1.log').read(); assert 'K1DONE' in k
e=re.findall(r'^(\w{8}) (\d+) of (\d+) errors caught$',k,re.M); assert sorted(x[0] for x in e)==T,set(T)^{x[0] for x in e}; c,n=sum(int(x[1]) for x in e),sum(int(x[2]) for x in e); assert all(int(x[1]) for x in e)
miss=re.findall(r'^(\w{8}) NOT CAUGHT at \+(\w+) ([^:]*): (.*)$',k,re.M); assert n-c==len(miss); A=lambda r:'0x'+r.upper(); MW={}
for l in open(N+'reasons.tsv'):
    z=l.rstrip('\n').split('\t'); MW[z[0],z[1],z[2]]=z[3]
gone=[x for x in miss if x[:3] not in MW]; assert not gone,'NO REASON '+repr(gone); stale=set(MW)-{x[:3] for x in miss}; assert not stale,('STALE REASON',stale)
err=(f'Each of these tests was run against copies of its program with one place of the function changed: up to eight displacements (of one and of four bytes, those from esp and ebp too), constants or conditions spread over the function, every store taken out once (those on the stack and those into the chain of exception frames), and every number of a `test` or `and`. '
 f'{c} of {n} errors are caught, at least one in every row; section 3 has the other {n-c}, each with its reason. In all of these tests the stack below the call is filled with 0x5A. In {len(SWN)} rows with an exception frame every callee throws once in turn, and in {len([f for f in SWN if USE(f,'LATE')])} of them every destructor of the lock or of a text does so too; the test counts that everything that lived is destroyed once.')
MT='| Row | Place | Instruction and error | Why no test can see it |\n|---|---|---|---|\n'+'\n'.join(f'| {A(r)} | +0x{o.upper()} | `{s}`, {w} | {MW[r,o,w]} |' for r,o,w,s in miss)
LW=[]
q=open(N+'readers.log').read(); assert 'READERSDONE' in q; rd,df=re.search(r'rows checked (\d+)',q)[1],None; hd=re.search(r'headers \d+ readers outside (\d+) rows that include a source of the kit (\d+)',q); jd=re.search(r'joining rows (\d+) (\{.*\})',q); D=eval(jd[2]); J=int(jd[1]); lines=q.split('\n'); i=[j for j,x in enumerate(lines) if x.startswith('rows checked')][0]; df=int(lines[i+1])
code=re.findall(r'^(\w{8})\tCODE',q,re.M); assert set(code)=={'01211d70','01211d89'} and 'NO OBJECT' not in q
j=open(N+'lists.log').read(); un=re.search(r'unwind rows of renamed parents: (\d+)',j)[1]; U=sum(1 for x in open(N+'joined.txt').read().split() if x[:2]=='01'); assert len(open(N+'joined.txt').read().split())==J
RL=(f'{int(rd):,} rows outside the kit, listed from the include lines. For {df} of them the text after the preprocessor differs, most through `CSoundSystemOwner.h`, which changes without a switch; {hd[2]} rows include a source of this kit. Together these are {J} rows, {U} of them unwind rows; they join the kit; '
 f'{len(os.listdir(N+"jsrc"))} of them get a new comment line, the sources of the others stay as they are. '
 f'Each was compiled with the texts before and after: {D["same"]} objects are the same, in {D["names"]} only names change. In 0x01211D70 and 0x01211D89 one more thing changes: `ReadBankStandIn`, a helper of 0x00C16C10 that is in no row, tests a `long` in place of a `bool`; the function and its unwind pieces are the same.')
def inc(p): return set(re.findall(r'^#include "((?:libpk|engine)/[^"]+)"',open(p,errors='replace').read(),re.M))
sh=0
for r in R:
    h=glob.glob(L+'tree/rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r))[0]; sh+=bool(inc(N+f'src/{r}.cpp')-inc(h))
ld=eval(re.search(r"local definitions (\{.*\})",open(N+'out/localdefs.txt').read()+open(N+'x15/ld.err').read())[1]); ld=(0,ld.get('with a header',0),str(ld['no header'])); wh=sorted({(z.split('\t')[0],z.split('\t')[1]) for z in open(N+'out/localdefs.txt') if z.count('\t')>3 and 'no header' not in z}); nh=sorted({z.split('\t')[1] for z in open(N+'out/localdefs.txt') if 'no header' in z and z.count('\t')>3}); assert {(a,b) for a,b in wh}=={(x[0],x[1]) for x in LW},wh
new=[x for x in open(L+'in/C_NSOUND_3/NEW').read().split()]
for x,y in (('HDRNEW',str(len(new))),('SHAREDROWS',str(sh)),('NOHEADERS',ld[2]),('NOHEADLIST',', '.join('`%s`'%z for z in nh)),('CHANGEDSRC',str(len(os.listdir(N+'jsrc')))),('CHANGEDTST',str(len(os.listdir(N+'jtests')))),('ALLROWS',str(len(R)+J)),('JOINROWS',str(J)),('ROWCOUNT',str(len(R))),('UNWINDLINE',f'{un}; all of them are in the kit or join it. {len([f for f in os.listdir(N+"jsrc") if f[:2]=="01"])-1} unwind rows get the present name of their parent into their first line, and 0x012133C0 gets it into its `Leaf` line'),('ERRLINE',err),('JTPAR',str(sum(1 for f in os.listdir(N+'jtests') if f[:2]=='01'))),('NHDRS',str(len(glob.glob(N+'hdr/*/*.h')))),('READERLINE',RL),('MISSTABLE',MT),('TESTNEW',f'{len(T)} tests are new and link the object of their row; none of them links without it. The other {len(R)-len(T)} rows keep their landed tests, which pass.')):
    assert x in t,x; t=t.replace(x,y)
open(L+'readme_nsound3_v.md','w').write(t); print('errors',n,c,'joined',J,'shared',sh); print('left:',sorted(set(re.findall(r'\b[A-Z][A-Z0-9]{5,}\b',t))&{'BASESHA','GATEDSHA','STEP6','PREBASE','STEPS','TESTLINE','NONAMELINE','NEQOLD'}))
