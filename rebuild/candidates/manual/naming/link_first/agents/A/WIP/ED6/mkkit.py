"""mkkit.py PART : $S/lanes/ED2/kit_C_ONE_PART/ (kit table, HAND, MODEL, edits.patch, extra/*) from the stage w/PART, its tables, tests.tsv, g2. HOME_CHANGE lines from keep/ED6/home_change.tsv (address TAB rule)."""
import sys,os,subprocess,shutil,glob; sys.path.insert(0,'.')
from base import *
part=sys.argv[1]; K='C_ONE_'+part; st='w/%s/'%part; T=st+'tab/'; D=S+'/lanes/ED2/kit_%s/'%K; E=D+'extra/'; os.makedirs(E,exist_ok=True); rows=open(st+'rows').read().split()
EV=dict(l.rstrip('\n').split('\t') for l in open(S+'/keep/ED6/choice_ev.tsv'))
os.makedirs('in/'+K,exist_ok=True); shutil.copyfile(T+'KIT.tsv','in/%s/KIT.tsv'%K); r=subprocess.run(['python3','-B','spec.py',K],capture_output=True,text=True); print(r.stdout[-300:],r.stderr[-500:])
W1=lambda f,L: open(E+f,'w',encoding='latin1',newline='').write(''.join(l+'\n' for l in L))
def L(f): return [l.rstrip('\n') for l in open(f,encoding='utf-8')]
def old(x): return x.replace("`scalar deleting dtor'","`scalar_deleting_destructor'")
lb=[old(l) for l in L('in/%s/LABELS.tsv'%K)]; o=[]
for l in lb:
    q=l.split('\t')
    if q[0] in EV: q[2]=EV[q[0]]+'; the compiled name of the row is '+q[2].split('; the compiled name of the row is ')[-1]
    o.append('\t'.join(q))
W1('LABELS.tsv',o)
for f,i,j in (('ORACLE_EDITS',2,3),('MANIFEST_RELABEL',2,3),('CATALOG_EDITS',2,3)):
    o=[]
    for l in L('in/%s/%s.tsv'%(K,f)):
        q=old(l).split('\t')
        if f=='MANIFEST_RELABEL' and [q[1],q[2]]==[q[4],q[3]]: continue
        if q[i]==q[j] and f!='MANIFEST_RELABEL': continue
        o.append('\t'.join(q))
    W1(f+'.tsv',o); print(f,len(o)-1)
HL={l.split('\t')[0]:l.split('\t')[1] for l in open(W+'rebuild/oracles/descriptive_names.tsv',encoding='latin1') if l.count('\t')>1}; o=[]
for l in L(T+'DESCRIPTIVE.tsv'):
    q=l.replace('\tLOOK: ','\t').split('\t')
    if q[0]=='add':
        if q[1] in EV: q[4]=EV[q[1]]
        if q[4].startswith('GameCODA SDK 2.10 CODAApi.lib has this symbol'): q[3]='one-source:gamecoda-sdk'
        if HL.get(q[1],q[2])!=q[2]: q[0]='replace'; q[4]+=' was:'+HL[q[1]]
        elif HL.get(q[1])==q[2]: continue
    o.append('\t'.join(q))
XD=[l.rstrip('\n').split('\t') for l in open(S+'/keep/ED6/extra_desc.tsv')]
for a,n,b in XD:
    if a in rows and HL.get(a)!=n and not any(l.split('\t')[1]==a for l in o[1:]): o.append('\t'.join(('replace' if a in HL else 'add',a,n,'one-source:gamecoda-sdk',b+(' was:'+HL[a] if a in HL else ''))))
W1('DESCRIPTIVE.tsv',o); print('DESCRIPTIVE',len(o)-1)
hc=dict(l.rstrip('\n').split('\t') for l in open(S+'/keep/ED6/home_change.tsv')); W1('HOME_CHANGE.tsv',['address\tfrom\tto\trule']+['%s\tNODUPLICATES\tANY\t%s'%(a,v) for a,v in hc.items() if a in rows])
os.path.isdir(S+'/keep/ED6/extra_files_'+part) and subprocess.check_call(['cp','-r',S+'/keep/ED6/extra_files_'+part+'/.',st])   # files of rows that are no part rows: unwind rows that take a Leaf line
# patch: git diff of the stage against the worktree's head
assert not os.popen('git -C %s status --porcelain -- rebuild'%W).read().strip(),'worktree not clean: restore first'
P=[]
for d in ('src','tests','include'):
    for p in sorted(glob.glob(st+'rebuild/%s/**/*.*'%d,recursive=True)):
        q=p[len(st):]; a=open(W+q,'rb').read()
        if a!=open(p,'rb').read(): r=subprocess.run(['git','diff','--no-index','--binary','--full-index','--',W+q,os.path.abspath(p)],capture_output=True).stdout; r=r.replace(('a'+W+q).encode(),('a/'+q).encode()).replace(('b'+os.path.abspath(p)).encode(),('b/'+q).encode()); P.append((q,r))
open(D+'edits.patch','wb').write(b''.join(x for _,x in P)); print('patch files',len(P))
ch={ent_src:1 for ent_src,_ in P}; hand={l.split('\t')[0] for l in L(T+'HAND.tsv')[1:]}
XO=[l.rstrip('\n').split('\t') for l in open(S+'/keep/ED6/extra_owner.tsv')]; XO=[q for q in XO if q[0] in rows]; hand|={q[0] for q in XO}   # rows whose object holds the old name only in a copy (included file)
XH=[l.rstrip('\n').split('\t') for l in open(S+'/keep/ED6/extra_hand.tsv')]   # part owner old new target: lines for rows that join by an included file (EH funclet rows of a parent whose self changes)
open(D+'HAND.tsv','w').write(open(T+'HAND.tsv').read()+''.join('\t'.join(q)+'\n' for q in XO)+''.join('\t'.join(q[1:])+'\n' for q in XH if q[0]==part)); XT={}; hand|={q[1] for q in XH if q[0]==part}
for q in XO: XT.setdefault(q[3],[]).append(q[0])
open(D+K+'.tsv','w').write(''.join('\t'.join(q[:6]+[','.join(sorted(set(q[6].split()+XT.get(q[0],[]))))]+q[7:]) for q in (l.split('\t') for l in open(T+'KIT.tsv'))))
TO='004b1590 004b4aa0 006d50c0'.split(); T5='0066fc90 00449d90 00449f90 0083c800 0083ca90 01215020'.split(); mod=[a for a in rows if 'rebuild/src/compiled/'+ent[a]['Source'] in ch and a not in hand]+(['005814c9'] if part=='06B' else ['006b5b80','006b6590','0092ace0']+TO if part=='LEFT2' else ['0059b79a','00c33100','00c3cea0','00c3d970']+T5 if part=='LEFT3' else []); open(D+'MODEL.tsv','w').write('row\tedit\n'+''.join('%s\t%s; no name of the row changes\n'%(a,'only the test changes' if a in TO+['0092ace0']+T5 else 'the shared class in place of the local one') for a in mod)); print('MODEL',mod)
tp=dict(l.split('\t')[:2] for l in open(st+'tests.tsv')); g2=set(open(st+'g2').read().split()); two={l.split('\t')[0]:l.rstrip('\n').split('\t')[2] for l in open(T+'MODEL_TESTS_2.tsv') if l.count('\t')>1}
W1('MODEL_TESTS.tsv',['# address TAB test TAB why']+['%s\tHEAD\t%s'%(a,two.get(a,'own function unchanged, classes replaced') if a in g2 else "names only: the object is HEAD's byte for byte, only symbol names differ; the test holds its own copy of the function") for a in rows if tp[a]=='PASS alone' and not glob.glob(st+'rebuild/tests/*/*/*_'+a+'_test.cpp')])
# every other landed binder of a target of HAND must already say the new name
from evalx import nn
want=collections.defaultdict(set)
for l in L(T+'HAND.tsv')[1:]:
    q=l.split('\t'); want[q[3]].add(q[2])
N0={nn(x) for s in want.values() for x in s}
for t in want:
    for s,rr in BYT.get(t,{}).items():
        if nn(s) not in {nn(x) for x in want[t]}:
            left=sorted(set(rr)-set(rows))
            if left: print('OLD NAME LEFT',t,s[:90],left[:8])
