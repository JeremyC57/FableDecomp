"""headlost.py FOLDER: comment-head lines (Caller, Callees, Layout, Shape, Globals ..) of HEAD's source that the draft no longer has, one row a block"""
import os,re,sys,glob
L=os.environ['L'];D=L+'/v12/%s/'%sys.argv[1]
def head(t):
    o=[]
    for l in t.replace('\r','').split('\n'):
        if l.startswith('//'): o.append(l[2:].strip())
        elif l.strip()=='' or l.startswith('#pragma'): continue
        else: break
    return o
n=0
for a in open(D+'all.lst').read().split():
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)
    if not f: continue
    h=head(open(f[0],errors='replace').read()); t=open(D+'src/%s.cpp'%a,errors='replace').read(); k=[];on=False
    for l in h:
        m=re.match(r'(Callers?|Callees?|Layout|Shape|Globals?|Slots?|Its? (?:only )?caller)\b[^:]{0,30}:',l,re.I)
        if m: on=True
        elif re.match(r'[A-Z][\w ]{2,30}:|Retail|Grade|Leaf',l): on=False
        if on and l not in t and re.sub(r'\s+',' ',l)[:60] not in re.sub(r'\s+',' ',re.sub(r'\n// *',' ',t)): k.append(l)
    if k: n+=1; print('==',a); print('\n'.join('  '+x for x in k))
print('rows that lose head lines',n)
