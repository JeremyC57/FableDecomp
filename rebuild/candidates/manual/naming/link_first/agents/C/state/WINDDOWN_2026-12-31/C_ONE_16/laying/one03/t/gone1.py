# gone1.py KIT LST: class tables that a row's trial object (kt/obj/KIT/ROW.n.obj) no longer defines against HEAD's (ROW.h.obj); lines not in k/KIT/kitfiles/VT_GONE.tsv are printed
import os,sys,struct
L=os.environ['L'];K,LST=sys.argv[1:3]
def tabs(f):
    b=open(f,'rb').read(); ps,ns=struct.unpack('<II',b[8:16]); st=ps+18*ns;i=0;R=set()
    while i<ns:
        o=ps+18*i;r=b[o:o+8];v,s,t,c,a=struct.unpack('<IhHBB',b[o+8:o+18])
        n=b[st+struct.unpack('<I',r[4:])[0]:].split(b'\0')[0] if r[:4]==b'\0'*4 else r.rstrip(b'\0')
        if n.startswith(b'??_7') and s>0: R.add(n.decode())
        i+=1+a
    return R
p=L+'/k/%s/kitfiles/VT_GONE.tsv'%K; have={tuple(l.split('\t')[:2]) for l in open(p)} if os.path.exists(p) else set(); O=L+'/v12/one03/kt/obj/%s/'%K; w={}; n=0; G=[]
for a in open(LST).read().split():
    try: h,m=tabs(O+a+'.h.obj'),tabs(O+a+'.n.obj')
    except FileNotFoundError: print(a,'NOOBJ'); continue
    for x in m: w.setdefault(x,[]).append(a)
    for x in h-m: n+=1; (x,a) and ((a,x) in have or G.append((a,x,sorted(m-h))))
print(K,'tables gone',n,'without a line',len(G))
for a,x,m in G: print('GONE',a,x,'| kit writers',w.get(x,[])[:4],'| new in row',m[:6])
