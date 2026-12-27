"""aligncheck.py KIT: CB4 kit, objects qk/KIT/c/ROW.{h,n}.obj: rows whose own function goes from alignment 16 to a smaller one while the retail address is a multiple of 16: leafeq refuses them. Cure: compile the function for speed, the class table's first use for size (inline CopyOne)."""
import os,sys,re,struct
C=os.environ['S']+'/lanes/CB4/'; K=sys.argv[1]; T=os.environ['S']+'/wt_cb4_t/rebuild/oracles/self_symbols.tsv'; S={}
for l in open(T): q=l.rstrip('\n').split('\t'); S.setdefault(q[0],q[1])
def al(p,leaf):
    b=open(p,'rb').read(); n,_,ps,ns,oh=struct.unpack_from('<HIIIH',b,2); st=ps+18*ns; i=0
    while i<ns:
        e=b[ps+18*i:ps+18*i+18]; nm=e[:8].rstrip(b'\0').decode('latin-1') if e[:4]!=b'\0\0\0\0' else b[st+struct.unpack('<I',e[4:8])[0]:].split(b'\0',1)[0].decode('latin-1')
        v,s,t,c,a=struct.unpack('<IhHBB',e[8:18])
        if nm==leaf and s>0: return 1<<(((struct.unpack_from('<I',b,20+oh+40*(s-1)+36)[0]>>20)&15)-1)
        i+=1+a
for a in open(C+'in/%s/rows.txt'%K).read().split():
    a=a[:8]; d=C+'qk/%s/c/%s.'%(K,a)
    if int(a,16)%16: continue
    f=C+'in/%s/src/%s.cpp'%(K,a); nl=re.search(r'^// Leaf: *(\S+)',open(f).read(),re.M)
    h=next((x for x in (d+'h.obj',d+'o.obj') if os.path.exists(x)),None); n=al(d+'n.obj',nl[1]) if nl and os.path.exists(d+'n.obj') else None
    print(a,'head',al(h,S.get(a,'')) if h else '?','new',n)
