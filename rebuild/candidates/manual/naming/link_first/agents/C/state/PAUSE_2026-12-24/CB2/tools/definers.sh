# definers.sh CMPDIR ROWFILE RENFILE : gate step 6b's new-self census ahead of the build: landed objects outside the kit that define a name which a STRONG home of the kit takes. Run in the tree with the kit's text. Last line: definers N
D=$1; T=$L/c1f/def_$(basename $1); mkdir -p $T; python3 - $D $2 $3 > $T/syms <<'P'
import sys,os,re,glob
D,rf,nf=sys.argv[1:4]; rows=open(rf).read().split(); ren=dict(l.split('=',1) for l in open(nf).read().split() if '=' in l)
sys.argv=[sys.argv[0],D]; sys.path.insert(0,os.environ['L']+'/tools')
import cmpcopies as C
lead=lambda k: k[2] if isinstance(k[2],str) else (k[2][1] if isinstance(k[2],tuple) else k[2])
for a in rows:
    n=ren.get(a)
    if not n:
        m=re.search(r'(?m)^// Leaf:\s*(\S+)',open('rebuild/src/compiled/'+C.ent[a]['Source'],errors='replace').read()); n=m and m[1]
    if not n or not n.startswith('?'): continue
    o={lead(k):v for k,v in C.sect('%s/%s.new.obj'%(D,a)).items() if k[1].startswith('.text')}
    v=o.get(C.N(n)) or o.get(n)
    if v and v[2] in (0,1,None): print(n)
P
echo "strong names: $(wc -l < $T/syms)"; nice -n 10 python3 $LT/coordinator/kit/orphan_check.py --symbols $T/syms $T $T - - $(cat $2) > $T/log 2>&1; grep -P '\tdefines' $T/ORPHANS.tsv; echo "definers $(grep -cP '\tdefines' $T/ORPHANS.tsv)"
