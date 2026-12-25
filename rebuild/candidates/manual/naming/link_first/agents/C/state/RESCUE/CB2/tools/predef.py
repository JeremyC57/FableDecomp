"""predef.py [KIT..]             : the own kits of lanes/CB2/queue.txt (and r/KIT of those named)
predef.py --lists ROWS REN [PAIRS] : any builder's kit. ROWS = file with one row address a line, REN = file with lines `address=new self name`, PAIRS = file with lines `row TAB old TAB new TAB target` (optional).
A quick list, no compile, from the gate's symbol cache ($S/orphan_cache, newest entry of a row) and my pair file of HEAD. It only reads. Lines:
  DEF    row name in ROWS   : landed objects outside the kit define the NEW name (copy to compare; a strong one stops gate step 6b)
  OLDDEF row name in ROWS   : landed objects outside the kit still define the OLD name (gate step 3d stops when the old name keeps no address)
  BIND   row binds NAME     : a row calls the function by another name than the new one (step 3d stops when that is the removed old name)
It can miss rows whose cache entry is old; the gate's own orphan_check.py decides (lanes/CB2/tools/pre6.sh runs it in the pre-check, search '3d')."""
import os,re,glob,pickle,collections
S='/tmp/claude-0/s/912842151751/scratchpad'; L=S+'/lanes/CB2'
NA=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
ent={}
for f in os.listdir(S+'/orphan_cache'):
    q=f.split('.')
    if len(q)<3: continue
    p=S+'/orphan_cache/'+f; t=os.path.getmtime(p)
    if q[0] not in ent or t>ent[q[0]][0]: ent[q[0]]=(t,p)
D=collections.defaultdict(set)
for a,(t,p) in ent.items():
    for l in open(p,errors='replace'):
        if l[:3]=='D\t?': D[NA(l[2:].rstrip('\n'))].add(a)
P=pickle.load(open(sorted(glob.glob(L+'/r/pairs_*.pkl'),key=os.path.getmtime)[-1],'rb'))[0]
B=collections.defaultdict(set)
for k,v in P.items():
    if '#' not in k:
        for s,t in v: B[t].add((k,s))
K=[]
for l in open(L+'/queue.txt'):
    q=l.split()
    if q and q[0]=='GO': K.append([q[1]]+['r/%s/%s'%(q[1],x) for x in ('all.txt','ren.txt','pairs.tsv','patch.final')])
    elif len(q)>=5: K.append(q)
import sys
if sys.argv[1:2]==['--lists']: K=[['kit']+[os.path.abspath(x) for x in sys.argv[2:4]]+[os.path.abspath(sys.argv[4]) if len(sys.argv)>4 else '/dev/null','']]
for k in [] if sys.argv[1:2]==['--lists'] else sys.argv[1:]: K.append([k]+['r/%s/%s'%(k,x) for x in ('all.txt','ren.txt','pairs.tsv','patch.final')])
for q in K:
    if not all(os.path.exists(os.path.join(L,x)) for x in q[1:4]): print('==',q[0],'lists missing'); continue
    rows=set(open(os.path.join(L,q[1])).read().split()); ren=dict(x.strip().split('=',1) for x in open(os.path.join(L,q[2])) if x.strip()); print('==',q[0],len(rows),'rows',len(ren),'names')
    pt=set((x.split('\t')[0],x.split('\t')[1]) for x in open(os.path.join(L,q[3])) if x.count('\t')>2 and x[0]!='#')
    for a,n in ren.items():
        d=D.get(NA(n),set())-rows-{a}
        if d: print('  DEF',a,n[:90],'in',' '.join(sorted(d)[:12]),len(d))
        o=P.get(a+'#self'); d=(D.get(NA(o),set())-rows-{a}) if o and o!=n else ()
        if d: print('  OLDDEF',a,o[:90],'in',' '.join(sorted(d)[:12]),len(d))
        for k,s in sorted(B.get(a,())):
            if k!=a and s!=n and (k,s) not in pt: print('  BIND',k,'binds',s[:90],'for',a, '(in kit)' if k in rows else 'OUTSIDE')
