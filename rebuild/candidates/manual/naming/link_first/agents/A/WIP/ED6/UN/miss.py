"""miss.py : the groups of DBLGRP.tsv that no unit holds whole: which row functions the best unit lacks, whether it lacks them wholly or holds them different, and how many source lines the missing bodies have -> w/UN/MISS.tsv"""
import sys,os; os.environ['LIB']='1'; sys.argv=['x','w/UN/ctl']; exec(open('w/J/unitgen.py').read())
G=[l.rstrip('\n').split('\t') for l in open('w/J/DBLGRP.tsv')][1:]; G=[g for g in G if g[1]!='one unit holds all']; out=open('w/UN/MISS.tsv','w'); c=collections.Counter(); nm=lambda n:re.match(r'\?\?_G|\?\?_E|\?\?[0-9A-Z]|\?\w+|.*',n)[0]
for g in G:
    u=g[4]; rows=sorted({a for x in g[6].split() for a in ROWS[x]}); o=ob(u); M=[]
    for a in rows:
        n=own_(o,a); r=compare(o,n,a)[0] if n else 'missing'
        if r!='equal': M.append((a,nm(LEAF.get(a) or '?'),r))
    scr=bool(re.search('NScript',LEAF.get(u) or '')); t=(tuple(sorted({m[1] if m[1] in('??_G','??0','??1','?Alloc','?GetParentScript') else 'method' for m in M})),tuple(sorted({m[2] for m in M})),len(M)); c[(g[0][:44],'script' if scr else 'engine')+t]+=1
    print(g[0],'script' if scr else 'engine',u,g[5],' '.join('%s:%s:%s'%m for m in M),g[6],sep='\t',file=out)
for k,v in c.most_common(40): print(v,*k)
