"""copyall.py KIT|DIR [all] : copyck.py's test over every row of a handed-over kit (new objects in $L/ho_KIT/lv): copies of other homes that differ from retail there; USED = called from another function of the object. HEAD state: same / new"""
import os,sys,glob
sys.path.insert(0,os.environ['L']+'/tools'); import copyck as c
d=os.environ['L']+'/ho_'+sys.argv[1]; d=d if os.path.isdir(d) else sys.argv[1]; n=0
SS={l.split('\t')[0]:l.split('\t')[1] for l in open(os.environ['W']+'/rebuild/oracles/self_symbols.tsv',errors='replace') if '\t' in l}
for p in sorted(glob.glob(d+'/lv/**/*.obj',recursive=True)):
    a=os.path.basename(p)[:8]; h=d+'/own_head/%s.obj'%a; H=c.funcs(h) if os.path.exists(h) else {}
    for q in c.check('/nonexistent',p,SS.get(a)):
        if q[0]==a: continue
        N=c.funcs(p); n+=1; print(a,'copy of',q[0],q[1][:110],q[2],'USED' if q[3] else 'unused','same as HEAD' if H.get(q[1])==N[q[1]] else 'NEW')
print(n,'differing copies')
