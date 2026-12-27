#!/usr/bin/env python3
# pkleaf.py KIT...: unwind rows without a // Leaf: line: does pk_all, called as respell_batch calls it (--leaf= empty), gain a NEQ copy that is not there with the parent's name? Those rows need a // Leaf: line
import os,re,subprocess,sys,glob
L=os.environ['L']; T=os.environ.get('PKT',os.environ['S']+'/wt_cb4_t'); pk=T+'/tools/decomp_pipeline/linux_lane/lane_tools/pk_all/pk_all.py'
FS={f[-12:-4]:f for f in glob.glob(T+'/rebuild/src/compiled/01/*/*.cpp')}
def neq(o,r,leaf):
    t=subprocess.run(['python3','-I','-B',pk,o,r,'--leaf='+leaf,'--tsv'],capture_output=True,text=True,cwd=T).stdout
    return {(q[2],q[-1]) for q in (l.split('\t') for l in t.splitlines()) if q[0]=='NEQ' and len(q)>2}
for k in sys.argv[1:]:
    P=re.split(r'(?m)^(?=diff --git )',open(L+'/k/%s.patch'%k,encoding='latin-1').read()); n=b=0
    for r in sorted({l.split()[0] for l in open(L+'/pm/pt_%s.lst'%k) if l.startswith('01')}):
        t=open(FS[r],encoding='latin-1').read(); d=[x for x in P if x.startswith('diff') and '_%s.cpp '%r in x.split('\n')[0]]
        if re.search(r'(?m)^// Leaf:',t) or d and re.search(r'(?m)^\+// Leaf:',d[0]): continue
        n+=1; O=L+'/v12/kt/obj/%s/%s.'%(k,r)
        if not os.path.exists(O+'n.obj'): print(k,r,'NOOBJ'); continue
        g=neq(O+'n.obj',r,'')-neq(O+'h.obj',r,'')
        if g: b+=1; print(k,r,sorted(g)[:3])
    print(k,'without Leaf line',n,'gain',b)
