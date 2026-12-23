# funcmiss.py KDIR : for every funclet row of the kit, the names leafeq --eh misses (after a stopped build: KDIR/out/_work/obj); prints row, old, new
import sys,os,re,glob,subprocess
K=sys.argv[1].rstrip('/'); W=os.environ['W']; LT=os.environ['LT']; sys.path[:0]=[W+'/'+LT+'/coordinator/kit',W+'/'+LT+'/coordinator']; os.chdir(W)
import funclet_row as FR
OB=K+'/out/_work/obj/'; F=OB+'funclet_kit'; LQ=[l.rstrip('\n').split('\t') for l in open(F+'/LEAFEQ.tsv')]
for f in sorted(glob.glob(K+'/p/012*.cpp')):
    o=os.path.basename(f)[:8]
    h=glob.glob(W+'/rebuild/src/compiled/01/21/*_%s.cpp'%o)
    if f.endswith('_test.cpp'): continue
    if not h or not os.path.exists(OB+o+'.new.obj'): print('#',o,'no object'); continue
    head=subprocess.run(['git','show','HEAD:'+h[0][len(W)+1:]],capture_output=True,text=True).stdout; p,off,why=FR.key(head,open(f).read(),FR.unit_rows(FR.option_s(F+'/OPTION_S.tsv')),FR.leafeq_rows(F))
    if why: print('#',o,why); continue
    par=[l for l in LQ if l[0]==p]
    if not par: print('#',o,'parent',p,'has no LEAFEQ line'); continue
    hl,nl=par[0][1:3]; mf=OB+o+'.leafmap'; mf=mf if os.path.exists(mf) else OB+o+'.map'
    r=subprocess.run(['python3',W+'/'+LT+'/coordinator/kit/leafeq.py']+FR.options(p,off,F)+[OB+o+'.head.obj',OB+o+'.new.obj',hl,nl,mf],capture_output=True,text=True); t=r.stdout+r.stderr
    m=re.findall(r'no map line gives (\S+), which is (\S+) in the new',t)
    print('#',o,p,'rc',r.returncode,len(set(m)),t.strip().split('\n')[-1][:120])
    for x in sorted(set(m)): print(o,*x,sep='\t')
