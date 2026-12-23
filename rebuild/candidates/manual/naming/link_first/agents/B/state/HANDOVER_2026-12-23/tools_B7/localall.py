# localall.py KDIR [--md] : every row-local class model in the kit's row texts (the reading of local_models.py), marked new or at HEAD, with the shared header of that name. --md: README lines.
import sys,re,glob,os,subprocess,importlib.util
B='LANEROOT/p9_b7/'; K=B+sys.argv[1]+'/'; os.chdir(B+'hw')
s=importlib.util.spec_from_file_location('lm',B+'wt2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py'); m=importlib.util.module_from_spec(s); s.loader.exec_module(m)
R=[]
for a in open(K+'A.txt').read().split():
    p=K+'p/%s.cpp'%a
    if not os.path.exists(p): continue
    n=m.models(open(p,encoding='utf-8',errors='replace').read()); o=K+'hd/orig_%s.cpp'%a; f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); h=m.models(subprocess.run(['git','-C',B+'wt2','show','origin/FullDecomp:'+f[0]],capture_output=True).stdout.decode('utf-8','replace')) if f else set()
    for c in sorted(n):
        e=glob.glob('rebuild/include/engine/%s.h'%c)+glob.glob('rebuild/include/engine/*_%s.h'%c); R.append((a,c,c in h,bool(e)))
if '--md' not in sys.argv:
    for r in R: print(*r)
g={}
for a,c,w,e in R: g.setdefault(a,[]).append('`%s`%s%s'%(c,'' if w else ' (new)',' [header]' if e else ''))
if '--md' in sys.argv: print('; '.join('0x%s: %s'%(a.upper(),', '.join(L)) for a,L in g.items())+'.')
print(sys.argv[1],len(R),'models in',len(g),'rows, new',sum(not r[2] for r in R))
