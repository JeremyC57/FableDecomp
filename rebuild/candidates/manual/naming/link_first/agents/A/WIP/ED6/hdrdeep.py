"""hdrdeep.py OUTDIR INCNEW : rows whose source or test reaches a changed header at any depth but that respell_batch.header_includers (3 levels) does not list, through the same equiv_check.py, in 2 parts side by side. Changed headers = files of INCNEW that differ from HEAD's."""
import os,re,glob,subprocess,sys,filecmp,collections
W=os.environ['S']+'/lanes/ED2/snap'; os.chdir(W); out,new=os.path.abspath(sys.argv[1]),os.path.abspath(sys.argv[2]); os.makedirs(out,exist_ok=True)
LT='tools/decomp_pipeline/linux_lane/lane_tools/'; sys.path.insert(0,'tools/decomp_pipeline')
import naming_status as NS
inc=collections.defaultdict(set)
for p in glob.glob('rebuild/include/**/*',recursive=True):
    if os.path.isfile(p): inc[os.path.basename(p)]|={os.path.basename(x) for x in re.findall(r'#\s*include\s+"([^"]+)"',open(p,encoding='latin1').read())}
ch={os.path.basename(p) for p in glob.glob(new+'/**/*.h',recursive=True) if not os.path.exists('rebuild/include/'+os.path.relpath(p,new)) or not filecmp.cmp(p,'rebuild/include/'+os.path.relpath(p,new),False)}
print('changed',sorted(ch))
def rows(n):
    f=set(); L=NS.landed_rows()
    for d in('rebuild/src/compiled','rebuild/tests'):
        for p in glob.glob(d+'/**/*.cpp',recursive=True):
            if any(os.path.basename(x) in n for x in I[p]): f.add(p)
    return f
I={p:re.findall(r'#\s*include\s+"([^"]+)"',open(p,encoding='latin1').read()) for d in('rebuild/src/compiled','rebuild/tests') for p in glob.glob(d+'/**/*.cpp',recursive=True)}
n=set(ch); lev=[]
while True:
    m=n|{h for h,s in inc.items() if s&n}; lev.append(m)
    if m==n: break
    n=m
a,b=rows(lev[min(2,len(lev)-1)]),rows(n)
def close(f):   # rows that include a reached row source, any depth
    while True:
        g=f|{p for p,x in I.items() if any(os.path.normpath(os.path.join('rebuild/include',q)) in f for q in x if 'src/compiled/' in q)}
        if g==f: return f
        f=g
a,b=close(a),close(b); num=lambda s:{m[1] for p in s for m in [re.search(r'_([0-9a-f]{8})(_test)?\.cpp$',p)] if m}
A,B=num(a),num(b); L=sorted(B-A); print('headers',len(lev[min(2,len(lev)-1)]),'->',len(n),'levels',len(lev),'rows within 3 levels',len(A),'any depth',len(B),'missed',len(L))
open(out+'/missed.txt','w').write('\n'.join(L)+'\n'); open(out+'/all.txt','w').write('\n'.join(sorted(B))+'\n')
