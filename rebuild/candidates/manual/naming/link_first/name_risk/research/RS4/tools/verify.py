"""verify.py <out.tsv> [--break]: compiles every delivered file proven/<row>.cpp once more and checks it against PROVEN.tsv (own function against Fable.exe, every PASS edit of the row in it).
--break: 40 of the files get a deliberate mistake (one number or comparison in the row's own function changed) and must be reported."""
import sys,os,re,random,collections as C; import batch as B
E=C.defaultdict(list)
for l in open(B.H+'PROVEN.tsv'):
    w=l.rstrip('\n').split('\t')
    if w[3]=='PASS' and not w[1].startswith('auto_header'): E[w[0]].append((w[1],w[2]))
T={a:open(B.H+'proven/%s.cpp'%a,encoding='utf-8').read() for a in E}; rows=sorted(E)
if '--break' in sys.argv:
    random.seed(5)
    def spots(a):
        """numbers and ==, !=, +, - inside the text of the row's own function (not the helper, a comment or a # line)"""
        t=T[a]; out=[]
        for n in B.OWN[a]:
            f=[x for x in B.info(n,a).get('func',()) if x[0].startswith('src/')]
            if len(f)!=1: continue
            L=t.split('\n'); q=len('\n'.join(L[:f[0][1]-1])); b=t.find('{',q); e=t.find('\n}',b)
            for x in re.finditer(r'(?<![\w.])(\d+)(?![\w.])|==|!=',t[b:e]):
                s=t.rfind('\n',0,b+x.start())+1; l=t[s:b+x.start()]
                if '//' not in l and l.strip()[:1]!='#' and '"' not in l and not re.search(r'\breinterpret|unproven|pad',l): out.append((b+x.start(),b+x.end()))
        return out
    P={a:spots(a) for a in rows}; rows=random.sample([a for a in rows if P[a]],40)
    for a in rows:
        s,e=random.choice(P[a]); w=T[a][s:e]; T[a]=T[a][:s]+{'==':'!=','!=':'=='}.get(w,str(int(w)+4) if w.isdigit() else w)+T[a][e:]
        print(a,w,T[a][T[a].rfind('\n',0,s)+1:T[a].find('\n',s)].strip()[:100])
O=B.compile_all({a:(a,T[a]) for a in rows}); n=C.Counter()
with open(sys.argv[1],'w') as f:
    for a in rows: v=B.judge(a,E[a],O[a]); n[v[0]]+=1; f.write('\t'.join((a,)+v)+'\n')
print(n,'of',len(rows))
