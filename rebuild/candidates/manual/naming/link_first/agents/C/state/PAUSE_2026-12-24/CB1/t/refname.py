# refname.py ADDR ROW... : in obj/ROW.new.obj and head.obj, the symbol of every relocation of the row's leaf that retail resolves to ADDR
from lib import *
sys.path.insert(0,LT+'/coordinator'); sys.path.insert(0,W+'/tools/decomp_pipeline'); import reloc_identity as R, verify_and_land as V
sys.path.insert(0,LT+'/pk_all'); import pk_all; LEN=pk_all.tables()[2]
A=int(sys.argv[1],16); K=sys.argv[2].split(','); H={}
for k in K:
    for l in open(L+'/k/%s/HAND.tsv'%k).read().split('\n')[1:]:
        q=l.split('\t')
        if len(q)>3: H.setdefault(q[0],[]).append((k,q))
for a in sys.argv[3:]:
    n=LEN.get(a); ret=rd(int(a,16),n); out=[]
    for w in('head','new'):
        o=L+'/obj/%s.%s.obj'%(a,w)
        if not os.path.exists(o): out.append(w+':no obj'); continue
        lf=(pairs(a) or ('','',[]))[1]
        if w=='new':
            s=[q[2] for k,q in H.get(a,[]) if q[3]==a]; lf=s[0] if s else lf
        try:
            b,_,ls=V.obj_text(o,lf); h,wn,pp=R.check(W,V.OBJDUMP,o,ls,a,ret,built=b)
            out.append(w+':'+','.join(sorted({s for of,k,s,t in pp if t==A})) or '-')
        except Exception as e: out.append(w+':ERR %s'%e)
    print(a,'kit',','.join(sorted({k for k,q in H.get(a,[])})) or 'NONE','size',n,'|',' | '.join(out))
