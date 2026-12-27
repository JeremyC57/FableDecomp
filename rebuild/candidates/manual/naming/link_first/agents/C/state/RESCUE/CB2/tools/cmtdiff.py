"""cmtdiff.py OLD NEW : two stages, file for file; which lines differ, and whether a differing line is a pure // comment line. Line counts per file."""
import sys,os
def ls(d): return {os.path.relpath(os.path.join(r,f),d) for r,_,fs in os.walk(d) for f in fs}
o,n=sys.argv[1:]; a,b=ls(o),ls(n); print('files old',len(a),'new',len(b),'only old',sorted(a-b),'only new',sorted(b-a))
ch=cl=code=cnt=0
for f in sorted(a&b):
    x=open(o+'/'+f,encoding='latin-1').read().split('\n'); y=open(n+'/'+f,encoding='latin-1').read().split('\n')
    if x==y: continue
    ch+=1
    if len(x)!=len(y): cnt+=1; print('LINECOUNT',f,len(x),len(y))
    c=lambda z:[l for l in z if not l.lstrip().startswith('//')]
    if c(x)!=c(y): code+=1; print('CODE',f)
    cl+=sum(p!=q for p,q in zip(x,y)) if len(x)==len(y) else 0
print('changed files',ch,'changed lines',cl,'files with another change than a comment line',code,'files with another line count',cnt)
