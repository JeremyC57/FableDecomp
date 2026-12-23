"""linkorder.py [--same] [--test]: an object order in which every landed row stands before the objects that hold a differing copy of its function, so that link.exe
(which keeps the FIRST pick-any copy, proved by linkpick.py) takes the row's code everywhere. Default: only copies that behave otherwise or are not decided;
--same: all differing copies. Retail's start-up order (exe_third/order.tsv) is kept. Writes lists/link_order.txt (all objects) and lists/link_order_first.tsv
(what must stand before what), work/cycles.tsv (copies for which no order exists). Copies with a strong definition on either side are left out: they are LNK2005 in any order.
--test: puts one constraint the wrong way round and one ring in; the check must report both."""
import os,re,sys,pickle,heapq,collections as C
S=os.environ['S'];H=S+'/research/RS4/'
L=pickle.load(open(H+'work/final.pkl','rb')); allc='--same' in sys.argv
X=[d for d in L if 2==d['sel']==d['hsel'] and (allc or d['beh']!='same')]
objs=[re.search(r'([^/\\]+)\.obj',l)[1] for l in open(S+'/lanes/LK2/exe_third/objs_sorted.txt') if '.obj' in l]
pos={o:i for i,o in enumerate(objs)}
P=[]
for l in open(S+'/lanes/LK2/exe_third/order.tsv').read().split('\n')[1:]:
    w=l.split('\t')
    if len(w)>3 and w[0].isdigit() and w[3] in pos: P.append((int(w[0]),w[3]))
P=[o for _,o in sorted(P)]
E=C.defaultdict(set)
for a,b in zip(P,P[1:]):
    if a!=b: E[a].add(b)
Q=[d for d in X if d['home'] in pos and d['ob'] in pos]
for d in Q: E[d['home']].add(d['ob'])
def order(E):
    I=C.Counter(b for a in E for b in E[a]); h=[(pos[o],o) for o in objs if not I[o]]; heapq.heapify(h); out=[]
    while h:
        _,o=heapq.heappop(h); out.append(o)
        for b in E.get(o,()):
            I[b]-=1
            if not I[b]: heapq.heappush(h,(pos[b],b))
    return out
def check(o,E):
    p={x:i for i,x in enumerate(o)}; return [(a,b) for a in E for b in E[a] if p.get(a,9e9)>=p.get(b,9e9)]
cut=[]
while True:
    o=order(E)
    if len(o)==len(objs): break
    rest=set(objs)-set(o); R={a:{b for b in E[a] if b in rest} for a in rest if a in E}
    # take one edge of a ring out: walk until a node comes back
    pre=C.defaultdict(set)
    for a in R:
        for b in R[a]: pre[b].add(a)
    v=next(iter(sorted(rest))); seen=[]
    while v not in seen: seen.append(v); v=sorted(pre[v])[0]
    ring=seen[seen.index(v):]+[v]; ring=ring[::-1]
    st={(a,b) for a,b in zip(P,P[1:])}
    e=next((a,b) for a,b in zip(ring,ring[1:]) if (a,b) not in st); E[e[0]].discard(e[1]); cut.append(e)
if '--test' in sys.argv:
    k=next(a for a in E if E[a] and a in {d['home'] for d in Q}); b=next(iter(E[k])); w=o[:]; i,j=w.index(k),w.index(b); w[i],w[j]=w[j],w[i]
    E2={a:set(s) for a,s in E.items()}; E2.setdefault(b,set()).add(k)
    print('wrong place reported:',(k,b) in check(w,E),'; ring found:',len(order(E2))<len(objs)); sys.exit()
os.makedirs(H+'lists',exist_ok=True); open(H+'lists/link_order.txt','w').write('\n'.join(o)+'\n')
first=[d for d in Q if pos[d['ob']]<pos[d['home']]]
with open(H+'lists/link_order_first.tsv','w') as f:
    f.write('row_object\tmust_stand_before\tfunction\tbehaviour_of_the_copy\tname_used\n'); f.writelines('%s\t%s\t%s\t%s\t%s\n'%(d['home'],d['ob'],d['n'],d['beh'],d['used']) for d in first)
C_=[d for d in Q if (d['home'],d['ob']) in set(cut)]
with open(H+'work/cycles.tsv','w') as f: f.writelines('%s\t%s\t%s\t%s\n'%(d['home'],d['ob'],d['n'],d['beh']) for d in C_)
print(len(Q),'copies need their row first;',len(first),'stand before it in the present order;',len(cut),'constraints cannot be kept (rings), copies behind them',len(C_),[ (d['home'],d['ob'],d['n'][:50],d['beh']) for d in C_][:6]); print('violations left',len(check(o,E)))
