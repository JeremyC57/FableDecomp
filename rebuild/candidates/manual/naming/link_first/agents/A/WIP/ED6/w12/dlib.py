"""w12/dlib.py : helpers of w12/d*.py, stage w/12w (texts of 12D)"""
import os,re,glob
W=os.environ['W'].rstrip('/')+'/'; ST=os.environ['N']+'/w/12w/'
def src(a): return glob.glob(W+'rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]
def out(a,t):
    p=src(a); crlf=b'\r\n' in open(p,'rb').read(); d=ST+p[p.index('rebuild/'):]; os.makedirs(os.path.dirname(d),exist_ok=True)
    open(d,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if crlf else t)
def get(a): return open(src(a),encoding='latin1',newline='').read().replace('\r\n','\n')
def put(a,*subs):
    t=get(a)
    for s in subs:
        o,n=s[:2]; c=s[2] if len(s)>2 else 1
        assert t.count(o)==c,(a,o[:70],t.count(o)); t=t.replace(o,n)
    out(a,t)
def hdr(p,*subs):
    b=open(W+'rebuild/include/'+p,encoding='latin1',newline='').read(); crlf='\r\n' in b; t=b.replace('\r\n','\n')
    for o,n in subs: assert t.count(o)==1,(p,o[:60],t.count(o)); t=t.replace(o,n)
    d=ST+'rebuild/include/'+p; os.makedirs(os.path.dirname(d),exist_ok=True); open(d,'w',encoding='latin1',newline='').write(t.replace('\n','\r\n') if crlf else t)
