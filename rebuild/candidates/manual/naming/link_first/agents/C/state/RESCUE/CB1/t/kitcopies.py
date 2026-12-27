"""kitcopies.py KIT NEWDIR OLDDIR ROW...: every function that ROW's draft object defines besides its own, against the kit's own object of the home (names of HAND.tsv and new6b.tsv), and against ROW's HEAD object (changed, gained, lost)"""
import os,sys,subprocess
L=os.environ['L']; S=os.environ['S']; K,N,O=sys.argv[1:4]; R=sys.argv[4:]; CMP=S+'/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/comdat_cmp.py'
own={}
for f,i,j in (('HAND.tsv',0,2),('new6b.tsv',0,2)):
    p=L+'/k/%s/%s'%(K,f)
    if os.path.exists(p):
        for l in open(p):
            q=l.rstrip('\n').split('\t')
            if len(q)>2 and (f!='HAND.tsv' or len(q)>3 and q[0]==q[3]): own.setdefault(q[j],q[0])
def defs(o):
    r=set()
    for l in subprocess.run(['llvm-objdump','-t',o],capture_output=True,text=True).stdout.splitlines():
        if '(sec' in l and '(sec  0)' not in l and '(ty  20)' in l: r.add(l.split()[-1])
    return r
def cmp(s,a,b): return subprocess.run([sys.executable,CMP,s,a,b],capture_output=True,text=True).stdout.strip().split('\n')[-1]
def home(a):
    for p in ('%s/s56_%s/lv/%s/%s/%s/%s.obj'%(L,K,a[:2],a[2:4],a,a),N+'/%s.obj'%a):
        if os.path.exists(p): return p
for r in R:
    n,o=defs(N+'/%s.obj'%r),defs(O+'/%s.obj'%r); c=[s for s in n&o if cmp(s,O+'/%s.obj'%r,N+'/%s.obj'%r)!='IDENTICAL']
    print(r,'functions',len(n),'changed',c,'gained',sorted(n-o),'lost',sorted(o-n))
    for s in sorted(n):
        if s in own and own[s]!=r: h=home(own[s]); print('   kit home',own[s],cmp(s,h,N+'/%s.obj'%r) if h else 'no object',s[:120])
