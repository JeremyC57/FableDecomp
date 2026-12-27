"""minpre.py ROW: removes each #define FABLE_RETAIL_ / #include line of src/ROW.cpp that is not needed for EQUAL; works on a copy (row name m_ROW)"""
import os,re,subprocess,sys
D=os.environ['L']+'/v12/he/'; a=sys.argv[1]; p=D+'src/%s.cpp'%a
def ok(t):
    open(p,'w').write(t)
    o=D+'obj/%s.obj'%a
    if os.path.exists(o): os.remove(o)
    subprocess.run(['bash','comp.sh',a],cwd=D,stdout=subprocess.DEVNULL,stderr=subprocess.DEVNULL)
    r=subprocess.run(['python3','own.py',a],cwd=D,capture_output=True,text=True).stdout
    if "('EQUAL'" not in r or not re.search(r"\) \[\] ",r): return False
    u=subprocess.run(['python3',os.environ['L']+'/t/usedcopies.py','--all',D+'obj',a],cwd=os.environ['S']+'/wt_coord',env=dict(os.environ,W=os.environ['S']+'/wt_coord'),capture_output=True,text=True).stdout
    return 'DIFF' not in u
t=open(p).read(); base=t; assert ok(t),'base not equal'
L=t.split('\n'); i=len(L)-1
idx=[k for k,l in enumerate(L) if re.match(r'#(define FABLE_|include)',l)]
for k in reversed(idx):
    n=[l for j,l in enumerate(L) if j!=k]
    if ok('\n'.join(n)): L=n
assert ok('\n'.join(L)); print(a,len(idx),'->',sum(bool(re.match(r'#(define FABLE_|include)',l)) for l in L))
