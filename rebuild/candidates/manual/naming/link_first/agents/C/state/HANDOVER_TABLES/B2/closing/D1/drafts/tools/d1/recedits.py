"""recedits.py KIT: CATALOG_EDITS (Module) and ORACLE_EDITS (candidate name) for the rows whose own name changes in HAND.tsv, and the MANIFEST_RELABEL / LABELS lines still missing; prints, and writes with --write"""
import re,sys,os; sys.path.insert(0,os.environ['N']); import census_pairs as CP; ent=CP.catalog('.'); K=sys.argv[1]; I=os.environ['L']+'/in/'+K+'/'; C={}; M={}
for l in open('rebuild/oracles/auto-re-candidates.tsv').read().splitlines(): q=l.split('\t'); C.setdefault(q[0],q[1])
man=set(l.split('\t')[0] for l in open('rebuild/oracles/manual-re-candidates.tsv'))
for l in open('rebuild/manifest/functions.tsv'): q=l.split('\t'); M.setdefault(q[0],q[1:3])
def nm(n):
    q=re.match(r'\?\?([01_]G?)(.*?)@@',n) if n.startswith('??') else re.match(r'\?(.*?)@@',n)
    if n.startswith('??'): c='::'.join(reversed(q[2].split('@'))); b=c.split('::')[-1]; return c,{'0':b,'1':'~'+b,'_G':"`scalar_deleting_destructor'"}[q[1]]
    p=q[1].split('@'); return '::'.join(reversed(p[1:])),p[0]
ce=[];oe=[];mr=[]
for l in open(I+'HAND.tsv').read().splitlines()[1:]:
    q=l.split('\t'); 
    if q[0]!=q[3]: continue
    c,f=nm(q[2]); a=q[0]; mo=ent[a].get('Module','')
    if mo!=c: ce.append((a,'Module',mo,c))
    if a in C and C[a]!=c+'::'+f: oe.append((a,'name',C[a],c+'::'+f))
    elif a not in C: print('not in auto-re-candidates',a,a in man)
    if a in M and M[a]!=[f,c]: mr.append((a,c,f,M[a][0],M[a][1]))
have={l.split('\t')[0] for l in open(I+'MANIFEST_RELABEL.tsv')}
for n,x in(('CATALOG_EDITS',ce),('ORACLE_EDITS',oe),('relabel missing',[y for y in mr if y[0] not in have])): print(n,*x,sep='\n   ')
if '--write' in sys.argv:
    for n,x in(('CATALOG_EDITS',ce),('ORACLE_EDITS',oe)):
        if x: open(I+n+'.tsv','w').write('address\tfield\told\tnew\n'+''.join('\t'.join(y)+'\n' for y in x))
    t=open(I+'MANIFEST_RELABEL.tsv').read(); open(I+'MANIFEST_RELABEL.tsv','w').write(t+''.join('\t'.join(y)+'\n' for y in mr if y[0] not in have)); open(I+'EDITS.tsv','w').write('row\tedit\tfile\n')
