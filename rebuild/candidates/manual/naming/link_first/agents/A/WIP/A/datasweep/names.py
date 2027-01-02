# names.py STATICS.pkl OUT : every variable address of Fable.exe that the landed rows' own functions use, with its names (from ED6's statics.py over all objects)
import pickle,sys,re,collections,os
G,E=pickle.load(open(sys.argv[1],'rb')); out=sys.argv[2]; os.makedirs(out,exist_ok=True); D=collections.defaultdict(lambda: collections.defaultdict(list))
for K,t in ((G,'static'),(E,'extern')):
    for x,v in K.items():
        for a,(nm,w,rows,k) in v.items(): D[x][(nm,t if t=='static' else ('extern' if k=='extern' else k))].append((a,w))
N=lambda s: re.sub(r'\?A0x[0-9a-f]{8}','?A0x',s); short=lambda s: (re.match(r'\??_?([^@?]+)',s) or [s,s])[1]
c=collections.Counter(); rows=[]; units=collections.defaultdict(set)
for x,v in sorted(D.items()):
    if not 0x401000<=x<0x1445000: c['outside']+=1; continue
    names={n for n,_ in v}; kinds={k for _,k in v}; anon=any('?A0x' in n for n in names); st='static' in kinds; objs={a for l in v.values() for a,_ in l}
    if len(names)==1 and (kinds!={'static'} or len(objs)==1): c['one name']+=1; continue
    if len({n for n,_ in v})==1: k='static in several files'
    elif len({N(n) for n in names})==1: k='unnamed namespace, several files'
    elif len({short(n) for n in names})==1: k='one variable, unnamed/static and another spelling' if anon or st else 'same variable name, other spelling (type, class, access)'
    else: k='different variable names'
    c[k]+=1; units[k]|=objs; rows.append((k,'%08x'%x,'w' if any(w for l in v.values() for _,w in l) else '-',str(len(objs)),' | '.join('%s [%s] %s%s'%(n[:90],t,' '.join(sorted(a+('*' if w else '') for a,w in l)[:5]),' +%d'%(len(l)-5) if len(l)>5 else '') for (n,t),l in sorted(v.items(),key=lambda z:-len(z[1])))))
open(out+'/NAMES_OF_DATA.tsv','w').write('kind\taddress\twritten\tobjects\tnames\n'+'\n'.join('\t'.join(r) for r in sorted(rows))+'\n')
print('addresses',len(D)); [print(v,k,'- objects',len(units.get(k,()))) for k,v in c.most_common()]
