import os,re,collections
L=os.environ['L']; N=L+'/nc'; KD=os.environ['KITS']+'/C_NCURE_14'; X=lambda a:'0x'+a.upper()
steer=collections.OrderedDict()
for l in open(N+'/steer.tsv').read().splitlines()[1:]:
    q=(l.split('\t')+['']*5)[:5]; r=''
    if q[3].startswith('DIFFER'): m=re.search(r'\((\d+)v(\d+)\)',q[3]); r='function %s v %s bytes'%(m[1],m[2]) if m else 'function differs'
    elif 'MATCH' not in q[3]: r=q[3][:60]
    if q[4]: r+=('; ' if r else '')+'copies '+q[4]
    if not r: r='nothing measurable in the object'
    steer.setdefault(q[0],collections.OrderedDict()).setdefault(r[:260],[]).append(X(q[1]))
st='\n'.join('| %s | %s |'%(k,'<br>'.join('%s: %s'%(' '.join(v),r) for r,v in d.items())) for k,d in steer.items())
pc=[]
for l in open(N+'/pieces.tsv').read().splitlines()[1:]:
    q=(l.split('\t')+['']*5)[:5]
    if not q[0]: continue
    r='function %s bytes'%re.search(r'\((.*)\)',q[3])[1].replace('v',' v ') if q[3].startswith('DIFFER') else 'function equal'
    pc.append('| %s | %s | %s | %s |'%(X(q[0]),q[1],r,q[4] or '-'))
loc='\n'.join('| %s | %s | %s |'%(X(q[0]),q[1],q[2]) for q in (l.split('\t') for l in open(KD+'/LOCAL_KEPT.tsv').read().splitlines()) if len(q)>2)
cp=open(N+'/copytab.txt').read().splitlines()
model=' '.join(X(l[:8]) for l in open(KD+'/MODEL_TESTS.tsv') if re.match(r'[0-9a-f]{8}\t',l))
t=open(N+'/readme.in').read()
for k,v in (('STEER',st),('PIECES','\n'.join(pc)),('LOCAL',loc),('COPIES','\n'.join(x for x in cp if x.startswith('|'))),('MODEL',model)): t=t.replace('@@%s@@'%k,v)
g=N+'/gate.tsv'
if os.path.exists(g):
    for l in open(g): k,v=l.rstrip('\n').split('\t',1); t=t.replace('@@%s@@'%k,v)
open(KD+'/README.md','w').write(t); print(len(t),'open places:',re.findall(r'@@\w+@@',t))
