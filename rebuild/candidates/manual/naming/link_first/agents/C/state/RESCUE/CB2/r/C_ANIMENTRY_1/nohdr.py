import sys,os; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); sys.argv=['x','']; import tri
for a in open(tri.A+'in_all.txt').read().split():
    t=tri.src(a)
    if 'engine/CAnimationEntry.h' not in t:
        p=[f for f in tri.tl.FL if f.endswith('_%s.cpp'%a)][0]; raw=tri.tl.head(p); print(a,len(t.split('\n')),tri.tl.flags(a),p.split('/')[-1],'THIN' if 'src/compiled' in raw else '')
