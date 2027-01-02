"""plan182.py : groups without a full unit, judged as if the unit held the functions it lacks; only what then still fails is printed -> w/UN/PLAN182.tsv"""
import sys,os; os.environ['LIB']='1'; sys.argv=['x','w/UN/ctl']; exec(open('w/J/unitgen.py').read())
M={l.split('\t')[2]:l.rstrip('\n').split('\t') for l in open('w/UN/MISS.tsv')}; out=open('w/UN/PLAN182.tsv','w'); c=collections.Counter(); ex=collections.defaultdict(list)
for g in [l.rstrip('\n').split('\t') for l in open('w/J/DBLGRP.tsv')][1:]:
    if g[1]=='one unit holds all': continue
    m=M[g[4]]; lack={x.split(':')[0]:x.split(':')[1] for x in m[4].split(' ')} if m[4] else {}; lack={a:k for a,k in lack.items()}
    try: rows,thin,why,fl,f=judge(g)
    except Exception as e: why=['judge: %r'%e]; f='-'; rows=thin=[]
    dif=[w for w in why if re.match(r'R2 \S+ (differs|unknown)',w)]
    why=[w for w in why if not re.match(r'R2 \S+ missing',w) and not any(w.startswith('R5 '+a+' is the only object with') and LEAF[a][:70] in w for a in lack)]

    k=(m[0][:42],m[1],'GetParentScript only' if set(lack.values())=={'?GetParentScript'} else 'GetParentScript + 1' if '?GetParentScript' in lack.values() else 'other, %d lacking'%len(lack),'clean' if not why else ' '.join(sorted({w[:2] for w in why})))
    c[k]+=1; ex[k].append(g[4]); print(*k,g[4],' '.join(thin),f,m[4],' | '.join(why) or '-',sep='\t',file=out)
for k,v in sorted(c.items(),key=lambda x:-x[1]): print(v,*k,ex[k][:3],sep=' ; ')
