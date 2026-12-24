# mkhand.py KITDIR [-n]: KIT.tsv and HAND.tsv of every changed row of W, read from the census pairs of HEAD and the new objects; prints what cannot be paired
from lib import *
sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
from concurrent.futures import ThreadPoolExecutor
K=sys.argv[1]; os.makedirs(K,exist_ok=True)
rows=sorted({re.search(r'_([0-9a-f]{8})\.cpp',l)[1] for l in subprocess.run(['git','-C',W,'status','--porcelain','--','rebuild/src/compiled'],capture_output=True,text=True).stdout.split('\n') if l})
newleaf={a:re.search(r'^// Leaf:[ \t]*(\S+)',open(W+'/'+src(a),errors='replace').read(),re.M) for a in rows}
pin={}   # names given by hand: address -> name
if os.path.exists(K+'/PIN.tsv'):
    for l in open(K+'/PIN.tsv').read().split('\n'):
        q=l.split('\t')
        if len(q)>1: pin[q[0]]=q[1]
EXTRA=collections.defaultdict(list)
if os.path.exists(K+'/EXTRA.tsv'):
    for l in open(K+'/EXTRA.tsv').read().split('\n'):
        q=l.split('\t')
        if len(q)>3: EXTRA[q[0]].append(tuple(q[1:4]))
SF=selfs(); T,U=bind()
def name(t):
    if t in pin: return [pin[t]]
    if t in rows and newleaf[t] and newleaf[t][1].startswith('?') and newleaf[t][1].count('@')>1: return [newleaf[t][1]]
    p=pairs(t) if t in cat() else None
    if p and p[1]: return [p[1]]
    return ([SF[t]] if t in SF else [])
def work(a):
    o=L+'/obj/%s.new.obj'%a; k,m=cc(src(a),o,flags(a))
    if k: return a,None,m[-500:]
    s={x['name'] for x in coff(o)[1].values()}; return a,s,''
N=lambda s:re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s)
hand=[]; bad=0
with ThreadPoolExecutor(3) as ex:
    for a,s,m in ex.map(work,rows):
        if s is None: print(a,'CC',m); bad+=1; continue
        g,me,ps=pairs(a); ns={N(x) for x in s}; got=set()
        nl=newleaf[a][1] if newleaf[a] else ''
        for old,t in [(me,a)]+ps:
            if N(old) in ns: continue
            c=[nl] if t==a and nl.count('@')>1 else name(t)+[x for x in sorted(U.get(t,())) if x!=old]
            c=[x for x in c if N(x) in ns and x!=old]
            if not c: print(a,'UNPAIRED',old[:110],t,name(t)[:1]); bad+=1; continue
            if c[0].startswith('??_G') and t!=a and '??_E'+c[0][4:] in s: c[0]='??_E'+c[0][4:]   # a thunk jumps to the ??_E alias of the class's ??_G
            if (old,c[0]) not in got: got.add((old,c[0])); hand.append((a,old,c[0],t))
            if c[0]!=(name(t) or [c[0]])[0]: print(a,'note: name at',t,'is',name(t)[0][:90],'row uses',c[0][:90])
        if not got:
            o=L+'/obj/%s.head.obj'%a; hs={x['name'] for x in coff(o)[1].values()} if os.path.exists(o) else set()
            gone=[x for x in hs-s if not re.search(r'^\$|^\.|^\?\?_C|\$L\d|\$T\d',x)]; new=[x for x in s-hs if not re.search(r'^\$|^\.|^\?\?_C|\$L\d|\$T\d',x)]
            if gone and a in EXTRA:
                for o_,n_,t_ in EXTRA[a]: assert o_ in gone and n_ in s,(a,o_,n_); hand.append((a,o_,n_,t_))
            elif gone: print(a,'NO PAIR',gone[:4],new[:4]); bad+=1
            hand.append((a,me,me,a))      # keeps its name: an identity line, so that the builder proves it
by=collections.OrderedDict()
for a,o,n,t in hand: by.setdefault((t,n),[]).append(a)
fam=os.path.basename(K.rstrip('/'))
open(K+'/HAND.tsv','w').write('owner\told\tnew\ttarget\n'+''.join('\t'.join(x)+'\n' for x in hand))
open(K+'/KIT.tsv','w').write('address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags\n'+''.join('%s\t%s\trespell\t%s\thand_port\t%s\t%s\t\n'%(t,fam,'self' if t in o else 'callee',n,','.join(sorted(set(o)))) for (t,n),o in sorted(by.items())))
print(len(rows),'rows',len(hand),'pairs',len(by),'names',bad,'open')
