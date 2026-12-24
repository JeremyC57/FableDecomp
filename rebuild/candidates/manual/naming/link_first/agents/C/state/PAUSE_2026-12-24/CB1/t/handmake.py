# handmake.py KIT FILE [old=new...]: FILE from handauto.py -> k/KIT/HAND.tsv and KIT.tsv (anonymous-namespace hashes replaced where given)
from lib import *
k,f=sys.argv[1:3]; R=[x.split('=',1) for x in sys.argv[3:]]; h=[];K=collections.OrderedDict(); S=[]
for l in open(f).read().split('\n'):
    if not l or l[0]=='#': 
        if l: print(l)
        continue
    for a,b in R: l=l.replace(a,b)
    a,o,n,t=l.split('\t'); assert o!='?none',l; h.append(l)
    if a==t: S.append((a,n))
    else: K.setdefault((t,n),[]).append(a)
o=['address\tfamily\tkind\tside\troute\ttarget_spelling\towner_rows\tflags']+['\t'.join((t,k,'respell','callee','hand_port',n,','.join(sorted(set(v))),'')) for (t,n),v in sorted(K.items())]+['\t'.join((a,k,'respell','self','hand_port',n,a,'')) for a,n in sorted(S)]
open(L+'/k/%s/HAND.tsv'%k,'w').write('\n'.join(['owner\told\tnew\ttarget']+h)+'\n'); open(L+'/k/%s/KIT.tsv'%k,'w').write('\n'.join(o)+'\n'); print(len(h),'hand',len(S),'selves',len(K),'callees')
