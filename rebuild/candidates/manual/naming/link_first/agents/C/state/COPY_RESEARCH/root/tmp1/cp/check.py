"""check.py BATCH [--fast] : every row answered once, kinds valid, every claimed draft really compiled again with try.py (in portions: --from N --to M)"""
import sys,json,os,subprocess,concurrent.futures as F
CP='/tmp/claude-0/s/912842151751/scratchpad/tmp1/cp/';b=sys.argv[1];A=sys.argv
want=[];n0={}
for l in open(CP+'in/%s.tsv'%b):
    q=l.split('\t')
    if q[0] not in n0: want.append(q[0])
    n0[q[0]]=n0.get(q[0],0)+1
bad=[];O=[]
for i,l in enumerate(open(CP+'out/%s.jsonl'%b),1):
    if l.strip():
        try:O.append(json.loads(l))
        except Exception as e:bad.append('line %d: %s'%(i,e))
K={'cured-by-host','pair','cured','wrong-name','home-wrong','flag-only','cured-by-names','partly','open','not-wrong'}
seen={}
for o in O:
    r=o.get('row');seen[r]=seen.get(r,0)+1
    for k in ('copies','kind','cure','hdr','grp','effort'):
        if k not in o:bad.append('%s: no %s'%(r,k))
    if o.get('kind') not in K:bad.append('%s: kind %s'%(r,o.get('kind')))
    if o.get('kind') in('cured','cured-by-names','partly') and not os.path.exists(CP+'out/drafts/'+os.path.basename(o.get('draft') or '-')):bad.append('%s: draft missing'%r)
    if o.get('kind')=='flag-only' and not o.get('flags'):bad.append('%s: no flags'%r)
    if o.get('kind')=='cured-by-host' and not (o.get('host') and o.get('inc')):bad.append('%s: cured-by-host needs host and inc'%r)
    if o.get('kind') in('open','partly') and not o.get('left'):bad.append('%s: no left'%r)
bad+=['%s: not answered'%r for r in want if r not in seen]+['%s: twice'%r for r in seen if seen[r]>1]+['%s: not in the batch'%r for r in seen if r not in n0]
HO={l.split()[0] for l in open(CP+'THIN_HOSTS.tsv')}
def go(o):
    c=['python3',CP+'try.py',o['row']]
    if o['kind'] not in('flag-only','cured-by-host'):c.append(CP+'out/drafts/'+os.path.basename(o['draft']))
    if o.get('inc'):c+=['--inc',o['inc'] if o['inc'].startswith('/') else CP+'out/drafts/'+os.path.basename(o['inc'].rstrip('/'))]
    if o.get('flags') is not None:c+=['--flags='+o['flags']]
    t=subprocess.run(c,capture_output=True,text=True).stdout
    own=next((l for l in t.split('\n') if l.startswith('OWN')),'no OWN line');w=sum(l.startswith('WRONG') for l in t.split('\n'));m=[]
    if ' EQUAL' not in own:m.append('%s: %s'%(o['row'],own[:200] if 'OWN' in own else t[:200]))
    if o['kind']!='partly' and w:m.append('%s: still %d wrong used copies'%(o['row'],w))
    if o['row'] in HO and o.get('draft'):
        h=['python3',CP+'hosttest.py',o['row'],CP+'out/drafts/'+os.path.basename(o['draft'])]+(['--inc',o['inc'] if o['inc'].startswith('/') else CP+'out/drafts/'+os.path.basename(o['inc'].rstrip('/'))] if o.get('inc') else [])
        x=subprocess.run(h,capture_output=True,text=True).stdout
        if 'HOSTTEST ok' not in x:m.append('%s: host draft: %s'%(o['row'],' / '.join(l for l in x.split('\n') if 'BAD' in l)[:300]))
    if o['kind']=='partly' and w>=n0.get(o['row'],0):m.append('%s: partly, but %d wrong copies as before'%(o['row'],w))
    return m
if '--fast' not in A and not any('draft missing' in x for x in bad):
    P=[o for o in O if o.get('kind') in('cured','cured-by-names','partly','flag-only','cured-by-host')]
    a=int(A[A.index('--from')+1]) if '--from' in A else 0;z=int(A[A.index('--to')+1]) if '--to' in A else len(P)
    with F.ThreadPoolExecutor(2) as x:
        for m in x.map(go,P[a:z]):bad+=m
    print('proved again: %d of %d'%(len(P[a:z]),len(P)))
    t=subprocess.run(['python3',CP+'check2.py',b,str(a),str(z)],capture_output=True,text=True).stdout.split('\n');bad+=[l for l in t if l and not l.startswith('check2')]
    if not any(l.startswith('check2') for l in t):bad.append('check2 broke off')
print('%s: %d of %d rows, %d problems'%(b,len([r for r in want if r in seen]),len(want),len(bad)));print('\n'.join(bad[:40]));sys.exit(bool(bad))
