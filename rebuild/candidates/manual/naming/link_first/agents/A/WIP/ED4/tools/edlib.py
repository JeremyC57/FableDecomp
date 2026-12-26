"""edlib.py : ed(ADDR,(old,new),...) replaces texts in a row (every occurrence, at least one), cut(ADDR,start,end,new), edf(PATH,old,new) once; run in the worktree"""
import glob
def path(a): return glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def rd(p): t=open(p,encoding='utf-8',newline='').read(); return t.replace('\r\n','\n'),('\r\n' if '\r\n' in t else '\n')
def wr(p,t,n): open(p,'w',encoding='utf-8',newline='').write(t.replace('\n',n))
def ed(a,*S):
    p=path(a); t,n=rd(p)
    for x,y in S:
        assert t.count(x)>=1,(a,x[:90]); t=t.replace(x,y)
    wr(p,t,n)
def cut(a,s,e,new):
    p=path(a); t,n=rd(p); i=t.index(s); j=t.index(e,i); wr(p,t[:i]+new+t[j:],n)
def edf(p,x,y):
    t,n=rd(p); assert t.count(x)==1,(p,x[:60],t.count(x)); wr(p,t.replace(x,y),n)
import subprocess,os
def fresh(*A):
    """write the rows' HEAD text back (own trial edits undone)"""
    for a in A:
        p=path(a); open(p,'wb').write(subprocess.run(['git','show',os.environ.get('BASE','HEAD')+':'+p],capture_output=True,check=True).stdout)
