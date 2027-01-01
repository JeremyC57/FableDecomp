"""fam.py : the copies still to be read, grouped by their difference with types and addresses taken out; one of each group is printed in full, the others by name"""
import sys,os,csv,collections,io,contextlib; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']+'/used'); import show; from show import *
import importlib; R=list(csv.DictReader(open('w/J/SIEVE_ALL.tsv',encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); E={}
for f in('w/J/EMU_A.0','w/J/EMU_A.1'):
    for l in open(f,encoding='latin1'): q=l.rstrip('\n').split('\t'); E[q[0],q[2]]=q
H={tuple(l.split('\t')[:2]) for l in open(K7+'used/HAND.tsv')} if os.path.exists(K7+'used/HAND.tsv') else set()
def gen(t):
    if t.startswith('{') or '?' in t:
        i=t.find('?'); j=i
        m=re.match(r'(.*?)(\?\?[0-9A-Z_]|\?\?\$\w+|\?\w+)@',t); return (m[1].replace('{own}','').replace('{NOWHERE}','')+'FN '+m[2]) if m else 'FN'
    return t
F=collections.OrderedDict(); done=set()
for r in R:
    k=(r['home'],r['group'])
    if k in done or (r['home'],r['row']) in H or (r['home'],'*') in H or E.get(k,['']*4)[3]=='same+': continue
    done.add(k); o=Ob(L7+'w/used/obj/%s.obj'%r['row']); n=ah(r['function']) if ah(r['function']) in o.fn else next(x for x in o.fn if x.startswith(ah(r['function'])[:190])); x,y=side_exe(int(r['home'],16)),side_obj(o,n); D=[]
    kx=[re.sub(r'\+[0-9a-f]+$','+',(m+' '+t)) if m[0]=='j' else m+' '+gen(t) for _,m,t in x]; ky=[re.sub(r'\+[0-9a-f]+$','+',(m+' '+t)) if m[0]=='j' else m+' '+gen(t) for _,m,t in y]; eq=0
    for tg,i1,i2,j1,j2 in difflib.SequenceMatcher(None,kx,ky,autojunk=False).get_opcodes():
        if tg=='equal': D+=['   %-52s'%('%x %s %s'%(x[i][0],x[i][1],gen(x[i][2])))[:100] for i in range(i1,i2)] if i2-i1<5 else ['   %-52s'%('%x %s %s'%(x[i][0],x[i][1],gen(x[i][2])))[:100] for i in(i1,i1+1)]+['   .. %d equal lines'%(i2-i1-4)]+['   %-52s'%('%x %s %s'%(x[i][0],x[i][1],gen(x[i][2])))[:100] for i in(i2-2,i2-1)]
        else: D+=[' R %-50s| C %s'%(('%x %s %s'%(x[i1+k_][0],x[i1+k_][1],gen(x[i1+k_][2])))[:50] if i1+k_<i2 else '',('%x %s %s'%(y[j1+k_][0],y[j1+k_][1],gen(y[j1+k_][2])))[:60] if j1+k_<j2 else '') for k_ in range(max(i2-i1,j2-j1))]
    sig='\n'.join(re.sub(r'0x[0-9a-f]+|\b\d+\b','#',re.sub(r'^( R | *)[0-9a-f]+ ','',re.sub(r'\| C [0-9a-f]+ ','| C ',l))) for l in D); F.setdefault(sig,[]).append((r,D,E.get(k)))
L=sorted(F.values(),key=lambda v:-len(v)); print(len(done),'copies',len(L),'groups',sum(len(v[0][1]) for v in L),'lines')
for i,v in enumerate(L):
    r,D,e=v[0]; print('\n==== G%d  %d copies  %s %s  %s\n  emulator %s'%(i+1,len(v),r['home'],r['row'],r['function'][:140],' | '.join((e[3],e[4],e[5],e[7][:200],e[8][:200])) if e else '-'))
    if len(v)>1: print('  others:',' '.join('%s:%s'%(q[0]['home'],q[0]['row']) for q in v[1:]))
    print('\n'.join(D))
