# dsweep.py OUT : every data reference of every landed row (census cache: symbol, retail target): one address under two names, one name at two addresses
import os,re,sys,hashlib,collections
S=os.environ['S']; W=S+'/wt_coord/'; out=sys.argv[1]; os.makedirs(out,exist_ok=True)
C=collections.defaultdict(dict)
for e in os.scandir(S+'/census/cache'):
    p=e.name.split('.')
    if len(p)==3 and p[2]=='tsv': C[p[0]][p[1]]=e.path
at=collections.defaultdict(lambda: collections.defaultdict(set)); of=collections.defaultdict(lambda: collections.defaultdict(set)); n=miss=refs=0
SKIP=re.compile(r'^(\$|__real@|\?\?_C@|\?\?_7|\?\?_R|__imp_|___sehtable|__ehhandler|\?\?_8|__mm|__xmm|_TI|__TI|__CT|__catch|__unwind|\?\?_9)')
for p in (os.path.join(r,f) for r,_,fs in os.walk(W+'rebuild/src/compiled') for f in fs):
    m=re.search(r'_([0-9a-f]{8})\.cpp$',p)
    if not m: continue
    a=m.group(1); n+=1; h=hashlib.sha1(open(p,'rb').read()).hexdigest(); q=C.get(a,{}).get(h)
    if not q: miss+=1; continue
    for l in open(q,encoding='utf-8',errors='replace').read().split('\n')[1:]:
        c=l.split('\t')
        if len(c)<2 or SKIP.match(c[0]): continue
        t=c[1].lower().replace('0x','')
        if not re.fullmatch('[0-9a-f]{8}',t) or t<'0122c000': continue
        refs+=1; at[t][c[0]].add(a); of[c[0]][t].add(a)
two={t:v for t,v in at.items() if len(v)>1}; multi={s:v for s,v in of.items() if len(v)>1}
def w(f,H,R): open(out+'/'+f,'w').write('\n'.join('\t'.join(x) for x in [H]+R)+'\n')
w('TWO_NAMES.tsv',('address','symbol','rows','examples'),[(t,s,str(len(r)),' '.join(sorted(r)[:6])) for t,v in sorted(two.items()) for s,r in sorted(v.items(),key=lambda x:-len(x[1]))])
w('TWO_PLACES.tsv',('symbol','address','rows','examples'),[(s,t,str(len(r)),' '.join(sorted(r)[:6])) for s,v in sorted(multi.items()) for t,r in sorted(v.items(),key=lambda x:-len(x[1]))])
print('rows',n,'without entry',miss,'data references',refs,'addresses',len(at),'names',len(of)); print('addresses with two names',len(two),'names with two addresses',len(multi))
