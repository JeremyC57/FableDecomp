"""m2.py IN OUTDIR : what the link takes. IN.copies.tsv + IN.def.pkl (m1.py), w/M/VERD.pkl, link_order.txt -> RESULT lists"""
import sys,os,pickle,collections,re,csv
I,O=sys.argv[1:3]; W=os.environ['W']+'/'; os.makedirs(O,exist_ok=True); D,REF,cn,rows=pickle.load(open(I+'.def.pkl','rb')); V=pickle.load(open('w/M/VERD.pkl','rb'))
up={}; 
for l in open(os.environ.get('UNITS','w/M/units.tsv')):
    q=l.rstrip('\n').split('\t')
    if q[1]=='thin': up[q[0]]=q[2]
def unit(a):
    while a in up: a=up[a]
    return a
pos={}
for i,l in enumerate(x.strip() for x in open(os.environ.get('ORDER',W+'rebuild/oracles/link_order.txt')) if x.strip() and x[0]!='#'): pos.setdefault(unit(l),i)
nop={u for L in D.values() for u,*_ in L if u not in pos}; P=lambda u:pos.get(u,10**9)
def verdict(h,f):
    L=V.get((h,f),[]); r=[x for x in L if not x[1].startswith('emulator same') and not x[1].startswith('emulator differs') and not x[1].startswith('emulator un') and not x[1].startswith('emulator err')]
    if r: return r[0]
    for w in ('different','shown','not shown'):
        for x in L:
            if x[0]==w: return x
    s=V.get((h,'*'))
    return s[0] if s else ('not shown','no verdict for this form')
import glob
def NM(a,M={}):
    if a not in M:
        f=glob.glob(W+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(a[:2],a[2:4],a)); m=re.search(r'^// Leaf: (\S+)',open(f[0],encoding='latin1').read(),re.M) if f else None; M[a]=m[1] if m else 'no row' if not f else 'no Leaf line'
    return M[a]
R=list(csv.DictReader(open(I+'.copies.tsv',encoding='latin1'),delimiter='\t',quoting=csv.QUOTE_NONE)); E=collections.defaultdict(dict)
for r in R:
    if r['state'] in('differs','unknown'): E[r['function']][r['unit']]=r
def w(n,H,L):
    with open(O+'/'+n,'w',encoding='latin1') as f: f.write('\t'.join(H)+'\n'); f.writelines('\t'.join(map(str,l))+'\n' for l in L)
    print(n,len(L))
T1=[]; WIN={}
for n,rr in E.items():
    L=D.get(n)
    if not L or '?A0x' in n: continue      # a name of an unnamed namespace holds a hash of its file: every object has a function of its own
    first=min(L,key=lambda x:P(x[0])); WIN[n]=first; eq=[x for x in L if x[2]=='equal']
    if first[2]=='equal': continue
    r=rr[first[0]]; h=r['home']; v=verdict(h,r['form']) if r['state']=='differs' else ('unknown target','')
    hu=unit(h); holds=any(x[0]==hu for x in L); T1.append((v[0],r['state'],h,first[0],first[1],r['used'],REF.get(n,0),len(L),len(eq),min([P(x[0]) for x in eq] or [-1]),P(first[0]),'yes' if holds else 'no',NM(h),r['form'],v[1],r['text'],n))
K={'different':0,'not shown':1,'unknown target':2,'shown':3}; T1.sort(key=lambda x:(K[x[0]],-x[6],x[2])); w('TAKEN.tsv','verdict state home first_object kind used_in_it objects_that_refer_to_it definers equal_definers first_equal_place place home_object_defines_the_name name_at_the_home form verdict_source text function'.split(),T1)
print('  taken by verdict, referred to or not',collections.Counter((x[0],'referred to' if x[6] else 'by nobody') for x in T1))
U=[]; 
for r in R:
    if r['state'] in('differs','unknown') and r['used'] not in('no',):
        n=r['function']; v=verdict(r['home'],r['form']) if r['state']=='differs' else ('unknown target',''); f=WIN.get(n); how='own row' if r['used']=='own' else 'its own copy (static)' if r['kind']=='static' else 'its own copy (unnamed namespace)' if '?A0x' in n else 'itself' if f and f[0]==r['unit'] else 'equal body of '+f[0] if f and f[2]=='equal' else 'other copy of '+f[0] if f else '?'
        U.append((v[0],r['state'],r['home'],r['unit'],r['kind'],r['used'],how,r['form'],v[1],r['chain'],r['text'],n))
U.sort(key=lambda x:(K[x[0]],x[2],x[3])); w('USED.tsv','verdict state home unit kind used link_takes form verdict_source chain text function'.split(),U); c=collections.Counter((x[0],re.sub(r' of .*','',x[6])) for x in U); [print('  ',k,n) for k,n in sorted(c.items())]
ST=[(r['home'],r['unit'],r['state'],r['used'],r['form'],'%s: %s'%(('its own copy, unnamed namespace; ' if '?A0x' in r['function'] else 'beats its home ' if P(r['unit'])<P(unit(r['home'])) else 'stands behind its home '),unit(r['home'])) if any(x[0]==unit(r['home']) for x in D.get(r['function'],())) else 'home object does not define this name',r['text'],r['function']) for r in R if r['kind']=='strong' and r['state'] in('differs','unknown') and r['used']!='own']; w('STRONG.tsv','home unit state used form against_the_home text function'.split(),ST)
NN=[(r['home'],r['unit'],r['kind'],r['state'],r['used'],r['form'],REF.get(r['function'],0),sum(x[2]=='equal' for x in D.get(r['function'],())),NM(r['home']),r['text'],r['function']) for r in R if r['state'] in('differs','unknown') and r['used']!='own' and r['kind']!='static' and not any(x[0]==unit(r['home']) for x in D.get(r['function'],()))]; w('NAME_NOT_AT_HOME.tsv','home unit kind state used form objects_that_refer_to_it equal_definers name_at_the_home text function'.split(),NN)
OW=[r for r in R if r['used']=='own' or r['state'] in('own function not found','no object')]; w('OWN.tsv',list(R[0]),[tuple(r.values()) for r in OW])
pass
print('units without a line in link_order.txt that define something',len(nop),sorted(nop)[:8]); print('used differing forms by home',len({(x[2],x[7]) for x in U}))
