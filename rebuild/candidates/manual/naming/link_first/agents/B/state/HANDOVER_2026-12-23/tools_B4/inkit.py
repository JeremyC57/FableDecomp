"""inkit.py KDIR : copies inside the kit's own new objects of every name that a kit row takes (own.tsv), compared with that row's own function: the ones that differ"""
import sys,os,subprocess,re
K=sys.argv[1]; C='w2/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'; rows=open(K+'/rows.txt').read().split(); own={}
for l in open(K+'/own.tsv'):
    p=l.rstrip('\n').split('\t'); own[p[0]]=p[1:]
D={a:open('%s/n/%s.obj'%(K,a),'rb').read() for a in rows if os.path.exists('%s/n/%s.obj'%(K,a))}; n=0
def defs(a):
    t=subprocess.run(['llvm-nm','--defined-only',K+'/n/%s.obj'%a],capture_output=True,text=True).stdout; return {l.split()[-1] for l in t.split('\n') if l.strip()}
N={a:defs(a) for a in D}
def use(a,s):
    try: t=open('k10/f/%s/out'%a).read()
    except OSError: return '?'
    return next(('used' if 'reach=y' in l or 'leaf=y' in l else 'unused' for l in t.split('\n') if l.split() and l.split()[-1]==s),'?')
for h,(o,w) in sorted(own.items()):
    if h not in D: continue
    for a in rows:
        if a==h or a not in N or w not in N[a]: continue
        r=subprocess.run(['python3',C,w,K+'/n/%s.obj'%a,K+'/n/%s.obj'%h,'--norm-anon'],capture_output=True,text=True).stdout
        if 'IDENTICAL' not in r: n+=1; print("SELECTION_ONLY" if r.count("same")>=4 and r.count("DIFF")==1+("DIFFERENT" in r) else "DIFFERS",a,'copy of',h,use(a,w),'renamed' if o!=w else 'same name',re.sub(r'\s+',' ',' '.join(re.findall(r'size\t\S+\t\S+|no definition',r))),w[:90])
print('inkit: %d objects, %d copies differ'%(len(D),n))
