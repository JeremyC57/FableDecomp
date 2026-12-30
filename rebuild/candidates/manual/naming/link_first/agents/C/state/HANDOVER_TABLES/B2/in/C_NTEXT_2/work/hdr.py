"""hdr.py: the header edits of the kit (hdrs.txt) on the lane's header texts, each switch off by default -> hdr/, then t/"""
import os,shutil,glob
B=os.path.dirname(os.path.abspath(__file__))+'/'; T=B+'../tree/rebuild/include/'; DONE=set()
if os.path.isdir(B+'hdr'):
    for p in glob.glob(B+'hdr/**/*.h',recursive=True): h=os.path.relpath(p,B+'hdr'); os.path.exists(T+h) and shutil.copy(T+h,B+'t/rebuild/include/'+h)
    shutil.rmtree(B+'hdr')
os.makedirs(B+'hdr')
def ed(h,L):
    P=(B+'hdr/' if h in DONE else T)+h; DONE.add(h)
    t=open(P,encoding='latin-1',newline='').read(); crlf='\r\n' in t; t=t.replace('\r\n','\n')
    for a,b in L:
        assert t.count(a)==1,(h,t.count(a),a); t=t.replace(a,b)
    os.makedirs(os.path.dirname(B+'hdr/'+h),exist_ok=True); open(B+'hdr/'+h,'w',encoding='latin-1',newline='').write(t.replace('\n','\r\n') if crlf else t)
def before(h,a,b): ed(h,[(a,b+a)])
def after(h,a,b): ed(h,[(a,a+b)])
def new(h,x):   # a header that the lane's tree does not have
    assert not os.path.exists(T+h),h; DONE.add(h); os.makedirs(os.path.dirname(B+'hdr/'+h),exist_ok=True); open(B+'hdr/'+h,'w',newline='').write(x)
exec(open(B+'hdrs.txt').read())
for h in sorted(DONE): shutil.copy(B+'hdr/'+h,B+'t/rebuild/include/'+h)
print('headers',*sorted(DONE))
