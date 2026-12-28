from patches import *
import pickle
LIB=[p for r in(W+'rebuild/candidates/manual/naming/link_first/agents/',S+'lanes/CB2/r/',S+'lanes/CB1/k/') for p in glob.glob(r+'**/*.patch',recursive=True) if os.path.isfile(p)]
IX=C.defaultdict(list);sz=0;seen=set()
for p in LIB:
    try:P=parts(p)
    except Exception as e:continue
    for f,h in P.items():
        k=(f,hash(h))
        if k in seen or '/include/' in f:continue
        seen.add(k);IX[f].append(p)
pickle.dump(dict(IX),open(ORD+'eng/libidx.pkl','wb'))
R=[l.split('\t') for l in open(ORD+'HOW.tsv',errors='surrogateescape').read().split('\n')[1:] if l]
H={r[0] for r in R if r[2] in('how','check','not applicable')};print(len(LIB),len(IX),len(H),'how files with a library patch',len(H&set(IX)),'src',sum('/src/' in f for f in H&set(IX)))
print(C.Counter('/'.join(p.replace(W,'').replace(S,'').split('/')[-4:-1])[:50] for f in H&set(IX) for p in IX[f]).most_common(25))
