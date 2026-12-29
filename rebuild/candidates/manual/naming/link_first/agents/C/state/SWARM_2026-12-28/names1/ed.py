"""ed.py: the small helper for texts written by hand.   from ed import ed;   ed(STAGE, ROW, (old, new), (old, new), .., base='head' | 'stage')
Takes HEAD's text of ROW (or the one in STAGE), replaces every old by new and writes it into STAGE. An old text of several lines may leave out the comments at the line ends. Stops when an old text is not there.
Then: python3 -B chk.py STAGE ROW"""
import re,glob,os
W=os.environ['W'].rstrip('/')+'/'
def ed(stage,a,*subs,base='head'):
    st=stage.rstrip('/')+'/'; p=glob.glob(st+'rebuild/src/compiled/*/*/*_%s.cpp'%a) if base=='stage' else []
    p=p or glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a); t=open(p[0],encoding='latin1',newline='').read()
    for o,n in subs:
        if o in t: t=t.replace(o,n); continue
        x='[ \t]*(?://[^\n]*)?\r?\n(?:[ \t]*//[^\n]*\n)*'.join(re.escape(q) for q in o.split('\n')); t,k=re.subn(x,lambda m:n,t); assert k,(a,o)
    d=st+p[0][p[0].index('rebuild/src'):]; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',encoding='latin1',newline='').write(t)
