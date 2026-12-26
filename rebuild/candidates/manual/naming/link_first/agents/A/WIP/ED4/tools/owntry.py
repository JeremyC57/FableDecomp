import os,re,sys,subprocess
sys.path.insert(0,os.environ['L']+'/tools'); from own import flat
S=os.environ['S']; L=S+'/lanes/ED4'; own=dict(l.split(None,1) for l in open(L+'/own.txt')); out=L+'/own_out'; os.makedirs(out,exist_ok=True)
P={}
for g in ('G008','G009','G010','G011','G012'):
    for x in re.split(r'(?m)^(?=--- a/)',open(S+'/research/RS6/groups/%s/rows.patch'%g,errors='surrogateescape').read()):
        m=re.search(r'--- a/(\S+_([0-9a-f]{8})\.cpp)',x)
        if m: P[m[2]]=(m[1],x)
W=L+'/own_wt'
for a in (sys.argv[1:] or own):
    f,x=P[a]; os.makedirs(W+'/'+os.path.dirname(f),exist_ok=True); open(W+'/'+f,'w',errors='surrogateescape').write(open(f,errors='surrogateescape').read())
    r=subprocess.run(['git','apply','--recount','--whitespace=nowarn','--unsafe-paths','--directory='+W,'-'],cwd='/',input=x,text=True,capture_output=True,errors='surrogateescape')
    if r.returncode: r=subprocess.run(['patch','-p1','-s'],cwd=W,input=x,text=True,capture_output=True,errors='surrogateescape')
    if r.returncode: print(a,'PATCH',r.stdout[:100],r.stderr[:100]); continue
    t=open(W+'/'+f,errors='surrogateescape').read()
    try: t2,n=flat(t)
    except Exception as e: print(a,'FAIL',type(e).__name__,str(e)[:120]); continue
    open(out+'/%s.cpp'%a,'w',errors='surrogateescape').write(t2); print(a,'ok',n)
