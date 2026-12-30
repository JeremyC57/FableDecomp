#!/usr/bin/env python3
"""eqdry.py INPUT HEADOBJ NEWOBJ : what gate steps 7c and 7d will compare, run on the trial objects of a PREPARED kit; reports only, never a table line.
Every row of rows.txt: (1) RENAME test = the gate's own objeq_rename.py on the whole object, map = the row's HAND.tsv lines + lmap.py --tables; (2) LEAFEQ test = leafeq.py --retail-addr on the own function.
MODEL_TESTS 'names only' rows (the ones that would stand in RENAME.tsv) must pass (1); every other row must pass (2). Last line EQDRY rows rename-pass leaf-pass STOP n."""
import sys,os,subprocess,csv,tempfile
I,H,N=sys.argv[1:4]; T='/home/user/FableDecomp/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/'; os.chdir('/home/user/FableDecomp')
sys.path.insert(0,T); import objeq_rename as OQ
def pairs(h,n):
    """names that differ at the same place of both objects (definition or relocation); None when the sections do not pair"""
    (hs,hy),(ns,ny)=OQ.coff(h),OQ.coff(n); a=[i for i,s in enumerate(hs) if not s['name'].startswith('.debug')]; b=[i for i,s in enumerate(ns) if not s['name'].startswith('.debug')]
    if len(a)!=len(b): return None
    P=set(); D=lambda y:{(s['sec'],s['value'],s['cls']):OQ.N(s['name']) for s in y.values() if s['sec']>0 and s['name'][:1]!='.'}; d,e=D(hy),D(ny)
    for i,j in zip(a,b):
        for (k,v,c),x in d.items():
            if k==i+1 and (j+1,v,c) in e: P.add((x,e[(j+1,v,c)]))
        for r,q in zip(hs[i]['rel'],ns[j]['rel']):
            if r[0]==q[0] and r[1] in hy and q[1] in ny: P.add((OQ.N(hy[r[1]]['name']),OQ.N(ny[q[1]]['name'])))
    m={}
    for x,y in P: m.setdefault(x,set()).add(y)
    two={x:sorted(y) for x,y in m.items() if len(y)>1}; return {x:min(y) for x,y in m.items() if len(y)==1 and {x}!=y},two
NM=lambda d:{l.split('\t')[0]:l.rstrip('\n').split('\t')[1] for l in open(d+'/../NAMES.tsv',encoding='latin1') if l.count('\t')}
nh,nn_=NM(H),NM(N)
rd=lambda p:[l.rstrip('\n').split('\t') for l in open(I+'/'+p,encoding='latin1')][1:]
hand={}; own={}
for q in rd('HAND.tsv'):
    hand.setdefault(q[0],[]).append(q[1:3])
    if q[0]==q[3]: own[q[0]]=q[1:3]
no={q[0] for q in rd('MODEL_TESTS.tsv') if q[2].startswith('names only')}
self_={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    q=l.rstrip('\n').split('\t'); self_.setdefault(q[0].lower().replace('0x','').zfill(8),q[1] if len(q)>1 else '')
env=dict(os.environ); rn=lf=bad=0; tmp=tempfile.mkdtemp(dir=os.environ.get('EQTMP'))
def run(*a): r=subprocess.run(['python3',*a],capture_output=True,text=True,env=env); return r.returncode,(r.stdout+r.stderr).strip().split('\n')
for a in open(I+'/rows.txt').read().split():
    h,n='%s/%s.obj'%(H,a),'%s/%s.obj'%(N,a); m=tmp+'/m.tsv'; open(m,'w',encoding='latin1').write('old\tnew\n'+''.join('%s\t%s\n'%tuple(x) for x in hand.get(a,[])))
    k=tmp+'/k.tsv'; open(k,'w',encoding='latin1').write('old\tnew\n'+''.join('%s\t%s\n'%tuple(x) for x in hand.get(a,[])))
    pr=pairs(h,n); two=pr[1] if pr else {}; m2=tmp+'/m2.tsv'
    if pr: open(m2,'w',encoding='latin1').write('old\tnew\n'+''.join('%s\t%s\n'%x for x in pr[0].items())); c1,o1=run(T+'objeq_rename.py',h,n,m2)
    else: c1,o1=1,['the objects have other sections','']
    rn+=c1==0
    c,o=run(T+'kit/lmap.py',h,n,k); open(m,'a',encoding='latin1').write(''.join(l+'\n' for l in o if l.count('\t')==1) if not c else '')
    lf_=[l[9:].strip() for l in open(I+'/src/'+a+'.cpp',encoding='latin1') if l.startswith('// Leaf: ')]; z=self_.get(a) or (lf_ or [''])[0]; s=own.get(a) or [nh.get(a) or z,nn_.get(a) or z]
    c2,o2=run(T+'kit/leafeq.py','--retail-addr',a,h,n,s[0],s[1],m); lf+=c2==0
    if (a in no and c1) or (a not in no and c2): bad+=1; two and print('  one old name, two new',a,str(two)[:300]); print('STOP','RENAME' if a in no else 'LEAFEQ',a,'| rename:',(o1[-2] if len(o1)>1 else o1[-1])[:230] if c1 else 'pass','| leaf:',' '.join(o2[-2:])[:260] if c2 else 'pass')
    elif a not in no and not c1: print('NOTE',a,'could stand in RENAME.tsv')
subprocess.run(['rm','-rf',tmp]); print('EQDRY rows',len(open(I+'/rows.txt').read().split()),'rename pass',rn,'of',len(no),'names-only; leaf pass',lf,'STOP',bad); sys.exit(bool(bad))
